// versus_throw_text.cpp -- a slot that throws its text
typedef unsigned short TCHAR;

// Neutral name: the class is known only by its vtable at 0x10c0d8e4.
class FUnknown_10c0d8e4 {
public:
    virtual void UnkFunc_1090c950(const TCHAR *Text);
};

// guess: throws the text it is given
void FUnknown_10c0d8e4::UnkFunc_1090c950(const TCHAR *Text)
{
    throw Text;
}
