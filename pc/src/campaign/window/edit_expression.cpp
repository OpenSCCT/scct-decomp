// edit_expression.cpp -- an edit box works out a text such as "=2*(3+4)"
//
// The names of the functions are invented. The messages are texts of the executable.
#include "window.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"

// The lowest rank of an operator: all of them belong to the part.
#define PRIORITY_None 0

// WEdit::GetText: the text, or the value of the expression behind an equals sign.
FString WEdit::GetText()
{
    FString Text;
    FLOAT Value;
    Text = WWindow::GetText();
    if (Text.Left(1) == L"=") {
        Text = Text.Mid(1);
        if (!Evaluate(Text, &Value))
            Value = 0;
        Text = FString::Printf(L"%f", Value);
    }
    return Text;
}

// WEdit::Evaluate: the value of an expression, 0 after a message when it has a mistake.
UBOOL WEdit::Evaluate(FString Expression, FLOAT *Result)
{
    FLOAT Value;
    INT Brackets = 0;
    check(Result);
    for (INT i = 0; i < Expression.Len(); i++) {
        if (Expression.Mid(i, 1) == L"(")
            Brackets++;
        else if (Expression.Mid(i, 1) == L")")
            Brackets--;
    }
    if (Brackets != 0) {
        appMsgf(0, L"Mismatched brackets.");
        Value = 0;
    } else if (!EvaluatePart(&Expression, &Value, PRIORITY_None)) {
        appMsgf(0, L"Error in expression.");
        Value = 0;
    }
    *Result = Value;
    return 1;
}

// WEdit::TakeCharacter: takes the next character that is no blank from the front of Source.
FString WEdit::TakeCharacter(FString *Source)
{
    FString Character;
    if (Source->Len()) {
        do {
            Character = Source->Left(1);
            *Source = Source->Mid(1);
        } while (Character == L" ");
    } else {
        Character = L"";
    }
    return Character;
}

// WEdit::ToNumber: the number that the digits at the front of Text give. Blanks do not count.
FLOAT WEdit::ToNumber(FString Text)
{
    FLOAT Value = 0;
    check(Text.Num());
    for (INT i = 0; i < Text.Len(); i++) {
        FString Character = Text.Mid(i, 1);
        if (appStricmp(*Character, L"0") >= 0 && appStricmp(*Character, L"9") <= 0) {
            Value *= 10;
            Value += appAtoi(*Character);
        } else if (Character != L" ") {
            break;
        }
    }
    return Value;
}
