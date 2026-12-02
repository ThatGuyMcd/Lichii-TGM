# SPDX-License-Identifier: GPL-3.0-or-later
"""Compile the production buffer update and vertex input recording against a CPU command sink."""
from pathlib import Path
import sys


def extract(source, start, end, qualifier):
    assert source.count(start) == 1
    begin = source.index(start)
    finish = source.index(end, begin)
    return source[begin:finish].replace(qualifier, "")


rasterizer, buffer_cache, output = map(Path, sys.argv[1:])
vertex_input = extract(rasterizer.read_text(encoding="utf-8"),
                       "void RasterizerVulkan::UpdateVertexInput(",
                       "\nvoid RasterizerVulkan::InitializeChannel(", "RasterizerVulkan::")
buffer_update = extract(buffer_cache.read_text(encoding="utf-8"),
                        "void BufferCache<P>::UpdateVertexBuffers()",
                        "\ntemplate <class P>", "BufferCache<P>::")
output.parent.mkdir(parents=True, exist_ok=True)
output.write_text(vertex_input + "\n" + buffer_update, encoding="utf-8")
