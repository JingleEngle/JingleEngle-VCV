#!/usr/bin/env python3
"""Move a hand-made Rift theme's bend grid to the 2.8.5 row layout.

Usage: python3 tools/rift/refit_theme_rows.py IN.svg OUT.svg

In 2.8.5 the four bend rows became 1.3 mm shorter (26.5 mm instead of
27.8 mm) and start 0.5 mm higher, to make room for the lock strip along the
bottom. Inside a cell nothing moved relative to its knob: title, knob,
attenuverter and jack keep their spacing. Only the empty margins between rows
got smaller.

This script applies exactly that to another theme's art. Every point of every
shape in the bend section is moved by a piecewise-linear map of its height:
the part of each row from just above the title to just below the jacks is
shifted as a whole, and only the margins between rows are squeezed. Shapes in
the Plateau section, in the header, or reaching down to the bottom frame are
left alone. The file is otherwise untouched (layers, ids and styles stay).
"""
import re
import sys

from svgelements import Path, Point, Move, Line, QuadraticBezier, CubicBezier, Close

SPLIT_X = 60.96                 # Plateau | bends
HEADER_Y = 11.6                 # bottom of the header
OLD_Y0, OLD_H = 12.2, 27.8      # bend rows before 2.8.5 (row centre = top + 11)
NEW_Y0, NEW_H = 11.7, 26.5      # bend rows from 2.8.5
CORE_UP, CORE_DOWN = 8.6, 15.1  # kept rigid: from just above the title to just below the jacks
LAST_Y = 124.5                  # below this, shapes belong to the grid


def _breakpoints():
    old = [HEADER_Y]
    new = [HEADER_Y]
    for r in range(4):
        c_old, c_new = OLD_Y0 + 11 + OLD_H * r, NEW_Y0 + 11 + NEW_H * r
        old += [c_old - CORE_UP, c_old + CORE_DOWN]
        new += [c_new - CORE_UP, c_new + CORE_DOWN]
    gap_scale = (NEW_H - CORE_UP - CORE_DOWN) / (OLD_H - CORE_UP - CORE_DOWN)
    old.append(LAST_Y)
    new.append(new[-1] + (LAST_Y - old[-2]) * gap_scale)
    return old, new


OLD_BP, NEW_BP = _breakpoints()


def map_y(y):
    if y <= OLD_BP[0]:
        return y
    for i in range(1, len(OLD_BP)):
        if y <= OLD_BP[i]:
            t = (y - OLD_BP[i - 1]) / (OLD_BP[i] - OLD_BP[i - 1])
            return NEW_BP[i - 1] + t * (NEW_BP[i] - NEW_BP[i - 1])
    return y - (OLD_BP[-1] - NEW_BP[-1])


def in_grid(x0, y0, x1, y1):
    return x0 >= SPLIT_X - 0.3 and y0 >= HEADER_Y - 0.2 and y1 <= LAST_Y


def mp(p):
    return Point(p.x, map_y(p.y))


def fmt(v):
    return f"{v:.4f}".rstrip("0").rstrip(".")


def refit_path(d):
    path = Path(d)
    if path.bbox() is None:
        return None
    if not in_grid(*path.bbox()):
        return None
    out = []
    for seg in path:
        if isinstance(seg, Move):
            p = mp(seg.end); out.append(f"M {fmt(p.x)},{fmt(p.y)}")
        elif isinstance(seg, Close):
            out.append("Z")
        elif isinstance(seg, Line):
            p = mp(seg.end); out.append(f"L {fmt(p.x)},{fmt(p.y)}")
        elif isinstance(seg, QuadraticBezier):
            c, p = mp(seg.control), mp(seg.end)
            out.append(f"Q {fmt(c.x)},{fmt(c.y)} {fmt(p.x)},{fmt(p.y)}")
        elif isinstance(seg, CubicBezier):
            c1, c2, p = mp(seg.control1), mp(seg.control2), mp(seg.end)
            out.append(f"C {fmt(c1.x)},{fmt(c1.y)} {fmt(c2.x)},{fmt(c2.y)} {fmt(p.x)},{fmt(p.y)}")
        else:
            raise ValueError(f"unsupported path segment {type(seg).__name__}")
    return " ".join(out)


def attr(tag, name):
    m = re.search(r'\s' + name + r'="([^"]*)"', tag)
    return float(m.group(1)) if m else 0.0


def set_attr(tag, name, value):
    return re.sub(r'(\s' + name + r'=")[^"]*(")', lambda m: m.group(1) + fmt(value) + m.group(2), tag, count=1)


def refit_element(tag):
    kind = re.match(r'<(\w+)', tag).group(1)
    if kind == "path":
        m = re.search(r'(\sd=")([^"]*)(")', tag)
        new_d = refit_path(m.group(2))
        if new_d is None:
            return tag, False
        return tag[:m.start(2)] + new_d + tag[m.end(2):], True
    if kind == "line":
        x1, y1, x2, y2 = (attr(tag, k) for k in ("x1", "y1", "x2", "y2"))
        if not in_grid(min(x1, x2), min(y1, y2), max(x1, x2), max(y1, y2)):
            return tag, False
        return set_attr(set_attr(tag, "y1", map_y(y1)), "y2", map_y(y2)), True
    if kind == "rect":
        x, y, w, h = (attr(tag, k) for k in ("x", "y", "width", "height"))
        if not in_grid(x, y, x + w, y + h):
            return tag, False
        y0, y1 = map_y(y), map_y(y + h)
        return set_attr(set_attr(tag, "y", y0), "height", y1 - y0), True
    if kind == "circle":
        cx, cy, r = (attr(tag, k) for k in ("cx", "cy", "r"))
        if not in_grid(cx - r, cy - r, cx + r, cy + r):
            return tag, False
        return set_attr(tag, "cy", map_y(cy)), True
    return tag, False


def main():
    src, dst = sys.argv[1], sys.argv[2]
    svg = open(src, encoding="utf-8").read()
    if re.search(r'\stransform="', svg):
        sys.exit("theme has transforms; flatten them in Inkscape first (Path > Object to Path, then apply transforms)")
    moved = 0

    def sub(m):
        nonlocal moved
        tag, changed = refit_element(m.group(0))
        moved += changed
        return tag

    svg = re.sub(r'<(?:path|line|rect|circle)\b[^>]*?/>', sub, svg, flags=re.S)
    open(dst, "w", encoding="utf-8").write(svg)
    print(f"moved {moved} shapes into the 2.8.5 rows")


if __name__ == "__main__":
    main()
