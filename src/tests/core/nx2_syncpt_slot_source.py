# SPDX-License-Identifier: GPL-3.0-or-later

"""Extract the production cancellation body for tests with the real syncpoint manager."""
import argparse
from pathlib import Path


def extract(source, start, end):
    begin = source.index(start) + len(start)
    return source[begin:source.index(end, begin)]


def ordered(source, *markers):
    index = 0
    for marker in markers:
        index = source.index(marker, index) + len(marker)


parser = argparse.ArgumentParser()
parser.add_argument("source", type=Path)
parser.add_argument("output", type=Path)
args = parser.parse_args()
source = args.source.read_text(encoding="utf-8")
request = extract(source, "    void RequestSlotEvent(HLERequestContext& ctx) {",
                  "\n    void CancelSlotEvent(")
ordered(request, "Cancel(request);", "event->Clear(system.Kernel());", "request.pending = true;",
        "manager.RegisterGuestAction(", "std::scoped_lock lk{shared->mutex};",
        "request.pending = false;", "event->Signal(kernel);")
cancel = extract(source, "    void CancelSlotEvent(HLERequestContext& ctx) {",
                 "\n    /// Returns true if the request was still pending.")
ordered(cancel, "Cancel(it->second);", "auto*& event = m_events[slot];",
        "event->Signal(system.Kernel());", "TipcReplyWords(ctx, {});")
teardown = extract(source, "    ~INx2SyncptSession() override {", "\nprivate:")
ordered(teardown, "std::scoped_lock lk{m_shared->mutex};", "m_shared->alive = false;",
        "\n        }", "Cancel(request);", "m_context.CloseEvent(event);")
body = extract(source, "    bool Cancel(SlotRequest& request) {",
               "\n    }\n\n    static constexpr u32 HostSyncpoints")
args.output.write_text(body.strip("\n") + "\n", encoding="utf-8")
