#!/usr/bin/env python3
"""Writes res/fractolian/Fractolian.svg, the static art of the 24 HP panel.

Usage: python3 tools/fractolian/panel_svg.py res/fractolian/Fractolian.svg
       python3 tools/fractolian/panel_svg.py res/fractolian/Fractolian-practical.svg practical

The second form writes the "jaynothin's practical theme" panel, modelled on
Jay's Rift theme (res/rift/Rift-jaynothin.svg): the same art plus darkened,
see-through boxes behind each group of controls for easier reading, and a
wider copper divider between the two columns.

The art is sorted into named Inkscape layers (frame, header wings, seed
stripes, control brackets, output plate), with a locked layer that links
res/fractolian/fractal.jpg so Inkscape shows the photo while editing. Rack ignores the
layers and skips images, so the panel looks the same either way.

Text, knobs, jacks, readouts, the XY pad and the scopes are drawn by the
plugin on top of this. Keep the geometry in step with
src/fractolian/PanelPresentation.hpp. There is no background fill: the plugin draws res/fractolian/fractal.jpg under this
art, so the panel's own shading was removed (2.5.1).
"""
import math
import sys

THEME = sys.argv[2] if len(sys.argv) > 2 else 'default'
assert THEME in ('default', 'practical'), THEME
W, H = 121.92, 128.5
SPLIT = 48.77                      # left column | right column
ROW0, ROW_H = 54.7, 30.9           # two control rows
TITLE, KNOB, MOD = 2.6, 9.3, 27.2  # offsets inside a control cell
SEED_H = ROW_H / 4
GOLD, TEAL, DIM, PALE = '#c18c57', '#53908d', '#406165', '#f1cb90'
ACCENT = ['#64dfe2', '#efb075', '#c3b0e7', '#dec295']
o = []                 # (layer, svg text)
LAYERS = [             # (key, id, Inkscape label), bottom to top
    ('boxes',   'layer-boxes',    'Module Boxes'),          # practical theme only
    ('frame',   'layer-frame',    'Frame & Dividers'),
    ('header',  'layer-header',   'Header Wings'),
    ('seeds',   'layer-seeds',    'Seed Stripes (A B C D)'),
    ('cells',   'layer-cells',    'Control Brackets, Ticks & Dividers'),
    ('output',  'layer-output',   'Output Plate'),
]
current = 'frame'


def layer(key):
    global current
    current = key


def raw(s):
    o.append((current, s))


def line(d, c=GOLD, w=.42, fill='none'):
    raw(f'<path d="{d}" fill="{fill}" stroke="{c}" stroke-width="{w}" stroke-linejoin="round" stroke-linecap="round"/>')


def dia(x, y, r=.8, fill='#365252'):
    line(f'M{x - r * .68:.3f} {y:.3f}l{r * .68:.3f} {-r:.3f} {r * .68:.3f} {r:.3f} {-r * .68:.3f} {r:.3f}Z', GOLD, .24, fill)


def ticks(x, y, r, sides=(-1, 1)):
    for side in sides:
        for ang, major in ((45, 1), (67.5, 0), (90, 0), (112.5, 1), (135, 0)):
            a = math.radians(ang)
            dx, dy = side * math.sin(a), math.cos(a)
            r1 = r * (1.27 if major else 1.16)
            line(f'M{x + dx * r * 1.05:.3f} {y + dy * r * 1.05:.3f}L{x + dx * r1:.3f} {y + dy * r1:.3f}',
                 GOLD if major else TEAL, .37 if major else .28)


def wing(x, y, s, k=1.0):
    line(f'M{x:.3f} {y - .9:.3f}l{s * 1.4 * k:.3f} -1.8h{s * 2.4 * k:.3f}m{-s * .25:.3f} 1.1h{-s * 1.5 * k:.3f}l{-s * .85 * k:.3f} 1.1', GOLD, .33)
    line(f'M{x + s * .4:.3f} {y + 1.05:.3f}h{s * 2.8 * k:.3f}', TEAL, .33)
    line(f'M{x + s * 1.0:.3f} {y + 2.2:.3f}h{s * 1.6 * k:.3f}', TEAL, .25)


