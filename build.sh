#!/usr/bin/env sh

mkdir -p cmake-build-debug
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug