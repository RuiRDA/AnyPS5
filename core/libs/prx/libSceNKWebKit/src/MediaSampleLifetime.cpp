// Derived from https://github.com/WebKit/WebKit/blob/c55364d53f971f63a709976f168d932d558b8909/Source/WebCore/platform/MediaSample.h#L86-L94
/*
 * Copyright (C) 2013 Apple Inc. All rights reserved.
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

#include "prx/libSceNKWebKit/include/MediaExports.hpp"
#include "prx/libc/include/Api.hpp"

#include <atomic>
#include <memory>
#include <new>
#include <stdexcept>

namespace {

using Sample = WebCore::MediaSample;
using Pure = void (APS5_VABI*)();

struct Dispatch {
    decltype(&_ZN7WebCore11MediaSampleD1Ev) destroy;
    decltype(&_ZN7WebCore11MediaSampleD0Ev) deleteSample;
    Pure requiredBeforeImage[12];
    decltype(&_ZNK7WebCore11MediaSample16getRGBAImageDataEv) image;
    Pure flags;
    Pure platformSample;
    decltype(&_ZNK7WebCore11MediaSample13videoRotationEv) rotation;
    decltype(&_ZNK7WebCore11MediaSample13videoMirroredEv) mirrored;
    decltype(&_ZNK7WebCore11MediaSample16videoPixelFormatEv) format;
    Pure dump;
};

struct Table {
    std::ptrdiff_t offsetToTop;
    const void* typeInfo;
    Dispatch dispatch;
};

constexpr auto pure = &__cxa_pure_virtual_nid_postfix;
const Table table{0, nullptr, {
    &_ZN7WebCore11MediaSampleD1Ev, &_ZN7WebCore11MediaSampleD0Ev,
    {pure, pure, pure, pure, pure, pure, pure, pure, pure, pure, pure, pure},
    &_ZNK7WebCore11MediaSample16getRGBAImageDataEv, pure, pure,
    &_ZNK7WebCore11MediaSample13videoRotationEv, &_ZNK7WebCore11MediaSample13videoMirroredEv,
    &_ZNK7WebCore11MediaSample16videoPixelFormatEv, pure
}};

static_assert(offsetof(Table, dispatch) == 16 && offsetof(Dispatch, flags) == 15 * sizeof(void*));

}  // namespace

namespace WebCore {

struct MediaSample {
    const Dispatch* vptr;
    std::atomic<unsigned> references;
};

static_assert(sizeof(MediaSample) == 16 && offsetof(MediaSample, references) == 8);

}  // namespace WebCore

extern "C" {

void APS5_VABI _ZN7WebCore11MediaSampleC2Ev(Sample* self) {
    if (!self)
        throw std::invalid_argument("MediaSample requires storage");
    new (&self->references) std::atomic<unsigned>(1);
    self->vptr = &table.dispatch;
}

void APS5_VABI _ZN7WebCore11MediaSampleD2Ev(Sample* self) {
    self->vptr = &table.dispatch;
    std::destroy_at(&self->references);
}

void APS5_VABI _ZN7WebCore11MediaSampleD1Ev(Sample* self) {
    _ZN7WebCore11MediaSampleD2Ev(self);
}

void APS5_VABI _ZN7WebCore11MediaSampleD0Ev(Sample* self) {
    _ZN7WebCore11MediaSampleD1Ev(self);
    _ZdlPv_nid_postfix(self);
}

void** APS5_VABI _ZNK7WebCore11MediaSample16getRGBAImageDataEv(void** result, const Sample*) {
    *result = nullptr;
    return result;
}

}
