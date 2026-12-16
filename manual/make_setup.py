"""Draw the external input test setup for the manual.

Writes images/external-setup.svg. Needs schemdraw and matplotlib:

    pip install schemdraw matplotlib
    python make_setup.py
"""

from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt  # noqa: E402
import schemdraw  # noqa: E402
import schemdraw.elements as elm  # noqa: E402
from schemdraw import flow  # noqa: E402

# Draw text as paths so the SVG looks the same in every renderer
plt.rcParams["svg.fonttype"] = "path"
schemdraw.use("matplotlib")

OUT = Path(__file__).parent / "images" / "external-setup.svg"

W, H = 3.2, 1.4  # box size
GAP = 2.2  # space between boxes, for the cable labels

with schemdraw.Drawing(show=False) as d:
    d.config(unit=2, fontsize=11, font="sans-serif", lw=1.2, margin=0.4)

    # Signal path, left to right
    gen = flow.Box(w=W, h=H).label("Signal\ngenerator").at((0, 0)).anchor("W")
    d += gen
    esg = flow.Box(w=W, h=H).label("ESG128\non battery").at((W + GAP, 0)).anchor("W")
    d += esg
    hs = flow.Box(w=W, h=H).label("Headstage").at((2 * (W + GAP), 0)).anchor("W")
    d += hs
    acq = flow.Box(w=W, h=H).label("Acquisition\nsystem").at((3 * (W + GAP), 0)).anchor("W")
    d += acq

    d += elm.Line().at(gen.E).to(esg.W).label("BNC cable", loc="top")
    d += elm.Line().at(esg.E).to(hs.W).label("Module", loc="top")
    d += elm.Line().at(hs.E).to(acq.W).label("Headstage\ncable", loc="top")

    # Mains: both instruments plugged into one power strip
    strip_y = -3.2
    mid_x = (gen.S[0] + acq.S[0]) / 2
    strip = flow.Box(w=2 * W, h=H).label("One power strip").at((mid_x, strip_y)).anchor("center")
    d += strip
    d += elm.Line().at(gen.S).toy(strip_y)
    d += elm.Line().at((gen.S[0], strip_y)).tox(strip.W)
    d += elm.Line().at(acq.S).toy(strip_y)
    d += elm.Line().at((acq.S[0], strip_y)).tox(strip.E)
    d += elm.Label().at((gen.S[0], (gen.S[1] + strip_y) / 2)).label("Power cord", loc="left", ofst=0.15)
    d += elm.Label().at((acq.S[0], (acq.S[1] + strip_y) / 2)).label("Power cord", loc="right", ofst=0.15)

    # The ground loop that the cables and cords enclose
    x0, x1 = gen.S[0] + 0.6, acq.S[0] - 0.6
    y0, y1 = strip_y + H / 2 + 0.35, gen.S[1] - 0.35
    d += elm.Line(ls="--", color="#c00000").at((x0, y1)).to((x1, y1))
    d += elm.Line(ls="--", color="#c00000").at((x1, y1)).to((x1, y0))
    d += elm.Line(ls="--", color="#c00000").at((x1, y0)).to((x0, y0))
    d += elm.Line(ls="--", color="#c00000").at((x0, y0)).to((x0, y1))
    d += elm.Label(color="#c00000").at(((x0 + x1) / 2, (y0 + y1) / 2 - 0.15)).label(
        "Ground loop: keep the area it encloses small"
    )

    d.save(str(OUT), transparent=True)

print(f"wrote {OUT}")
