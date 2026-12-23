// canvas_text_natives_draw_text_justified.cpp -- UCanvas: the script function that draws justified
// text
#include "canvas_natives.h"

// UCanvas::execDrawTextJustified
void UCanvas::execDrawTextJustified(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(InText);
    BYTE Justification = 0;
    Stack.Step(Stack.Object, &Justification);
    P_GET_FLOAT(X1);
    P_GET_FLOAT(Y1);
    P_GET_FLOAT(X2);
    P_GET_FLOAT(Y2);
    P_FINISH;
    DrawTextJustified(Justification, X1, Y1, X2, Y2, *InText);
}

// Scaffolding for the link, not part of the unit: the native table takes the address.
void Escape(void *);
void Driver_1027b0()
{
    void (UCanvas::*Function)(FFrame &, RESULT_DECL) = &UCanvas::execDrawTextJustified;
    Escape(&Function);
}
