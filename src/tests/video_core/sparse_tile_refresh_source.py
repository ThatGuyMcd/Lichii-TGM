# SPDX-License-Identifier: GPL-3.0-or-later
"""Expose the sparse upload and its production call sites to a fault-injection fixture."""
from pathlib import Path
import sys

source, output = map(Path, sys.argv[1:])
text = source.read_text(encoding="utf-8")


def member(name, stop="\n}\n"):
    signature = f"void TextureCache<P>::{name}("
    assert text.count(signature) == 1
    body = text.split(signature, 1)[1].split(stop, 1)
    assert len(body) == 2
    return f"void {name}(" + body[0] + "\n}\n"


output.write_text(
    member("RefreshSparseTiles")
    + member("RefreshContents", "\n    if (!image.dirty_layers.empty()")
    + member("PrepareImage")
    + member("MarkRangeWritten"),
    encoding="utf-8",
)
