// pixel_shader_2_code.cpp -- the registers and the instructions of ps_2_0
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <stddef.h>
#include <string.h>

#include "pixel_shader_2.h"

// Checks that the colors are complete and notes how much of the inputs is used. Invented name.
int CPixelShader2::CheckRegisters()
{
    unsigned int i;
    unsigned int j;
    int bError = 0;
    int bDepthError = 0;
    int components[4][4];
    CNode *nodes[4];
    memset(components, 0, sizeof(components));
    memset(nodes, 0, sizeof(nodes));
    memset(ColorSizes, 0, sizeof(ColorSizes));
    memset(TexcoordSizes, 0, sizeof(TexcoordSizes));
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        CCodeVariable *variable = Variables[value->Variable];
        if (variable->Flags & VARIABLE_OUTPUT) {
            unsigned int index = (value->Place >> 8) & 0xff;
            switch (value->Place & 0xff) {
            case 2:
                if (index == 0 && value->Component != 0 && !bDepthError) {
                    CodeError(this, value->Node, 4528, "DEPTH must be a scalar");
                    bDepthError = 1;
                    bError = 1;
                }
                break;
            case 1:
                if (index < 4) {
                    components[index][value->Component] = 1;
                    nodes[index] = value->Node;
                }
                break;
            }
        } else if ((variable->Flags & VARIABLE_SET) && !(variable->Flags & VARIABLE_CONSTANT)) {
            unsigned int index = (value->Place >> 8) & 0xff;
            switch (value->Place & 0xff) {
            case 3:
                if (index < 8 && TexcoordSizes[index] < value->Component + 1) {
                    TexcoordSizes[index] = value->Component + 1;
                }
                break;
            case 1:
                if (index < 2 && ColorSizes[index] < value->Component + 1) {
                    ColorSizes[index] = value->Component + 1;
                }
                break;
            }
        }
    }
    int bEnded = 0;
    int bContiguous = 1;
    for (i = 0; i < 4; i++) {
        unsigned int count = 0;
        for (j = 0; j < 4; j++) {
            count += components[i][j] != 0;
        }
        if (count == 0 && i == 0) {
            CodeError(this, nodes[0], 4530,
                "pixel shader must minimally write all four components of COLOR0");
            bError = 1;
        }
        if (count != 0 && count != 4) {
            CodeError(this, nodes[i], 4529, "COLOR%d must be a four-component vector", i);
            bError = 1;
        }
        if (count != 0 && bEnded) {
            bContiguous = 0;
        }
        if (count == 0) {
            bEnded = 1;
        }
    }
    if (!bContiguous) {
        CodeError(this, NULL, 4538, "COLOR outputs must be contiguous from COLOR0 to COLORn");
        bError = 1;
    }
    return bError ? E_FAIL : S_OK;
}
