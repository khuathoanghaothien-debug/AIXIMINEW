#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
command -v xcodegen >/dev/null || { echo 'Install xcodegen: brew install xcodegen cmake'; exit 1; }
mkdir -p vendor/lib
if [ ! -d vendor/llama.cpp ]; then git clone --depth 1 --branch b5046 https://github.com/ggml-org/llama.cpp.git vendor/llama.cpp; fi
cmake -S vendor/llama.cpp -B vendor/build -G Xcode -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_SYSROOT=iphoneos -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=16.0 -DCMAKE_XCODE_ATTRIBUTE_CODE_SIGNING_ALLOWED=NO -DCMAKE_XCODE_ATTRIBUTE_CODE_SIGNING_REQUIRED=NO -DBUILD_SHARED_LIBS=OFF -DGGML_METAL=OFF -DGGML_OPENMP=OFF -DGGML_BLAS=OFF -DLLAMA_BUILD_TESTS=OFF -DLLAMA_BUILD_EXAMPLES=OFF -DLLAMA_BUILD_SERVER=OFF -DLLAMA_BUILD_TOOLS=OFF
cmake --build vendor/build --config Release --target llama
find vendor/build -type f -name '*.a' -exec cp {} vendor/lib/ \;
xcodegen generate
