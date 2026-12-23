// throw_text.cpp -- a slot that throws its text
typedef unsigned short TCHAR;

// FThrowingOutput
class FThrowingOutput {
public:
    virtual void ThrowText(const TCHAR *Text);
};

// guess: throws the text it is given
void FThrowingOutput::ThrowText(const TCHAR *Text)
{
    throw Text;
}
