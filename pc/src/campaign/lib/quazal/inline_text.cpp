// inline_text.cpp -- a text with a fixed room that a description keeps
#include <wchar.h>

namespace Quazal {

// Room for a text after a number. The names are invented.
class InlineText {
public:
    const wchar_t *GetText() const;                                                     // 0x4b4870

private:
    unsigned int unk_00;
    wchar_t m_text[1];              // +0x04
};

// InlineText::GetText -- the text, or 0 when it is empty. The name is invented.
const wchar_t *InlineText::GetText() const
{
    return wcslen(m_text) > 0 ? m_text : 0;
}

} // namespace Quazal
