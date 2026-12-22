#!/bin/bash
# 무결성 검증이 적용된 실행 파일을 대상으로 변조 탐지 테스트를 자동 수행한다.
# apply_integrity.sh 실행 직후(dummy.c에 실제 해시 테이블이 들어있는 상태)에 실행해야 한다.
#
# 보호 대상 함수마다 1바이트를 변조한 복사본을 만들어 실행하고, 종료 코드로 판정한다.
#   132 (SIGILL, __builtin_trap) → 탐지
#   0                            → 미탐지 (실패)
#   그 외 (139 segfault, 124 timeout 등) → 검증 전에 변조 코드가 먼저 실행되어 크래시
#
# 사용법: scripts/tamper_test.sh [-m pad|mid]
#   pad (기본): 함수 끝의 정렬 패딩 바이트(nop/int3)를 변조. 실행되지 않는 바이트라
#               순수하게 무결성 검증의 탐지 여부만 확인할 수 있다. 패딩이 없는 함수는 skip.
#   mid       : 함수 중간 바이트를 반전(xor 0xff). 실제 코드 변조에 가까운 시나리오.
set -uo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PROJECT=Dhrystone
SAMPLE_DIR="$ROOT/test/samples/$PROJECT"
EXE="$SAMPLE_DIR/build/llvm-ir/${PROJECT}_exe/${PROJECT}_exe"
DUMMY="$SAMPLE_DIR/dummy.c"
INPUT="100000"          # Dhrystone 실행 횟수 입력
TIMEOUT=60
LLVM_BIN=/usr/lib/llvm-13/bin
MODE=pad

while getopts "m:h" opt; do
    case $opt in
        m) MODE="$OPTARG" ;;
        *) sed -n '2,15p' "$0"; exit 1 ;;
    esac
done
[[ "$MODE" == pad || "$MODE" == mid ]] || { echo "알 수 없는 모드: $MODE" >&2; exit 1; }

[ -x "$EXE" ] || { echo "실행 파일이 없습니다: $EXE (apply_integrity.sh 먼저 실행)" >&2; exit 1; }
grep -q "hash_table_0" "$DUMMY" || { echo "$DUMMY 에 해시 테이블이 없습니다 (apply_integrity.sh 먼저 실행)" >&2; exit 1; }

run() { echo "$INPUT" | timeout "$TIMEOUT" "$1" >/dev/null 2>&1; echo $?; }

# 0. 변조 전 정상 실행 확인
rc=$(run "$EXE")
echo "[기준] 원본 실행 exit=$rc"
[ "$rc" -eq 0 ] || { echo "원본 실행 파일이 정상 종료하지 않습니다. 테스트를 중단합니다." >&2; exit 1; }

# .text 섹션의 가상주소/파일오프셋 (가상주소 → 파일 위치 변환용)
read -r TEXT_VA TEXT_OFF < <(readelf -SW "$EXE" | sed -n 's/.*\] \.text *PROGBITS *\([0-9a-f]*\) *\([0-9a-f]*\).*/\1 \2/p')

WORK=$(mktemp -d)
trap 'rm -rf "$WORK"' EXIT

detected=0; missed=0; crashed=0; skipped=0
printf "\n%-4s %-10s %-22s %-10s %-8s %s\n" "IDX" "FUNCTION" "RANGE" "PATCH" "EXIT" "RESULT"

# dummy.c: const volatile unsigned int hash_table_N[] ... = {start,end,hash};
while read -r idx start end; do
    s=$((start)); e=$((end))
    func=$("$LLVM_BIN/llvm-nm" "$EXE" | awk -v a="$(printf '%016x' "$s")" '$1==a && $2~/[Tt]/{print $3; exit}')

    if [ "$MODE" = pad ]; then
        # 범위의 마지막 명령어가 패딩(nop/int3)일 때만 마지막 바이트를 변조
        last=$("$LLVM_BIN/llvm-objdump" -d --no-show-raw-insn --start-address="$s" --stop-address="$e" "$EXE" \
               | awk '/^ *[0-9a-f]+:/{m=$2} END{print m}')
        if [[ ! "$last" =~ ^(nop|nopw|nopl|int3)$ ]]; then
            printf "%-4s %-10s 0x%x-0x%x  %-10s %-8s %s\n" "$idx" "$func" "$s" "$e" "-" "-" "SKIP (끝이 패딩 아님: $last)"
            skipped=$((skipped+1)); continue
        fi
        addr=$((e - 1))
    else
        addr=$(((s + e) / 2))
    fi

    pos=$((addr - 0x$TEXT_VA + 0x$TEXT_OFF))
    old=$(xxd -s "$pos" -l 1 -p "$EXE")
    if [ "$MODE" = pad ]; then
        [ "$old" = cc ] && new=90 || new=cc
    else
        new=$(printf '%02x' $((0x$old ^ 0xff)))
    fi

    T="$WORK/tampered_$idx"
    cp "$EXE" "$T"
    printf "\\x$new" | dd of="$T" bs=1 seek="$pos" conv=notrunc status=none

    rc=$(run "$T")
    case $rc in
        132) res="탐지 (SIGILL)"; detected=$((detected+1)) ;;
        0)   res="미탐지 !!"; missed=$((missed+1)) ;;
        139) res="크래시 (SIGSEGV, 검증 전 실행)"; crashed=$((crashed+1)) ;;
        124) res="타임아웃 (검증 전 실행)"; crashed=$((crashed+1)) ;;
        *)   res="크래시 (exit $rc)"; crashed=$((crashed+1)) ;;
    esac
    printf "%-4s %-10s 0x%x-0x%x  %-10s %-8s %s\n" "$idx" "$func" "$s" "$e" "$old->$new" "$rc" "$res"
done < <(grep -oE 'hash_table_[0-9]+\[\][^{]*\{0x[0-9a-f]+,0x[0-9a-f]+,0x[0-9a-f]+\}' "$DUMMY" \
         | sed -E 's/hash_table_([0-9]+).*\{(0x[0-9a-f]+),(0x[0-9a-f]+),.*/\1 \2 \3/')

echo
echo "요약 (mode=$MODE): 탐지 $detected / 미탐지 $missed / 크래시 $crashed / skip $skipped"
echo "dummy 파일 복원: git -C \"$ROOT\" checkout -- test/samples/$PROJECT/dummy.c test/samples/$PROJECT/dummy.bc"

[ "$missed" -eq 0 ]