def brackets(x0, y0, x1, y1, top=True):
    for sx, x in ((1, x0), (-1, x1)):
        if top:
            line(f'M{x + sx * .8:.3f} {y0 + 2.4:.3f}v-1.6h{sx * 1.6}', TEAL, .26)
        line(f'M{x + sx * .8:.3f} {y1 - 2.4:.3f}v1.6h{sx * 1.6}', TEAL, .26)
        raw(f'<circle cx="{x + sx * .8:.3f}" cy="{y0 + .8:.3f}" r="0.22" fill="{PALE}"/>')
        raw(f'<circle cx="{x + sx * .8:.3f}" cy="{y1 - .8:.3f}" r="0.22" fill="{PALE}"/>')


def rule(y, gems=()):
    line(f'M1.3 {y}H{W - 1.3:.3f}', GOLD, .42)
    line(f'M3.3 {y + .75}H{W - 3.3:.3f}', TEAL, .2)
    for g in gems:
        dia(g, y, 1.0, '#1d303a')


def vdiv(x, y0, y1):
    m = (y0 + y1) / 2
    line(f'M{x:.3f} {y0 + .4:.3f}V{m - 1.5:.3f}M{x:.3f} {m + 1.5:.3f}V{y1 - .4:.3f}', DIM, .26)
    dia(x, m)
    line(f'M{x - .9:.3f} {y0 + 1.4:.3f}h1.8M{x - .9:.3f} {y1 - 1.4:.3f}h1.8', GOLD, .24)


def corner(sx, sy):
    raw(f'<g transform="translate({W if sx < 0 else 0} {H if sy < 0 else 0}) scale({sx} {sy})">')
    line('M.8 9.3V2.8l2 -2h8.3M1.6 9.2V4.35L4.3 1.65h6.6', GOLD, .38)
    line('M2.5 8.2V5.2l2.7 -2.7h3.4', TEAL, .24)
    raw(f'<circle cx="1.95" cy="1.95" r="0.91" fill="#827363" stroke="{PALE}" stroke-width="0.24"/>')
    line('M1.48 2.28L2.42 1.62', '#263238', .3)
    dia(11.9, 1.2, .5, PALE)
    raw('</g>')


def shade(x0, y0, x1, y1):
    """A darkened, see-through box like those in Jay's Rift theme: black at 58%,
    teal outline, top-left and bottom-right corners cut, copper corner ticks."""
    c = 1.6
    layer('boxes')
    raw(f'<path d="M{x0 + c:.3f} {y0:.3f}H{x1:.3f}V{y1 - c:.3f}L{x1 - c:.3f} {y1:.3f}H{x0:.3f}V{y0 + c:.3f}Z" '
        f'fill="#000000" fill-opacity="0.58" stroke="{TEAL}" stroke-width="0.35" stroke-linejoin="round"/>')
    line(f'M{x1 - 2.2:.3f} {y0 + .6:.3f}h1.6v1.6', GOLD, .3)
    line(f'M{x0 + .6:.3f} {y1 - 2.2:.3f}v1.6h1.6', GOLD, .3)


