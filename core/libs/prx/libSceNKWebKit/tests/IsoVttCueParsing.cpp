#include "prx/libSceNKWebKit/include/IsoBoxParsingExports.hpp"

#include "prx/libSceNKWebKit/include/IsoBoxExports.hpp"
#include "prx/libSceNKWebKit/include/LegacyExports.hpp"

#include <array>
#include <cstring>

int main() {
    using namespace NKWebKit::IsoParse;
    using NKWebKit::IsoAbi::WebVTTCue;
    unsigned char data[] = {
        0,0,0,37,'v','t','t','c', 0,0,0,10,'p','a','y','l','a','b',
        0,0,0,8,'x','x','x','x', 0,0,0,11,'p','a','y','l','x',0,'z'
    };
    std::array<unsigned char, 72> buffer{};
    void* pointer = data;
    std::memcpy(buffer.data() + ArrayBufferDataOffset, &pointer, sizeof(pointer));
    DataView view{};
    view.buffer = buffer.data();
    view.byteLength = sizeof(data);
    view.baseAddress = data;
    NKWebKit::MediaAbi::MediaTime time{};
    auto* allocated = static_cast<WebVTTCue*>(_ZN7WebCore6ISOBoxnwEm(sizeof(WebVTTCue)));
    _ZN7WebCore12ISOWebVTTCueC1ERKN3WTF9MediaTimeES4_(allocated, &time, &time);
    unsigned position = 0;
    const bool read = _ZN7WebCore6ISOBox4readERN3JSC8DataViewERj(&allocated->box, &view, &position);
    const bool decoded = read && position == sizeof(data) && allocated->cueText.impl
        && allocated->cueText.impl->length == 3 && !std::memcmp(allocated->cueText.impl->data, "x\0z", 3);
    _ZN7WebCore12ISOWebVTTCueD0Ev(allocated);
    if (!decoded)
        return 7;
    WebVTTCue cue{};
    unsigned offset = 0;
    if (!_ZN7WebCore12ISOWebVTTCue5parseERN3JSC8DataViewERj(&cue, &view, &offset) || offset != sizeof(data))
        return 1;
    auto* text = cue.cueText.impl;
    if (!text || text->length != 3 || std::memcmp(text->data, "x\0z", 3))
        return 2;
    offset = 0;
    view.byteLength = 7;
    if (_ZN7WebCore12ISOWebVTTCue5parseERN3JSC8DataViewERj(&cue, &view, &offset) || offset != 4)
        return 3;
    view.byteLength = sizeof(data);
    data[11] = 3;
    offset = 0;
    if (!_ZN7WebCore12ISOWebVTTCue5parseERN3JSC8DataViewERj(&cue, &view, &offset) || offset != 8)
        return 4;
    data[11] = 10;
    std::size_t available = sizeof(data);
    std::memcpy(buffer.data() + ArrayBufferSizeOffset, &available, sizeof(available));
    view.flags = ViewResizableNonShared | ViewAutoLength;
    view.byteLength = 0;
    offset = 0;
    if (!_ZN7WebCore12ISOWebVTTCue5parseERN3JSC8DataViewERj(&cue, &view, &offset) || offset != sizeof(data))
        return 5;
    view.flags = ViewResizableNonShared;
    view.byteLength = available + 1;
    offset = 0;
    if (_ZN7WebCore12ISOWebVTTCue5parseERN3JSC8DataViewERj(&cue, &view, &offset) || offset)
        return 6;
    view.buffer = nullptr;
    offset = 0;
    return _ZN7WebCore12ISOWebVTTCue5parseERN3JSC8DataViewERj(&cue, &view, &offset) || offset;
}
