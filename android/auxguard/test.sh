#!/bin/bash
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
javac -d "$tmp" src/Race.java src/Ownership.java tests/Test.java
java -ea -cp "$tmp" local.plyr.guard.Test
