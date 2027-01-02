// eight_values.cpp -- a structure of the game with eight values, of which the program uses the constructor alone
#include "../../unreal_types.h"

// Nothing in the program calls the constructor, so what the values are is open.
struct UnkType_1f60 {
    INT unk_0;
    INT unk_4;
    INT unk_8;
    INT unk_c;
    INT unk_10;
    INT unk_14;
    INT unk_18;
    INT unk_1c;

    UnkType_1f60(INT, INT, INT, INT, INT, INT, INT, INT);
};

// The constructor fills in the eight values in order. The name of the structure is a placeholder.
UnkType_1f60::UnkType_1f60(INT Value0, INT Value4, INT Value8, INT ValueC, INT Value10, INT Value14, INT Value18,
                           INT Value1C)
    : unk_0(Value0), unk_4(Value4), unk_8(Value8), unk_c(ValueC), unk_10(Value10), unk_14(Value14), unk_18(Value18),
      unk_1c(Value1C)
{
}
