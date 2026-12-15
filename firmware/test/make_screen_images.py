"""Turn the PBM screens from render_screens into PNGs for the manual.

    python make_screen_images.py PBM_DIR OUTPUT_DIR

Each display pixel becomes a SCALE x SCALE block, lit pixels in the OLED's
white on black, with a border the color of the unlit panel. Screens named
icon-* are cropped to the status icon in the top-right corner. Needs Pillow.
"""

import sys
from pathlib import Path

from PIL import Image

SCALE = 4
BORDER = 6  # display pixels
LIT = (235, 242, 255)
UNLIT = (12, 14, 18)
ICON_WIDTH = 9   # display pixels, from the right edge
ICON_HEIGHT = 7  # display pixels, from the top
ICON_BORDER = 1  # display pixels


def read_pbm(path):
    tokens = Path(path).read_text().split()
    assert tokens[0] == "P1", f"{path}: not a plain PBM"
    width, height = int(tokens[1]), int(tokens[2])
    bits = "".join(tokens[3:])
    return width, height, [[bits[y * width + x] == "1" for x in range(width)] for y in range(height)]


def convert(pbm, png):
    width, height, rows = read_pbm(pbm)
    border = BORDER
    if pbm.stem.startswith("icon-"):
        # Status icons: keep only the top-right corner of the header, where
        # the firmware draws them (the widest, the clipping arrow, is 9 px)
        rows = [row[width - ICON_WIDTH:] for row in rows[:ICON_HEIGHT]]
        # Trim to the icon's own columns, so narrow icons are not padded
        lit_cols = [x for x in range(ICON_WIDTH) if any(row[x] for row in rows)]
        rows = [row[lit_cols[0]:lit_cols[-1] + 1] for row in rows]
        width, height, border = len(rows[0]), ICON_HEIGHT, ICON_BORDER
    img = Image.new("RGB", (width + 2 * border, height + 2 * border), UNLIT)
    for y, row in enumerate(rows):
        for x, lit in enumerate(row):
            if lit:
                img.putpixel((x + border, y + border), LIT)
    img = img.resize((img.width * SCALE, img.height * SCALE), Image.NEAREST)
    img.save(png)


def main():
    src, dst = Path(sys.argv[1]), Path(sys.argv[2])
    dst.mkdir(parents=True, exist_ok=True)
    for pbm in sorted(src.glob("*.pbm")):
        png = dst / (pbm.stem + ".png")
        convert(pbm, png)
        print(f"wrote {png}")


if __name__ == "__main__":
    main()
