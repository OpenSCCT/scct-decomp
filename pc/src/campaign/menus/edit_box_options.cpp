// edit_box_options.cpp -- accessors of the edit box that the compiler kept apart
#include "page.h"
#include "../magma/edit_box.h"

// VIEW: part of magma::EditBox, to be joined with magma/edit_box.h
class CEditBoxOptions : public magma::EditBox {
public:
    void SetUppercase(bool value);              // 0x238ad0
    void SetEndsWhenFull(bool value);           // 0x238ae0
    INT GetLimit() const;                       // 0x238af0
    void SetFilter(Filter value);               // 0x238b00
};

// CEditBoxOptions::SetUppercase -- whether typed letters become capital ones. The name is invented.
void CEditBoxOptions::SetUppercase(bool value)
{
    uppercase = value;
}

// CEditBoxOptions::SetEndsWhenFull -- whether the last character ends the typing. The name is invented.
void CEditBoxOptions::SetEndsWhenFull(bool value)
{
    endsWhenFull = value;
}

// CEditBoxOptions::GetLimit -- how many characters can be typed. The name is invented.
INT CEditBoxOptions::GetLimit() const
{
    return limit;
}

// CEditBoxOptions::SetFilter -- what decides whether a character is taken. The name is invented.
void CEditBoxOptions::SetFilter(Filter value)
{
    filter = value;
}
