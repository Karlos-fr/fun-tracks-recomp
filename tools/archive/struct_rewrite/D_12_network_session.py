"""Agent D, lot 12 : paquet de synchronisation des voitures et nombre de participants du réseau.

usage : python tools/struct_rewrite/D_12_network_session.py [--dry-run]
"""
from __future__ import annotations

import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from D_layout import Block, Field, main_for  # noqa: E402

H = "reconstruction/global_data_links.h"

BLOCKS = [
    Block("g_FtSessionRuntimeStatePartial5C30E0", "", "", H, split=True, fields=[
        Field("g_net_car_sync_packet", 0x00, "uint8_t", [200]),
        Field("g_net_session_participant_count", 0xC8, "int32_t"),
    ]),
]

if __name__ == "__main__":
    sys.exit(main_for(BLOCKS))