def cell(x0, w, row, title_mm, slew=False):
    """One control: brackets, title flanks, tick ring, wings, CV diamond."""
    y0 = ROW0 + ROW_H * row
    cx = x0 + w / 2
    ky = y0 + KNOB
    brackets(x0, y0, x0 + w, y0 + ROW_H, top=title_mm < w - 4)  # wide titles need the corners
    gap = w / 2 - title_mm / 2 - 2.6
    if gap > 1.6:
        for s in (-1, 1):
            line(f'M{cx + s * (title_mm / 2 + 1.2):.3f} {y0 + TITLE:.3f}h{s * min(gap, 3.2):.3f}', GOLD, .28)
    kx = cx - 2.1 if slew else cx
    ticks(kx, ky, 5, (-1,) if slew else (-1, 1))
    room = w / 2 - 6.5
    if not slew and room > 3.2:
        for s in (-1, 1):
            wing(kx + s * 6.7, ky, s, min(1, (room - .6) / 4.6))
    d = min(7, w / 2 - 3.5)
    if d > 4.2:
        dia(cx, y0 + MOD, .6)
        line(f'M{cx - 1.1:.3f} {y0 + MOD:.3f}h-.7M{cx + 1.1:.3f} {y0 + MOD:.3f}h.7', TEAL, .24)


layer('frame')
line(f'M0.32 0.32H{W - .32:.3f}V{H - .32}H0.32Z', GOLD, .45)
line(f'M1.05 1.05H{W - 1.05:.3f}V{H - 1.05}H1.05Z', DIM, .3)

# Header: wings either side of the title, then the title itself.
layer('header')
c, tw = W / 2, 30.8
for s in (-1, 1):
    x, k = c + s * (tw / 2 + 3), .4
    line(f'M{x:.3f} 4.15h{s * 5 * k:.3f}l{s * 3 * k:.3f} -2.45h{s * 6.2 * k:.3f}l{s * 3.4 * k:.3f} 2.45h{s * 5.4 * k:.3f}'
         f'l{-s * 4 * k:.3f} 1.2h{-s * 3.6 * k:.3f}l{-s * 3.2 * k:.3f} -2.25h{-s * 3.2 * k:.3f}l{-s * 3.2 * k:.3f} 2.25h{-s * 4.8 * k:.3f}Z',
         GOLD, .22, '#a67b50')
    line(f'M{x + s * 1.5 * k:.3f} 6.45h{s * 6.2 * k:.3f}l{s * 2.7 * k:.3f} -2.1h{s * 1.9 * k:.3f}l{s * 3 * k:.3f} 2.2h{s * 4.3 * k:.3f}', TEAL, .42)
    dia(x + s * 24.5 * k, 4.3, .7, '#467a79')
# The title itself is drawn by the plugin in Audiowide (Face in src/fractolian/Fractolian.cpp).

layer('frame')
rule(8.45)
for y in (ROW0, ROW0 + ROW_H, ROW0 + 2 * ROW_H):
    rule(y, (SPLIT,))
if THEME == 'practical':   # Jay widened Rift's copper divider; this one runs the full height too
    line(f'M{SPLIT} 8.9V{ROW0 + 2 * ROW_H - .5:.3f}', GOLD, .7)
else:
    line(f'M{SPLIT} 9.2V53.8', DIM, .3)
dia(SPLIT, 31.5, 1.0, '#1d303a')
for sx, sy in ((1, 1), (-1, 1), (1, -1), (-1, -1)):
    corner(sx, sy)

# A, B, C, D rows under the XY pad.
layer('seeds')
for i in range(4):
    y0 = ROW0 + SEED_H * i
    if i:
        line(f'M5 {y0 + .2:.3f}H{SPLIT - 4.2:.3f}', DIM, .22)
        dia(SPLIT - 2.8, y0 + .2, .45, PALE)
    line(f'M2.1 {y0 + 1.5:.3f}v{SEED_H - 2.6:.3f}', ACCENT[i], .75)
    line(f'M3 {y0 + 2.3:.3f}v{SEED_H - 4.2:.3f}', ACCENT[i], .22)

