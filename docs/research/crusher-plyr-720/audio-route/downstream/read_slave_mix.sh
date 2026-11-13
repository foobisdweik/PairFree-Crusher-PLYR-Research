#!/bin/zsh
# Read-only: Slave-side game/chat mix state, plus the Master ratio for context. No writes.
#   Slave (direct, no relay): 0x1422CD7C Bluetooth gain word, 0x1422CD84 type-7 gain word, 0x14202824 word holding ratio byte 0x14202825.
#   Master (relayed): GET_GAME_CHAT_MIX_RATIO (2C83/000B).
cd "${0:A:h}" || exit 1
mkdir -p live/slave-mix
for a in 0x1422cd7c 0x1422cd84 0x14202824; do swift query_ram.swift direct:$a > live/slave-mix/slave-$a.json; echo "slave $a: exit $?"; done
swift query_ram.swift app-conf:000B > live/slave-mix/master-ratio.json; echo "master ratio: exit $?"
