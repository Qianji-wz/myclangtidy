#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT_DIR"

if ! command -v clang-tidy >/dev/null 2>&1; then
  echo "[ERROR] clang-tidy 未安装，请先安装 clang-tidy。" >&2
  exit 127
fi

CONFIG_FILE=".clang-tidy"

if [[ ! -f "$CONFIG_FILE" ]]; then
  echo "[ERROR] 未找到 $CONFIG_FILE" >&2
  exit 1
fi

shopt -s nullglob
CPP_FILES=(./*.cpp)
C_FILES=(./*.c)
shopt -u nullglob

ALL_FILES=("${CPP_FILES[@]}" "${C_FILES[@]}")

if [[ ${#ALL_FILES[@]} -eq 0 ]]; then
  echo "[ERROR] 当前目录下未找到 .cpp 或 .c 文件" >&2
  exit 1
fi

echo "[INFO] Running clang-tidy on ${#ALL_FILES[@]} file(s) ..."
if clang-tidy --help 2>/dev/null | grep -q -- '--config-file'; then
  for src_file in "${ALL_FILES[@]}"; do
    echo "[INFO] Checking ${src_file#./}"
    if [[ "$src_file" == *.c ]]; then
      clang-tidy "$src_file" --config-file="$CONFIG_FILE" -- -std=c11
    else
      clang-tidy "$src_file" --config-file="$CONFIG_FILE" -- -std=c++17
    fi
  done
else
  echo "[INFO] 当前 clang-tidy 不支持 --config-file，改用默认配置发现机制(.clang-tidy)。"
  for src_file in "${ALL_FILES[@]}"; do
    echo "[INFO] Checking ${src_file#./}"
    if [[ "$src_file" == *.c ]]; then
      clang-tidy "$src_file" -- -std=c11
    else
      clang-tidy "$src_file" -- -std=c++17
    fi
  done
fi
