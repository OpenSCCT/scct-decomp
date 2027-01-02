// shader_folding.cpp -- the D3DX 9 shader compiler's parser: computes what is constant at once
//
// The names of the methods are invented.
#include <stddef.h>

#include "shader_parser.h"

// Replaces a constant expression by the list of its numbers. Gives nothing where the expression is
// not constant. Invented name.
CNode *CShaderParser::Fold(CNode *node)
{
    if (!node || node->Kind != NODE_EXPRESSION) {
        return NULL;
    }
    CNodeExpression *source = (CNodeExpression *)node;
    CNodeExpression *expression;
    CNode **link;
    unsigned int i;
    unsigned int count = source->Columns * source->Rows;
    ShaderValue *values = (ShaderValue *)operator new(count * sizeof(ShaderValue));
    if (!values) {
        goto failed;
    }
    if (FAILED(Evaluate(source, values))) {
        goto failed;
    }
    expression = new CNodeExpression(NULL, OPERATION_LIST, NULL, NULL, 1, &source->Token);
    if (!expression) {
        goto failed;
    }
    if (source->Type) {
        expression->Type = source->Type->Copy();
        if (!expression->Type) {
            goto incomplete;
        }
    }
    link = &expression->Left;
    for (i = 0; i < count; i++) {
        *link = new CNodeList(NULL, NULL, "Value");
        if (!*link) {
            goto incomplete;
        }
        if (!((*link)->Value = new CNodeValue(&values[i], &source->Token))) {
            goto incomplete;
        }
        link = &(*link)->Next;
    }
    SetDimensions(expression);
    delete values;
    return expression;
incomplete:
    delete expression;
failed:
    delete values;
    return NULL;
}
