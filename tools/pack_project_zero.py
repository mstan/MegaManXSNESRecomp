#!/usr/bin/env python3
"""Build the existing Project Zero character bundle from its indexed sources.

sprites.png contains 85 body and 5 capture frames, ordered left to right then
top to bottom in 128-pixel cells. source.json keeps the 15-bit palette and movement
metadata. hud.png is the shared 16-pixel Zero badge. Game images and the
original importer are not inputs to this source-asset build step.
"""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import struct

from PIL import Image


def indexed(path, size, limit):
    with Image.open(path) as image:
        if image.mode != "P" or image.size != size:
            raise ValueError(f"{path.name} must be an indexed {size[0]}x{size[1]} image")
        image.load()
        if max(image.tobytes()) >= limit:
            raise ValueError(f"{path.name} contains an out-of-range palette index")
        return image.copy()


def build(source):
    metadata = json.loads((source / "source.json").read_text(encoding="utf-8"))
    if (metadata["format_version"], metadata["body_poses"], metadata["capture_poses"],
            metadata["frame_width"], metadata["frame_height"], metadata["atlas_columns"]) != (1, 85, 5, 128, 128, 10):
        raise ValueError("Unsupported Project Zero source layout")
    atlas = indexed(source / "sprites.png", (1280, 1152), 128)
    output = bytearray(b"MMXPZ001")
    for frame in range(90):
        x, y = (frame % 10) * 128, (frame // 10) * 128
        output.extend(atlas.crop((x, y, x + 128, y + 128)).tobytes())
    output.extend(struct.pack("<128H", *metadata["colors"]))
    output.extend(struct.pack("<HH2B", metadata["menu_y"], metadata["jump_speed"], *metadata["muzzle_y"]))

    # The runtime badge uses four ordinary SNES 4bpp tiles, in row order.
    hud = indexed(source / "hud.png", (16, 16), 16).tobytes()
    tiles = bytearray(128)
    for y in range(16):
        for x in range(16):
            pixel = hud[y * 16 + x]
            tile = (y // 8) * 2 + x // 8
            for plane in range(4):
                at = tile * 32 + (y % 8) * 2 + (plane // 2) * 16 + plane % 2
                tiles[at] |= ((pixel >> plane) & 1) << (7 - x % 8)
    output.extend(tiles)
    output.extend(struct.pack("<16H", *metadata["hud_colors"]))
    if sha256(output).hexdigest() != metadata["pack_sha256"]:
        raise ValueError("Project Zero source assets differ from the reviewed character bundle")
    return output


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--source-dir", type=Path, required=True)
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()
    try:
        output = build(args.source_dir)
    except (OSError, ValueError, KeyError, struct.error) as error:
        parser.exit(1, f"Cannot prepare X1 Zero character assets: {error}\n")
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_bytes(output)


if __name__ == "__main__":
    main()
