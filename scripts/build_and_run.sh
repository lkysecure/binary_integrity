#!/bin/bash
# 도구 빌드 → 샘플 비트코드 빌드 → 무결성 검증 코드 삽입을 한 번에 수행한다.
# 기존 build 디렉터리(도구, 샘플)는 삭제 후 다시 빌드한다.
#
# 사용법: scripts/build_and_run.sh [-n "<최종 링크용 clang 옵션>"]
#   예)   scripts/build_and_run.sh
#         scripts/build_and_run.sh -n "-O2"
#
# 주의: 실행하면 샘플의 dummy.c / dummy.bc 가 생성 코드로 덮어써진다.
#       되돌리기: git checkout -- test/samples/Dhrystone/dummy.c test/samples/Dhrystone/dummy.bc
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PROJECT=Dhrystone
SAMPLE_DIR="$ROOT/test/samples/$PROJECT"
SECURITY_JSON="$SAMPLE_DIR/security_dhrystone.json"
CLANG_OPTION=""

while getopts "n:h" opt; do
    case $opt in
        n) CLANG_OPTION="$OPTARG" ;;
        *) sed -n '2,10p' "$0"; exit 1 ;;
    esac
done

log() { echo -e "\n\033[1;34m==== $* ====\033[0m"; }

# 1. 도구 빌드
log "1. 도구 빌드 ($ROOT/build)"
rm -rf "$ROOT/build"
mkdir -p "$ROOT/build"
cmake -S "$ROOT" -B "$ROOT/build"
make -C "$ROOT/build" -j"$(nproc)"

# 2. 샘플 비트코드 빌드
log "2. $PROJECT 샘플 비트코드 빌드 ($SAMPLE_DIR/build)"
rm -rf "$SAMPLE_DIR/build"
mkdir -p "$SAMPLE_DIR/build"
cmake -S "$SAMPLE_DIR" -B "$SAMPLE_DIR/build"
make -C "$SAMPLE_DIR/build" "${PROJECT}_opt"

LINK_BC="$SAMPLE_DIR/build/llvm-ir/${PROJECT}_opt/${PROJECT}_link.bc"
[ -f "$LINK_BC" ] || { echo "입력 비트코드가 없습니다: $LINK_BC" >&2; exit 1; }

# 3. 무결성 검증 코드 삽입
log "3. 무결성 검증 코드 삽입 (clang 옵션: \"$CLANG_OPTION\")"
LOG_FILE="$SAMPLE_DIR/build/codebuilder.log"
"$ROOT/build/CodeBuilder" \
    -p "$PROJECT" \
    -w "$SAMPLE_DIR/build" \
    -l "$ROOT/build/libRandomBinaryIntegrityPass.so" \
    -d "$SAMPLE_DIR/dummy.c" \
    -s "$SECURITY_JSON" \
    -n "$CLANG_OPTION" 2>&1 | tee "$LOG_FILE"

# CodeBuilder는 실패해도 exit 0을 반환하므로 로그로 성공 여부를 판단한다.
if ! grep -q "Code Integrity Success" "$LOG_FILE"; then
    echo -e "\n\033[1;31m[실패] Code Integrity Failed (로그: $LOG_FILE)\033[0m" >&2
    exit 1
fi

log "결과"
grep -o "Verification Map: .*" "$LOG_FILE" | sed 's/^/  /'
echo "  실행 파일: $SAMPLE_DIR/build/llvm-ir/${PROJECT}_exe/${PROJECT}_exe"
echo "  로그     : $LOG_FILE"
echo "  변조 테스트: $ROOT/scripts/tamper_test.sh"
