# libSceNKWebKit

## add Functional

- [NetworkStorageSession Vary header overloads](../../../core/libs/prx/libSceNKWebKit/src/VaryingRequestHeaders.cpp) (libSceNKWebKit) - the canonical `Cookie` header throws when reached because the legacy session cookie lookup and storage layout are unimplemented. The null-session results and ordinary headers follow the legacy [CacheValidation.cpp](https://github.com/WebKit/WebKit/blob/c55364d53f971f63a709976f168d932d558b8909/Source/WebCore/platform/network/CacheValidation.cpp#L341-L420). The argument layouts are unverified on console. Closes when: the session cookie lookup is implemented and compared with console.
