#include "prx/libSceNKWebKit/include/TextEncodingExports.hpp"

#include <cstdlib>
#include <string_view>

namespace {

using namespace NKWebKit::WtfAbi;
struct Table {
    void (APS5_VABI* destroy)(void*);
    void (APS5_VABI* remove)(void*);
    void (APS5_VABI* stripMark)(void*);
    String (APS5_VABI* decode)(void*, const char*, std::size_t, bool, bool, bool&);
    Vector<std::uint8_t> (APS5_VABI* encode)(const void*, StringView, int);
};

struct Codec {
    void* object{};
    const Table* table{};

    explicit Codec(const char* name) {
        WebCore::TextEncoding encoding{};
        _ZN7WebCore12TextEncodingC1EPKc(&encoding, name);
        if (_ZN7WebCore12newTextCodecERKNS_12TextEncodingE(&object, &encoding) != &object || !object)
            std::abort();
        table = *static_cast<const Table* const*>(object);
    }
    ~Codec() { table->remove(object); }

    bool check(std::string_view bytes, bool flush, std::u16string_view expected, bool error = false) {
        bool sawError = false;
        auto text = table->decode(object, bytes.data(), bytes.size(), flush, false, sawError);
        auto view = ViewOf(text.impl);
        if (sawError != error || view.length != expected.size()) return false;
        for (unsigned i = 0; i < view.length; ++i) {
            auto unit = view.is8Bit ? static_cast<const unsigned char*>(view.data)[i] : static_cast<const char16_t*>(view.data)[i];
            if (unit != expected[i]) return false;
        }
        return true;
    }
};

}  // namespace

int main() {
    Codec utf8("UTF-8");
    utf8.table->stripMark(utf8.object);
    if (!utf8.check("\xef", false, u"") || !utf8.check("\xbb\xbf\xe2", false, u"")
        || !utf8.check("\x82\xac", true, u"€") || !utf8.check("\xf0\x9f", true, u"\ufffd", true))
        return 1;
    Codec utf16("UTF-16LE");
    if (!utf16.check("\x3d", false, u"") || !utf16.check("\xd8\x42", false, u"")
        || !utf16.check("\xde", true, u"🙂"))
        return 2;
    Codec sjis("Shift_JIS");
    if (!sjis.check("\x82", false, u"") || !sjis.check("\xa0", true, u"あ"))
        return 3;
    Codec latin("windows-1252");
    for (int mode = 0; mode < 3; ++mode) {
        auto bytes = latin.table->encode(latin.object, {u"あ", 1, false}, mode);
        constexpr std::string_view expected[] = {"?", "&#12354;", "%26%2312354%3B"};
        if (std::string_view(reinterpret_cast<const char*>(bytes.buffer), bytes.size) != expected[mode])
            return 4;
    }
    Codec replacement("replacement");
    if (!replacement.check("a", false, u"\ufffd", true) || !replacement.check("b", true, u"", true))
        return 5;
}
