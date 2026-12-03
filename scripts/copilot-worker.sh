#!/bin/bash

set -euo pipefail

if [[ $# -ne 1 ]]; then
    echo "Usage: $0 'Bounded task description'"
    exit 1
fi

exec copilot \
    --model gpt-6-luna \
    --max-ai-credits 30 \
    -p "$1"
