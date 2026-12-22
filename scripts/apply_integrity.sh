#!/bin/bash
# 샘플 프로그램(Dhrystone)에 무결성 기술을 적용한다. (샘플 비트코드 빌드 → 무결성 검증 코드 삽입)
# scripts/build.sh 로 도구를 먼저 빌드해야 한다. 샘플의 build 디렉터리는 삭제 후 다시 빌드한다.
#
# 사용법: scripts/apply_integrity.sh [-n "<최종 링크용 clang 옵션>"]
#   예)   scripts/apply_integrity.sh
#         scripts/apply_integrity.sh -n "-O2"
#
# 주의: 실행하면 샘플의 dummy.c / dummy.bc 가 생성 코드로 덮어써진다.
#       되돌리기: git checkout -- test/samples/Dhrystone/dummy.c test/samples/Dhrystone/dummy.bc
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PROJECT=Dhrystone
SAMPLE_DIR="$ROOT/test/samples/$PROJECT"
SECURITY_JSON="$SAMPLE_DIR/security_dhrystone.json"
CODE_BUILDER="$ROOT/build/CodeBuilder"
PASS_LIB="$ROOT/build/libRandomBinaryIntegrityPass.so"
CLANG_OPTION=""

while getopts "n:h" opt; do
    case $opt in
        n) CLANG_OPTION="$OPTARG" ;;
        *) sed -n '2,10p' "$0"; exit 1 ;;
    esac
done

log() { echo -e "\n\033[1;34m==== $* ====\033[0m"; }

# 샘플 build 디렉터리를 지우기 전에 도구가 있는지 먼저 확인한다.
for tool in "$CODE_BUILDER" "$PASS_LIB"; do
    [ -f "$tool" ] || { echo "도구가 없습니다: $tool (scripts/build.sh 먼저 실행)" >&2; exit 1; }
done

# 1. 샘플 비트코드 빌드
log "1. $PROJECT 샘플 비트코드 빌드 ($SAMPLE_DIR/build)"
rm -rf "$SAMPLE_DIR/build"
mkdir -p "$SAMPLE_DIR/build"
cmake -S "$SAMPLE_DIR" -B "$SAMPLE_DIR/build"
make -C "$SAMPLE_DIR/build" "${PROJECT}_opt"

LINK_BC="$SAMPLE_DIR/build/llvm-ir/${PROJECT}_opt/${PROJECT}_link.bc"
[ -f "$LINK_BC" ] || { echo "입력 비트코드가 없습니다: $LINK_BC" >&2; exit 1; }

# 2. 무결성 검증 코드 삽입
log "2. 무결성 검증 코드 삽입 (clang 옵션: \"$CLANG_OPTION\")"
LOG_FILE="$SAMPLE_DIR/build/codebuilder.log"
"$CODE_BUILDER" \
    -p "$PROJECT" \
    -w "$SAMPLE_DIR/build" \
    -l "$PASS_LIB" \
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
echo "  1차 산출물: $SAMPLE_DIR/build/llvm-ir/${PROJECT}_opt/1st_build"
echo "  로그     : $LOG_FILE"
echo "  변조 테스트: $ROOT/scripts/tamper_test.sh"
