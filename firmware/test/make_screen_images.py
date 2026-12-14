"""Turn the PBM screens from render_screens into PNGs for the manual.

    python make_screen_images.py PBM_DIR OUTPUT_DIR

Each display pixel becomes a SCALE x SCALE block, lit pixels in the OLED's
white on black, with a border the color of the unlit panel. Needs Pillow.
"""

import sys
from pathlib import Path

from PIL import Image

SCALE = 4
BORDER = 6  # display pixels
LIT = (235, 242, 255)
UNLIT = (12, 14, 18)


def read_pbm(path):
    tokens = Path(path).read_text().split()
    assert tokens[0] == "P1", f"{path}: not a plain PBM"
    width, height = int(tokens[1]), int(tokens[2])
    bits = "".join(tokens[3:])
    return width, height, [[bits[y * width + x] == "1" for x in range(width)] for y in range(height)]


def convert(pbm, png):
    width, height, rows = read_pbm(pbm)
    img = Image.new("RGB", (width + 2 * BORDER, height + 2 * BORDER), UNLIT)
    for y, row in enumerate(rows):
        for x, lit in enumerate(row):
            if lit:
                img.putpixel((x + BORDER, y + BORDER), LIT)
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
