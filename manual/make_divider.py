"""Draw the test channel output circuit for the manual.

Writes images/divider.svg. Needs schemdraw and matplotlib:

    pip install schemdraw matplotlib
    python make_divider.py
"""

from pathlib import Path

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt  # noqa: E402
import schemdraw  # noqa: E402
import schemdraw.elements as elm  # noqa: E402

# Draw text as paths so the SVG looks the same in every renderer
plt.rcParams["svg.fonttype"] = "path"
schemdraw.use("matplotlib")

OUT = Path(__file__).parent / "images" / "divider.svg"

with schemdraw.Drawing(show=False) as d:
    d.config(unit=2, fontsize=11, font="sans-serif", lw=1.2, margin=0.4)

    # Source select: the DAC or the external input drives the bus. Drawn
    # leftward from its common terminal so the inputs are on the left.
    src = elm.SwitchSpdt2().left().flip().anchor("a").label("Source select", loc="bottom")
    d += src
    d += elm.Line().left().at(src.b).length(0.5)
    d += elm.Dot(open=True).label("DAC", loc="left")
    d += elm.Line().left().at(src.c).length(0.5)
    d += elm.Dot(open=True).label("External input", loc="left")

    # Test signal bus, shared by all channels
    d += elm.Line().right().at(src.a).length(3).label("Test signal bus", loc="bottom")
    bus = elm.Dot()
    d += bus
    d += (
        elm.Arrow()
        .up()
        .at(bus.center)
        .length(1.25)
        .label("To the other 127 channels", loc="end")
    )

    # One test channel: its switch and the 100:1 divider
    d += elm.Line().right().at(bus.center).length(0.5)
    d += elm.Switch().right().label("Channel switch", loc="bottom")
    d += elm.Resistor().right().label("29.8 kΩ", loc="top")
    node = elm.Dot()
    d += node
    d += elm.Line().right().length(1)
    d += elm.Dot(open=True).label("Headstage\ninput", loc="right")
    d += elm.Resistor().down().at(node.center).label("301 Ω", loc="bottom")
    d += elm.Ground()

    d.save(str(OUT), transparent=True)

print(f"wrote {OUT}")
