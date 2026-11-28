#!/bin/zsh
# Entry point for the approved reversible test of the game/chat mix ratio (RACE 0x2C82, config 0x000B, NVKEY 0xF601).
# The test lives next to its Swift helpers in docs/research/crusher-plyr-720/audio-route/downstream/mix_test.sh.
# This script only runs that one, so its SET readback check and its exit status apply here too.
#   usage: mix_test.sh <decimal ratio>    (10 = both 0 dB; 0 = the value found on 2026-11-11)
exec "${0:A:h}/docs/research/crusher-plyr-720/audio-route/downstream/mix_test.sh" "$@"
