"""Inventory an installed game directory or an ISO 9660 data image (ISO/BIN).

Writes paths, sizes and SHA-256 without executing any game or installer.
BIN support: Mode 1 / 2352-byte sectors, user data at offset 16.
"""

import argparse
import csv
import hashlib
from pathlib import Path
import struct


def inventory_directory(root):
    """Yield the regular files of a directory, with content hashes."""
    for path in sorted(root.rglob("*")):
        if path.is_file():
            with path.open("rb") as source:
                digest = hashlib.file_digest(source, "sha256").hexdigest()
            yield {"path": path.relative_to(root).as_posix(),
                   "size": path.stat().st_size,
                   "sha256": digest}


def inventory_image(path):
    """Walk ISO 9660 records; retain original spelling, stripping ISO versions."""
    with path.open("rb") as image:
        image.seek(16 * 2048)
        plain = image.read(7) == b"\x01CD001\x01"
        stride, offset = (2048, 0) if plain else (2352, 16)

        def read_extent(lba, size):
            image.seek(lba * stride)
            raw = image.read(((size + 2047) // 2048) * stride)
            result = raw if plain else b"".join(
                raw[i + offset:i + offset + 2048] for i in range(0, len(raw), stride))
            if len(result) < size:
                raise ValueError("Image truncated while reading extent")
            return result[:size]

        pvd = read_extent(16, 2048)
        if pvd[:7] != b"\x01CD001\x01":
            raise ValueError("Expected ISO 9660 or Mode 1/2352 image")
        root_record = pvd[156:190]

        def walk(record, prefix):
            lba, size = struct.unpack_from("<I", record, 2)[0], struct.unpack_from("<I", record, 10)[0]
            contents = read_extent(lba, size)
            position = 0
            while position < len(contents):
                length = contents[position]
                if length == 0:
                    position = (position // 2048 + 1) * 2048
                    continue
                item = contents[position:position + length]
                position += length
                name = item[33:33 + item[32]]
                if name in (b"\x00", b"\x01"):
                    continue
                relative = prefix + name.decode("ascii").split(";")[0]
                if item[25] & 2:
                    yield from walk(item, relative + "/")
                else:
                    file_size = struct.unpack_from("<I", item, 10)[0]
                    payload = read_extent(struct.unpack_from("<I", item, 2)[0], file_size)
                    yield {"path": relative, "size": file_size,
                           "sha256": hashlib.sha256(payload).hexdigest()}
        yield from walk(root_record, "")


def main():
    """Create a CSV manifest from a supplied directory or CD data image."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    rows = sorted(inventory_directory(args.source) if args.source.is_dir()
                  else inventory_image(args.source), key=lambda row: row["path"].casefold())
    args.output.parent.mkdir(parents=True, exist_ok=True)
    with args.output.open("w", newline="", encoding="utf-8") as output:
        writer = csv.DictWriter(output, fieldnames=["path", "size", "sha256"])
        writer.writeheader()
        writer.writerows(rows)
    print(f"{len(rows)} files -> {args.output}")


if __name__ == "__main__":
    main()
