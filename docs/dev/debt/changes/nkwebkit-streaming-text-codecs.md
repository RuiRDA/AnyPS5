# libSceNKWebKit

## add Unknown function info

- [WebCore::newTextCodec](../../../core/libs/prx/libSceNKWebKit/src/TextEncoding.cpp) constructs a guest-owned codec using the registry from [PR #23084](https://github.com/boykopovar/AnyPS5/pull/23084). The virtual dispatch order follows [TextCodec.h](https://github.com/WebKit/WebKit/blob/c55364d53f971f63a709976f168d932d558b8909/Source/WebCore/platform/text/TextCodec.h). ICU-only encodings still reach the unimplemented path. The guest layout and error recovery for malformed input across calls await comparison with the console module.
