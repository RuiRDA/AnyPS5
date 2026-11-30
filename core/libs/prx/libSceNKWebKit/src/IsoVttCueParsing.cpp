// https://github.com/WebKit/WebKit/blob/c55364d53f971f63a709976f168d932d558b8909/Source/WebCore/platform/graphics/iso/ISOVTTCue.cpp
/*
 * Copyright (C) 2014-2020 Apple Inc. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY APPLE INC. ``AS IS'' AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED.  IN NO EVENT SHALL APPLE INC. OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR
 * PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY
 * OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "prx/libSceNKWebKit/include/IsoBoxParsingExports.hpp"

#include <stdexcept>

namespace {

using namespace NKWebKit::IsoParse;
using NKWebKit::IsoAbi::WebVTTCue;
using NKWebKit::WtfAbi::String;

String* CueField(WebVTTCue& cue, std::uint32_t type) {
    switch (type) {
    case FourCC("vsid"): return &cue.sourceID;
    case FourCC("iden"): return &cue.identifier;
    case FourCC("ctim"): return &cue.originalStartTime;
    case FourCC("sttg"): return &cue.settings;
    case FourCC("payl"): return &cue.cueText;
    default: return nullptr;
    }
}

}  // namespace

extern "C" {

bool APS5_VABI _ZN7WebCore12ISOWebVTTCue5parseERN3JSC8DataViewERj(WebVTTCue* self, DataView* input, unsigned* offset) {
    if (!self || !offset)
        throw std::invalid_argument("ISOWebVTTCue::parse requires a cue and an offset");
    DataView view = CheckedView(input, __func__);
    if (view.flags & (ViewResizableNonShared | ViewGrowableShared)) {
        const void* buffer = ViewBuffer(view);
        const auto size = buffer ? BufferByteLength(buffer) : 0;
        const auto available = view.byteOffset <= size ? size - view.byteOffset : 0;
        if (view.flags & ViewAutoLength)
            view.byteLength = available;
        else if (view.byteLength > available)
            view.byteLength = 0;
        view.flags = 0;
    }
    if (!ParseBox(self->box, view, *offset))
        return false;

    const auto* bytes = static_cast<const unsigned char*>(view.baseAddress);
    Box child{};
    for (;;) {
        unsigned payload = *offset;
        if (!ParseBox(child, view, payload))
            break;
        const unsigned header = payload - *offset;
        if (child.size < header)
            break;
        if (auto* field = CueField(*self, child.boxType))
            *field = _ZN3WTF6String8fromUTF8EPKhm(bytes + payload, child.size - header);
        *offset += static_cast<unsigned>(child.size);
    }
    return true;
}

}
