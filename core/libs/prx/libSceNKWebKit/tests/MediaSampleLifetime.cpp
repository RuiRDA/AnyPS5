#include "prx/libSceNKWebKit/include/MediaExports.hpp"
#include "prx/libc/include/Api.hpp"
#include "prx/libc/include/ApplicationHeap.hpp"

#include <array>
#include <cstring>

int main() {
    ApplicationHeapInitialize_nid_no_patch(ApplicationEmptyProcessParameters_nid_no_patch());
    alignas(void*) std::array<unsigned char, 24> bytes;
    bytes.fill(0x55);
    auto* sample = reinterpret_cast<WebCore::MediaSample*>(bytes.data());
    _ZN7WebCore11MediaSampleC2Ev(sample);
    unsigned references;
    std::memcpy(&references, bytes.data() + 8, sizeof(references));
    if (references != 1 || bytes[12] != 0x55 || bytes.back() != 0x55)
        return 1;
    const void* const* slots;
    std::memcpy(&slots, bytes.data(), sizeof(slots));
    using Image = decltype(&_ZNK7WebCore11MediaSample16getRGBAImageDataEv);
    using Rotation = decltype(&_ZNK7WebCore11MediaSample13videoRotationEv);
    void* result = sample;
    if (reinterpret_cast<Image>(slots[14])(&result, sample) != &result || result)
        return 2;
    if (reinterpret_cast<Rotation>(slots[17])(sample) != WebCore::MediaSampleVideoRotation::None)
        return 3;
    _ZN7WebCore11MediaSampleD2Ev(sample);
    _ZN7WebCore11MediaSampleC2Ev(sample);
    _ZN7WebCore11MediaSampleD1Ev(sample);
    auto* allocated = static_cast<WebCore::MediaSample*>(_Znwm_nid_postfix(16));
    _ZN7WebCore11MediaSampleC2Ev(allocated);
    _ZN7WebCore11MediaSampleD0Ev(allocated);
    return 0;
}
