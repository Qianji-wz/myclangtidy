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
shopt -u nullglob

if [[ ${#CPP_FILES[@]} -eq 0 ]]; then
  echo "[ERROR] 当前目录下未找到 .cpp 文件" >&2
  exit 1
fi

echo "[INFO] Running clang-tidy on ${#CPP_FILES[@]} file(s) ..."
if clang-tidy --help 2>/dev/null | grep -q -- '--config-file'; then
  for cpp_file in "${CPP_FILES[@]}"; do
    echo "[INFO] Checking ${cpp_file#./}"
    clang-tidy "$cpp_file" --config-file="$CONFIG_FILE" -- -std=c++17
  done
else
  echo "[INFO] 当前 clang-tidy 不支持 --config-file，改用默认配置发现机制(.clang-tidy)。"
  for cpp_file in "${CPP_FILES[@]}"; do
    echo "[INFO] Checking ${cpp_file#./}"
    clang-tidy "$cpp_file" -- -std=c++17
  done
fi
