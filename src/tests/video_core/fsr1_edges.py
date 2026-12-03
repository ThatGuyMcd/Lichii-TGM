# SPDX-License-Identifier: GPL-3.0-or-later
"""Check the real Vulkan RCAS fetch operands in both compiled precision variants."""
from pathlib import Path
import re
import sys

OP_EXT_INST = 12
OP_IMAGE_FETCH = 95
OP_IMAGE_QUERY_SIZE_LOD = 103
OP_ISUB = 130
GLSL_SCLAMP = 45


def check_shader(path):
    body = path.read_text(encoding="utf-8").split("{", 1)[1]
    words = [int(value, 16) for value in re.findall(r"0x[0-9a-fA-F]+", body)]
    assert words[0] == 0x07230203
    fetched, clamped, dimensions, upper_bounds = [], {}, set(), {}
    offset = 5
    while offset < len(words):
        size, opcode = divmod(words[offset], 65536)
        assert size > 0 and offset + size <= len(words)
        operands = words[offset + 1:offset + size]
        if opcode == OP_EXT_INST and operands[3] == GLSL_SCLAMP:
            clamped[operands[1]] = operands[6]
        elif opcode == OP_IMAGE_QUERY_SIZE_LOD:
            dimensions.add(operands[1])
        elif opcode == OP_ISUB:
            upper_bounds[operands[1]] = operands[2]
        elif opcode == OP_IMAGE_FETCH:
            fetched.append(operands[3])
        offset += size
    assert fetched, f"{path.name} did not emit any texel fetch"
    for coord in fetched:
        assert coord in clamped, f"{path.name} has a fetch without a signed clamp"
        assert upper_bounds.get(clamped[coord]) in dimensions, (
            f"{path.name} did not bound the fetch by the texture extent")


if __name__ == "__main__":
    shaders = Path(sys.argv[1])
    for precision in ("fp16", "fp32"):
        check_shader(shaders / f"vulkan_fidelityfx_fsr_rcas_{precision}_frag_spv.h")
    print("Both compiled RCAS precisions bound their taps by the image extent.")
