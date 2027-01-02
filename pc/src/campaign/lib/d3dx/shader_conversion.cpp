// shader_conversion.cpp -- the D3DX 9 shader compiler's parser: which types turn into which others
//
// The names of the methods are invented.
#include "shader_parser.h"

// Reports that a value cannot become one of another type. Invented name.
void CShaderParser::ConversionError(const ShaderToken *token, const char *name, CNode *to, CNode *from,
    int bExplicit)
{
    char toName[256];
    char fromName[256];
    int bPossible = bExplicit || IsConvertible(to, from, 1);
    const char *how = bPossible ? "" : "implicitly ";
    PrintType(toName, sizeof(toName) - 1, to);
    PrintType(fromName, sizeof(fromName) - 1, from);
    if (!name) {
        ErrorAt(this, token, 3017, "cannot %sconvert from '%s' to '%s'", how, fromName, toName);
    } else {
        ErrorAt(this, token, 3017, "'%s': cannot %sconvert from '%s' to '%s'", name, how, fromName,
            toName);
    }
}
