#!/bin/sh
# Fun Tracks recomp, Linux PC (x86_64). Put this file and FunTracks.x86_64 in the folder of the game
# files (or next to a CD image of the game), then run it: the game reads its files from that folder.
cd "$(dirname "$0")" || exit 1
exec ./FunTracks.x86_64 "$@"
