# libSceNKWebKit

## add Unknown function info

- [MediaSample lifetime](../../../core/libs/prx/libSceNKWebKit/src/MediaSampleLifetime.cpp) models the abstract base from [MediaSample.h](https://github.com/WebKit/WebKit/blob/c55364d53f971f63a709976f168d932d558b8909/Source/WebCore/platform/MediaSample.h), with a 32-bit atomic reference count after the vptr, an empty image RefPtr and guest operator delete. Guest RTTI on this construction vtable is unsupported. Closes when: compared with the console for object layout, vtable slots and allocation.