# Controls. Title widths (mm) as drawn in Audiowide, from tools/text_fit_check.py; they place the flank dashes.
half = (SPLIT - 2) / 2
layer('cells')
cell(2, half, 1, 21.4)
cell(2 + half, half, 1, 21.4)
vdiv(2 + half, ROW0 + ROW_H, ROW0 + 2 * ROW_H)
cw = (W - 2 - SPLIT) / 4
TITLES = [13.4, 16.8, 16.6, 16.8, 12.5, 16.8, 13.5, 14.8]
for i in range(8):
    row, x0 = i // 4, SPLIT + cw * (i % 4)
    cell(x0, cw, row, TITLES[i], slew=i < 2)
    vdiv(x0, ROW0 + ROW_H * row, ROW0 + ROW_H * (row + 1))

# Bottom strip: output plate and voice-count frame.
layer('output')
ox = W - 20.4
line(f'M{ox + 1.6:.3f} 118h15l1.6 1.6v4.75l-1.6 1.6h-15l-1.6-1.6v-4.75Z', GOLD, .34, '#98c5be')
chx = ox - 7.5
line(f'M{chx - 5.5:.3f} 119.1h11M{chx - 5.5:.3f} 125h11', TEAL, .3)
dia(chx - 5.5, 122, .45, PALE)
dia(chx + 5.5, 122, .45, PALE)
if THEME == 'practical':
    # Boxes behind every group, kept clear of the copper rules (ROW0 and the rows below it).
    shade(1.6, 9.0, SPLIT - .7, ROW0 - .9)                      # buttons and XY pad
    shade(SPLIT + .7, 9.0, W - 1.6, ROW0 - .9)                  # the two scopes
    for i in range(4):                                          # A, B, C, D
        shade(1.6, ROW0 + SEED_H * i + (.9 if i == 0 else .45), SPLIT - .7, ROW0 + SEED_H * (i + 1) - .45)
    for i in range(2):                                          # Morph X, Morph Y
        shade(2 + half * i + .5, ROW0 + ROW_H + .9, 2 + half * (i + 1) - .5, ROW0 + 2 * ROW_H - .9)
    for i in range(8):                                          # the eight controls on the right
        x0, y0 = SPLIT + cw * (i % 4), ROW0 + ROW_H * (i // 4)
        shade(x0 + .7 if i % 4 == 0 else x0 + .5, y0 + .9, x0 + cw - (.6 if i % 4 == 3 else .5), y0 + ROW_H - .9)
    shade(1.6, ROW0 + 2 * ROW_H + .9, W - 1.6, H - 2.4)        # bottom strip: store, preset, recall, output
out = ['<?xml version="1.0" encoding="UTF-8"?>',
       '<!-- Generated by tools/fractolian/panel_svg.py: edit the script to change the panel for good. -->',
       *(['<!-- Fractolian panel theme "jaynothin\'s practical theme", modelled on the Rift theme by Jay (res/rift/Rift-jaynothin.svg). -->'] if THEME == 'practical' else []),
       f'<svg xmlns="http://www.w3.org/2000/svg" xmlns:xlink="http://www.w3.org/1999/xlink" '
       f'xmlns:inkscape="http://www.inkscape.org/namespaces/inkscape" '
       f'xmlns:sodipodi="http://sodipodi.sourceforge.net/DTD/sodipodi-0.dtd" '
       f'width="{W}mm" height="{H}mm" viewBox="0 0 {W} {H}">',
       # Reference only: Inkscape shows the photo while editing; Rack skips images and draws res/fractolian/fractal.jpg itself.
       '<g id="layer-background" inkscape:groupmode="layer" inkscape:label="Background photo (reference only; Rack draws fractal.jpg)" sodipodi:insensitive="true">',
       f'<image x="0" y="0" width="{W}" height="{H}" preserveAspectRatio="none" xlink:href="fractal.jpg" href="fractal.jpg"/>',
       '</g>']
for key, gid, name in LAYERS:
    items = [t for k, t in o if k == key]
    if items:
        out.append(f'<g id="{gid}" inkscape:groupmode="layer" inkscape:label="{name.replace("&", "&amp;")}">')
        out += items
        out.append('</g>')
out.append('</svg>')
open(sys.argv[1], 'w').write('\n'.join(out) + '\n')
