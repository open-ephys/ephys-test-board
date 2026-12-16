# ESG128 user manual

`manual.md` is the source. `manual.pdf` and `manual.html` are built from it
and not committed. Every release attaches the PDF, as
`esg128-user-manual.pdf`, built from the release's tag with the same commands
and tool versions as below:

- Firmware releases: the [firmware release
  workflow](../.github/workflows/firmware-release.yml).
- Releases published by hand, such as hardware revisions: the [manual release
  workflow](../.github/workflows/manual-release.yml), when the release is
  published. A tag from before the manual existed gets no PDF.

## Building

Needs [pandoc](https://pandoc.org) and [Typst](https://typst.app). Built and
checked with pandoc 3.14 and Typst 0.15.1. Run from this folder:

```
pandoc manual.md -s -t typst -o manual-build.typ
typst compile manual-build.typ manual.pdf
rm manual-build.typ
pandoc manual.md -s -o manual.html
```

The PDF is built in two steps because `pandoc --pdf-engine=typst` passes
Typst absolute temporary paths for the images, which Typst refuses on
Windows.

`manual.html` loads its images from `images/`, so keep the two together.

Typst-only layout (page breaks, table settings) is written in `manual.md` as
raw Typst blocks, `` ```{=typst} ``. The HTML build ignores them.

## Images

All images the manual uses are in `images/`.

| Images | Source |
|---|---|
| `splash.png`, `map-select.png`, `main-*.png`, `icon-*.png` | Rendered by the firmware's own display code; see below |
| `divider.svg`, `external-setup.svg` | Drawn by `make_divider.py` and `make_setup.py`; see below |
| `hero.jpg`, `controls.jpg`, `external-input.jpg`, `module-headstage.jpg` | Edited photographs of a revision G board |
| `rec-*.png` | Screenshots of recordings with an ONIX RHS2116 headstage |

The photographs and screenshots are the source files: no script in this
repository generates or edits them. Replace them directly.

### Screen images

The display screens and status icons are drawn by `firmware/oled.cpp`,
compiled for the host with stub hardware, so they match the firmware
exactly. From `firmware/test`:

```
cmake -S . -B build
cmake --build build --target render_screens
build/render_screens PBM_DIR          (build/Debug/render_screens on MSVC)
python make_screen_images.py PBM_DIR ../../manual/images
```

`make_screen_images.py` needs Pillow. The screens drawn are listed in
`render_screens.cpp`; it also writes `main-usb.png`, which the manual does
not use.

### Diagrams

```
pip install schemdraw matplotlib
python make_divider.py
python make_setup.py
```

writes `images/divider.svg` (the output circuit) and
`images/external-setup.svg` (the external input test setup), with text as
outlines so they look the same in every viewer.
