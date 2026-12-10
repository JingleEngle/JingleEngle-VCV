#!/usr/bin/env python3
"""Rewrite the download links in README.md to point at GitHub release files.

Usage: python3 tools/readme_downloads.py VERSION [VERSION ...]

Pass every version that has a release (with or without a leading "v"). The
version in plugin.json is listed as the latest and must be among them; the
rest are listed as earlier versions. Only the lines between the
downloads:start and downloads:end markers change. The packages themselves
live on the releases, never in Git.
"""
import json
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
BASE = "https://github.com/JingleEngle/JingleEngle-VCV/releases/download"
START = "<!-- downloads:start -->"
END = "<!-- downloads:end -->"
PLATFORMS = [
    ("win-x64", "Windows"),
    ("mac-arm64", "Mac with Apple Silicon (M1 or newer)"),
    ("mac-x64", "Mac with an Intel processor"),
]


def link(version, platform, label):
    return f"[{label}]({BASE}/v{version}/JingleEngle-{version}-{platform}.vcvplugin)"


def key(version):
    return tuple(int(n) for n in version.split("."))


def main():
    versions = {v.lstrip("v") for v in sys.argv[1:] if v.lstrip("v")[:1].isdigit()}
    latest = json.loads((ROOT / "plugin.json").read_text(encoding="utf-8"))["version"]
    if latest not in versions:
        sys.exit(f"no release given for {latest}, the version in plugin.json")

    lines = [f"Latest version: **{latest}**", ""]
    lines += [f"- {link(latest, p, label)}" for p, label in PLATFORMS]
    earlier = sorted((v for v in versions if v != latest), key=key, reverse=True)
    if earlier:
        lines += ["", "Earlier versions, in case you need to go back:", ""]
        for version in earlier:
            lines.append(f"- {version}: " + ", ".join(link(version, p, label) for p, label in PLATFORMS))
    lines += ["", "All versions, with notes: [Releases](https://github.com/JingleEngle/JingleEngle-VCV/releases)"]

    readme = ROOT / "README.md"
    text = readme.read_text(encoding="utf-8")
    if text.count(START) != 1 or text.count(END) != 1:
        sys.exit("README.md needs exactly one downloads:start and one downloads:end marker")
    head, rest = text.split(START)
    tail = rest.split(END)[1]
    readme.write_text(f"{head}{START}\n" + "\n".join(lines) + f"\n{END}{tail}", encoding="utf-8")


if __name__ == "__main__":
    main()
