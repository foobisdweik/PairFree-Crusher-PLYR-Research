#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
mkdir -p build
swiftc App/Protocol.swift Tests/main.swift -o build/check
build/check
