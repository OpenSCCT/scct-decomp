// versus_property_item_eval.cpp -- the value of an equation typed into a property's line
//
// The functions stand in binary order. No evidence is on file for the names Eval, SubEval, GrabChar
// and Val or for their parameters, and a review recognised them as spellings of the licensed engine.
// They were not made up from what the functions do, whatever the unit records say.
#include "versus_property_items.h"

extern "C" double __cdecl sqrt(double Value);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

// FPropertyItem::Eval: the value of an equation whose parentheses pair up, otherwise zero.
UBOOL FPropertyItem::Eval(FString Str, FLOAT *pResult)
{
    INT NumParens = 0;
    for (INT i = 0; i < Str.Len(); i++) {
        if (Str.Mid(i, 1) == L"(")
            NumParens++;
        if (Str.Mid(i, 1) == L")")
            NumParens--;
    }

    FLOAT Result;
    if (NumParens || !SubEval(&Str, &Result, 0))
        Result = 0;
    *pResult = Result;
    return 1;
}

// FPropertyItem::SubEval: reads one operand, then every operator that binds at least as tightly
// as Precedence.
UBOOL FPropertyItem::SubEval(FString *pStr, FLOAT *pResult, INT Precedence)
{
    FString Op;
    FLOAT V, W;
    V = W = 0;

    Op = GrabChar(pStr);
    if ((appStricmp(*Op, L"0") >= 0 && appStricmp(*Op, L"9") <= 0) || !appStricmp(*Op, L".")) {
        V = 0;
        while (appStricmp(*Op, L"0") >= 0 && appStricmp(*Op, L"9") <= 0) {
            V = V * 10 + Val(Op);
            Op = GrabChar(pStr);
        }
        if (!appStricmp(*Op, L".")) {
            FLOAT Place = 0.1f;
            Op = GrabChar(pStr);
            while (appStricmp(*Op, L"0") >= 0 && appStricmp(*Op, L"9") <= 0) {
                V = V + Place * Val(Op);
                Place = Place * 0.1f;
                Op = GrabChar(pStr);
            }
        }
    } else if (!appStricmp(*Op, L"(")) {
        if (!SubEval(pStr, &V, 0))
            return 0;
        Op = GrabChar(pStr);
    } else if (!appStricmp(*Op, L"-")) {
        if (!SubEval(pStr, &V, 1000))
            return 0;
        V = -V;
        Op = GrabChar(pStr);
    } else if (!appStricmp(*Op, L"+")) {
        if (!SubEval(pStr, &V, 1000))
            return 0;
        Op = GrabChar(pStr);
    } else if (Op == L"@") {
        if (!SubEval(pStr, &V, 1000))
            return 0;
        if (V < 0)
            return 0;
        V = appSqrt(V);
        Op = GrabChar(pStr);
    } else {
        return 0;
    }

NextOperator:
    if (!appStricmp(*Op, L"")) {
        *pResult = V;
        return 1;
    } else if (!appStricmp(*Op, L")")) {
        // The text was meant to be joined to the parenthesis. FString turns into a truth value
        // here, so the sum steps past the parenthesis instead.
        *pStr = L")" + (pStr->Num() != 0);
        *pResult = V;
        return 1;
    } else if (!appStricmp(*Op, L"+")) {
        if (Precedence > 1) {
            *pResult = V;
            *pStr = Op + *pStr;
            return 1;
        } else if (SubEval(pStr, &W, 2)) {
            V = V + W;
            Op = GrabChar(pStr);
            goto NextOperator;
        }
    } else if (!appStricmp(*Op, L"-")) {
        if (Precedence > 1) {
            *pResult = V;
            *pStr = Op + *pStr;
            return 1;
        } else if (SubEval(pStr, &W, 2)) {
            V = V - W;
            Op = GrabChar(pStr);
            goto NextOperator;
        }
    } else if (!appStricmp(*Op, L"/")) {
        if (Precedence > 2) {
            *pResult = V;
            *pStr = Op + *pStr;
            return 1;
        } else if (SubEval(pStr, &W, 3)) {
            if (W == 0)
                return 0;
            V = V / W;
            Op = GrabChar(pStr);
            goto NextOperator;
        }
    } else if (!appStricmp(*Op, L"%")) {
        if (Precedence > 2) {
            *pResult = V;
            *pStr = Op + *pStr;
            return 1;
        } else if (SubEval(pStr, &W, 3)) {
            if (W == 0)
                return 0;
            V = (INT)V % (INT)W;
            Op = GrabChar(pStr);
            goto NextOperator;
        }
    } else if (!appStricmp(*Op, L"*")) {
        if (Precedence > 3) {
            *pResult = V;
            *pStr = Op + *pStr;
            return 1;
        } else if (SubEval(pStr, &W, 4)) {
            V = V * W;
            Op = GrabChar(pStr);
            goto NextOperator;
        }
    }
    *pResult = V;
    return 1;
}

// FPropertyItem::GrabChar: takes the first character that is not a space off the text.
FString FPropertyItem::GrabChar(FString *pStr)
{
    FString Char;
    if (pStr->Len()) {
        do {
            Char = pStr->Left(1);
            *pStr = pStr->Mid(1);
        } while (!appStricmp(*Char, L" "));
    } else {
        Char = L"";
    }
    return Char;
}

// FPropertyItem::Val: the value of the digits a text begins with.
FLOAT FPropertyItem::Val(FString Value)
{
    FLOAT Result = 0;
    for (INT i = 0; i < Value.Len(); i++) {
        FString Char = Value.Mid(i, 1);
        if (appStricmp(*Char, L"0") >= 0 && appStricmp(*Char, L"9") <= 0) {
            Result = Result * 10;
            Result = Result + appAtoi(*Char);
        } else if (appStricmp(*Char, L" ")) {
            break;
        }
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_Eval(FPropertyItem *Item, FString *Texts, FLOAT *Results)
{
    Escape(&GMalloc);
    Item->Eval(Texts[0], &Results[0]);
    Item->Eval(Texts[1], &Results[1]);
}
