#!/bin/bash
# 무결성 도구(CodeBuilder, LLVM Pass)를 빌드한다.
# 기존 build 디렉터리는 삭제 후 다시 빌드한다.
#
# 사용법: scripts/build.sh
# 다음 단계: scripts/apply_integrity.sh (샘플 프로그램에 무결성 기술 적용)
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

[ $# -eq 0 ] || { sed -n '2,6p' "$0"; exit 1; }

log() { echo -e "\n\033[1;34m==== $* ====\033[0m"; }

log "도구 빌드 ($ROOT/build)"
rm -rf "$ROOT/build"
mkdir -p "$ROOT/build"
cmake -S "$ROOT" -B "$ROOT/build"
make -C "$ROOT/build" -j"$(nproc)"

log "결과"
echo "  CodeBuilder: $ROOT/build/CodeBuilder"
echo "  LLVM Pass  : $ROOT/build/libRandomBinaryIntegrityPass.so"
echo "  다음 단계  : $ROOT/scripts/apply_integrity.sh"
