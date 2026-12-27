// shader_parser.cpp -- D3DX 9 shader compiler: messages, scopes and what the parser asks about
// types
//
// The class and its methods have invented names; shader_parser.h says where their meaning comes
// from.

#include <stdarg.h>
#include <ctype.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "buffer.h"
#include "shader_parser.h"

// Prints a message, or names the token that the grammar does not allow. The name is invented.
void SyntaxError(CShaderParser *parser, const char *format, ...)
{
    char message[256];

    if (strcmp(format, "syntax error") != 0) {
        va_list arguments;
        va_start(arguments, format);
        _vsnprintf(message, sizeof(message), format, arguments);
        message[sizeof(message) - 1] = 0;
        parser->Tokenizer->Errors.Error(&parser->Token, 0, "%s", message);
    } else if (!parser->bError) {
        switch (parser->Token.Type) {
        case TOKEN_VERSION:
            _snprintf(message, sizeof(message), "version token");
            break;
        case TOKEN_CHARACTER:
            _snprintf(message, sizeof(message), "token '%s'", parser->Token.Character);
            break;
        case TOKEN_INTEGER:
        case TOKEN_UNSIGNED:
        case TOKEN_BOOLEAN:
            _snprintf(message, sizeof(message), "integer constant");
            break;
        case TOKEN_HALF:
        case TOKEN_FLOAT:
        case TOKEN_DOUBLE:
        case TOKEN_FLOAT_LITERAL:
            _snprintf(message, sizeof(message), "float constant");
            break;
        case TOKEN_IDENTIFIER:
            _snprintf(message, sizeof(message), "token '%s'", parser->Token.Name);
            break;
        case TOKEN_STRING:
            _snprintf(message, sizeof(message), "string constant");
            break;
        case TOKEN_END_OF_LINE:
            _snprintf(message, sizeof(message), "end of line");
            break;
        case TOKEN_END_OF_FILE:
            _snprintf(message, sizeof(message), "end of file");
            break;
        default:
            _snprintf(message, sizeof(message), "token");
            break;
        }
        parser->Tokenizer->Errors.Error(&parser->Token, 3000, "syntax error: unexpected %s",
            message);
    }
    parser->bError = 1;
}

// Reports an error at a token. The name is invented.
void ErrorAt(CShaderParser *parser, const ShaderToken *token, int number, const char *format, ...)
{
    char message[256];
    va_list arguments;
    va_start(arguments, format);
    _vsnprintf(message, sizeof(message), format, arguments);
    message[sizeof(message) - 1] = 0;
    parser->Tokenizer->Errors.Error(token, number, "%s", message);
    parser->bError = 1;
}

// Reports a warning at a token. The name is invented.
void WarningAt(CShaderParser *parser, const ShaderToken *token, int number, const char *format, ...)
{
    char message[256];
    va_list arguments;
    va_start(arguments, format);
    _vsnprintf(message, sizeof(message), format, arguments);
    message[sizeof(message) - 1] = 0;
    parser->Tokenizer->Errors.Warning(token, number, "%s", message);
}

// Reports an error that ends the compilation. The name is invented.
void FatalErrorAt(CShaderParser *parser, const ShaderToken *token, int number, const char *format,
    ...)
{
    char message[256];
    va_list arguments;
    va_start(arguments, format);
    _vsnprintf(message, sizeof(message), format, arguments);
    message[sizeof(message) - 1] = 0;
    parser->Tokenizer->Errors.Error(token, number, "%s", message);
    parser->bError = 1;
    parser->bFatal = 1;
}

// Constructs a parser without a tree. Invented name.
CShaderParser::CShaderParser()
{
    Tokenizer = NULL;
    Stack = NULL;
    Scope = NULL;
    Usages = NULL;
}

// Deletes what a broken-off run has left. Invented name.
CShaderParser::~CShaderParser()
{
    delete Stack;
    delete Scope;
    delete Usages;
}

// Hands a node on; a production without one ends the compilation.
CNode *CShaderParser::CheckProduction(CNode *node)
{
    if (!node) {
        if (!bError) {
            FatalErrorAt(this, NULL, 0, "internal error: production failed!");
        }
        bError = 1;
        bFatal = 1;
    }
    return node;
}

// Opens a scope; without a context of its own it takes the one around it.
int CShaderParser::PushScope(int scope, int context)
{
    if (Scope && !context) {
        context = Scope->Context;
    }
    CNodeScope *node = new CNodeScope(scope, context, NULL, Scope);
    if (!node) {
        FatalErrorAt(this, NULL, 0, "internal error: out of memory");
        return E_OUTOFMEMORY;
    }
    Scope = node;
    return S_OK;
}

// Closes a scope. What a loop declares moves, hidden, to the scope around it.
int CShaderParser::PopScope()
{
    if (!Scope) {
        FatalErrorAt(this, NULL, 0, "internal error: scope underflow");
        return E_FAIL;
    }
    if (Scope->Scope == SCOPE_LOOP && Scope->Parent
        && ((CNodeScope *)Scope->Parent)->Scope != SCOPE_LOOP) {
        CNode **link;
        for (link = &Scope->Declarations; *link; link = &(*link)->Next) {
            ((CNodeDeclaration *)(*link)->Value)->bHidden = 1;
        }
        *link = ((CNodeScope *)Scope->Parent)->Declarations;
        ((CNodeScope *)Scope->Parent)->Declarations = Scope->Declarations;
        Scope->Declarations = NULL;
    }
    CNodeScope *scope = Scope;
    Scope = (CNodeScope *)scope->Parent;
    scope->Parent = NULL;
    delete scope;
    return S_OK;
}

// Adds a declaration to the scope unless its name is taken there.
int CShaderParser::Declare(CNodeDeclaration *declaration, int bRedefine)
{
    if (!Scope) {
        FatalErrorAt(this, NULL, 0, "internal error: scope missing");
        return E_FAIL;
    }
    ShaderToken *token = &((CNodeToken *)declaration->Name)->Token;
    CNode **link;
    for (link = &Scope->Declarations; *link; link = &(*link)->Next) {
        CNodeDeclaration *other = (CNodeDeclaration *)(*link)->Value;
        if (other->bHidden) {
            continue;
        }
        if (declaration->Declaration == DECLARATION_FUNCTION
            && other->Declaration == DECLARATION_FUNCTION) {
            continue;
        }
        if (strcmp(token->Name, ((CNodeToken *)other->Name)->Token.Name) == 0) {
            if (bRedefine && NodesEqual(declaration, (*link)->Value)) {
                return S_OK;
            }
            ErrorAt(this, token, 3003, "redefinition of '%s'", token->Name);
            return E_FAIL;
        }
    }
    CNodeScope *parent = (CNodeScope *)Scope->Parent;
    if (parent && Scope->Scope == SCOPE_BLOCK && parent->Scope == SCOPE_FUNCTION) {
        for (CNode *parameter = parent->Declarations; parameter; parameter = parameter->Next) {
            CNodeDeclaration *other = (CNodeDeclaration *)parameter->Value;
            if (strcmp(token->Name, ((CNodeToken *)other->Name)->Token.Name) == 0) {
                ErrorAt(this, token, 3036, "redefinition of formal parameter '%s'", token->Name);
                return E_FAIL;
            }
        }
    }
    CNodeList *list = new CNodeList(NULL, NULL, "Stmts");
    if (!list) {
        return E_OUTOFMEMORY;
    }
    list->Value = CopyNode(declaration);
    if (!list->Value) {
        delete list;
        return E_OUTOFMEMORY;
    }
    declaration->Context = ((CNodeDeclaration *)list->Value)->Context = Scope->Context;
    declaration->Id = ((CNodeDeclaration *)list->Value)->Id = NextId;
    NextId++;
    list->Next = Scope->Declarations;
    Scope->Declarations = list;
    return S_OK;
}

// Drops the newest usage.
int CShaderParser::PopUsage()
{
    CNode *usage = Usages;
    if (usage) {
        Usages = usage->Next;
        usage->Next = NULL;
        delete usage;
    }
    return S_OK;
}

// The newest usage, or none.
CNodeUsage *CShaderParser::TopUsage()
{
    if (!Usages) {
        return NULL;
    }
    return (CNodeUsage *)Usages->Value;
}

// Marks every part of a type as constant or as changeable.
int CShaderParser::SetConst(CNode *type, int bConst)
{
    if (type) {
        switch (type->Kind) {
        case NODE_LIST:
            while (type && type->Kind == NODE_LIST) {
                SetConst(type->Value, bConst);
                type = type->Next;
            }
            if (type) {
                SetConst(type, bConst);
            }
            break;
        case NODE_DECLARATION:
            SetConst(((CNodeDeclaration *)type)->Type, bConst);
            break;
        case NODE_ARRAY:
            SetConst(((CNodeArray *)type)->Type, bConst);
            break;
        case NODE_TYPE:
            if (bConst) {
                ((CNodeType *)type)->Flags |= TYPE_CONST;
            } else {
                ((CNodeType *)type)->Flags &= ~TYPE_CONST;
            }
            break;
        case NODE_VARIABLE:
            SetConst(((CNodeVariable *)type)->Type, bConst);
            break;
        default:
            FatalErrorAt(this, NULL, 0, "internal error: unknown node");
            break;
        }
    }
    return S_OK;
}

// Adds the usages of one declaration to those of another.
int CShaderParser::MergeUsage(CNodeUsage *usage, CNodeUsage *other)
{
    if (usage->Flags & other->Flags) {
        ErrorAt(this, &Token, 3048, "duplicate usages specified");
    }
    if (usage->Token && other->Token) {
        Token = ((CNodeToken *)other->Token)->Token;
        SyntaxError(this, "syntax error");
    }
    usage->Flags |= other->Flags;
    if (!usage->Token && other->Token) {
        usage->Token = CopyNode(other->Token);
        if (!usage->Token) {
            return E_OUTOFMEMORY;
        }
    }
    return S_OK;
}

// Tells whether a type has a constant part.
int CShaderParser::IsConst(CNode *type)
{
    while (type && type->Kind == NODE_LIST) {
        if (IsConst(type->Value)) {
            return 1;
        }
        type = type->Next;
    }
    if (!type) {
        return 0;
    }
    switch (type->Kind) {
    case NODE_DECLARATION:
        return IsConst(((CNodeDeclaration *)type)->Type);
    case NODE_ARRAY:
        return IsConst(((CNodeArray *)type)->Type);
    case NODE_TYPE:
        return ((CNodeType *)type)->Flags & TYPE_CONST;
    case NODE_VARIABLE:
        return IsConst(((CNodeVariable *)type)->Type);
    default:
        FatalErrorAt(this, NULL, 0, "internal error: unknown node");
        return 0;
    }
}

// Tells whether a type is a single number.
int CShaderParser::IsScalar(CNode *type)
{
    if (!type) {
        return 0;
    }
    if (type->Kind != NODE_TYPE) {
        return 0;
    }
    if (((CNodeType *)type)->Class != CLASS_SCALAR) {
        return 0;
    }
    return 1;
}

// Tells whether a type consists of numbers only.
int CShaderParser::IsNumeric(CNode *type)
{
    while (type && type->Kind == NODE_LIST) {
        if (!IsNumeric(type->Value)) {
            return 0;
        }
        type = type->Next;
    }
    if (!type) {
        return 1;
    }
    switch (type->Kind) {
    case NODE_DECLARATION:
        return IsNumeric(((CNodeDeclaration *)type)->Type);
    case NODE_ARRAY:
        return IsNumeric(((CNodeArray *)type)->Type);
    case NODE_TYPE:
        switch (((CNodeType *)type)->Class) {
        case CLASS_SCALAR:
        case CLASS_VECTOR:
        case CLASS_MATRIX:
            return 1;
        }
        return 0;
    case NODE_VARIABLE:
        return IsNumeric(((CNodeVariable *)type)->Type);
    default:
        FatalErrorAt(this, NULL, 0, "internal error: unknown node");
        return 0;
    }
}

// Counts the numbers and objects that a type holds.
unsigned int CShaderParser::CountComponents(CNode *type)
{
    unsigned int count = 0;
    while (type && type->Kind == NODE_LIST) {
        count += CountComponents(type->Value);
        type = type->Next;
    }
    if (!type) {
        return count;
    }
    switch (type->Kind) {
    case NODE_DECLARATION:
        return count + CountComponents(((CNodeDeclaration *)type)->Type);
    case NODE_ARRAY:
        return count + CountComponents(((CNodeArray *)type)->Type) * ((CNodeArray *)type)->Count;
    case NODE_TYPE:
        return count + ((CNodeType *)type)->Columns * ((CNodeType *)type)->Rows;
    case NODE_VARIABLE:
        return count + CountComponents(((CNodeVariable *)type)->Type);
    default:
        FatalErrorAt(this, NULL, 0, "internal error: unknown node");
        return 0;
    }
}

// Compares two types without the names of their members.
int CShaderParser::TypesEqual(CNode *first, CNode *second)
{
    if (!first) {
        return second == NULL;
    }
    if (first->Kind == NODE_LIST) {
        if (!second) {
            return 0;
        }
        if (second->Kind == NODE_LIST) {
            if (!TypesEqual(first->Value, second->Value)) {
                return 0;
            }
            first = first->Next;
            second = second->Next;
            return TypesEqual(first, second);
        }
    }
    if (!second || first->Kind != second->Kind) {
        return 0;
    }
    switch (first->Kind) {
    case NODE_DECLARATION:
        return TypesEqual(((CNodeDeclaration *)first)->Type, ((CNodeDeclaration *)second)->Type);
    case NODE_ARRAY:
        if (((CNodeArray *)first)->Count != ((CNodeArray *)second)->Count) {
            return 0;
        }
        return TypesEqual(((CNodeArray *)first)->Type, ((CNodeArray *)second)->Type);
    case NODE_TYPE:
        if (((CNodeType *)first)->Class != ((CNodeType *)second)->Class
            || ((CNodeType *)first)->Base != ((CNodeType *)second)->Base
            || ((CNodeType *)first)->Rows != ((CNodeType *)second)->Rows
            || ((CNodeType *)first)->Columns != ((CNodeType *)second)->Columns) {
            return 0;
        }
        return 1;
    case NODE_VARIABLE:
        return TypesEqual(((CNodeVariable *)first)->Type, ((CNodeVariable *)second)->Type);
    }
    return 0;
}

// Finds the type of one component.
int CShaderParser::GetComponentType(CNode *type, unsigned int index, CNodeType *component)
{
    while (type) {
        switch (type->Kind) {
        case NODE_LIST: {
            unsigned int count = CountComponents(type->Value);
            if (index < count) {
                type = type->Value;
            } else {
                type = type->Next;
                index -= count;
            }
            break;
        }
        case NODE_DECLARATION:
            type = ((CNodeDeclaration *)type)->Type;
            break;
        case NODE_ARRAY: {
            type = ((CNodeArray *)type)->Type;
            unsigned int count = CountComponents(type);
            if (!count) {
                return E_FAIL;
            }
            index %= count;
            break;
        }
        case NODE_VARIABLE:
            type = ((CNodeVariable *)type)->Type;
            break;
        default:
            FatalErrorAt(this, NULL, 0, "internal error: unknown node");
            return S_OK;
        case NODE_TYPE:
            switch (((CNodeType *)type)->Class) {
            case CLASS_SCALAR:
                component->Class = CLASS_SCALAR;
                break;
            case CLASS_VECTOR:
                component->Class = CLASS_SCALAR;
                break;
            case CLASS_MATRIX:
                component->Class = CLASS_SCALAR;
                break;
            case CLASS_OBJECT:
                component->Class = CLASS_OBJECT;
                break;
            }
            component->Base = ((CNodeType *)type)->Base;
            component->Rows = 1;
            component->Columns = 1;
            component->Flags = ((CNodeType *)type)->Flags & TYPE_CONST;
            return S_OK;
        }
    }
    return E_FAIL;
}

// Finds the base type that holds the values of two.
int CShaderParser::PromoteBase(CNode *first, CNode *second, int *base)
{
    if (!first || first->Kind != NODE_TYPE || !second || second->Kind != NODE_TYPE) {
        return E_FAIL;
    }
    int left = ((CNodeType *)first)->Base;
    int right = ((CNodeType *)second)->Base;
    if (left == right) {
        *base = left;
        return S_OK;
    }
    unsigned int size = TypeTraits[left].Size > TypeTraits[right].Size ? TypeTraits[left].Size
        : TypeTraits[right].Size;
    unsigned int groups = TypeTraits[left].Groups & TypeTraits[right].Groups;
    if (groups & 1) {
        *base = BASE_BOOL;
        return S_OK;
    }
    if (groups & 4) {
        switch (size) {
        case 0:
            *base = BASE_UNSIGNED_LITERAL;
            break;
        case 8:
            *base = BASE_UNSIGNED_8;
            break;
        case 16:
            *base = BASE_UNSIGNED_16;
            break;
        case 32:
        case 64:
            *base = BASE_UNSIGNED_32;
            break;
        }
        return S_OK;
    }
    if (groups & 2) {
        switch (size) {
        case 0:
            *base = BASE_INTEGER_LITERAL;
            break;
        case 8:
            *base = BASE_INTEGER_8;
            break;
        case 16:
            *base = BASE_INTEGER_16;
            break;
        case 32:
        case 64:
            *base = BASE_INTEGER_32;
            break;
        }
        return S_OK;
    }
    if (groups & 8) {
        switch (size) {
        case 0:
            *base = BASE_FLOAT_LITERAL;
            break;
        case 8:
        case 16:
            *base = BASE_HALF;
            break;
        case 32:
            *base = BASE_FLOAT;
            break;
        case 64:
            *base = BASE_DOUBLE;
            break;
        }
        return S_OK;
    }
    if (groups & 16) {
        for (unsigned int i = 0; i < 2; i++) {
            int general = i ? left : right;
            int special = i ? right : left;
            if (general == BASE_NULL) {
                *base = special;
                return S_OK;
            }
            if (general == BASE_TEXTURE) {
                if (special >= BASE_TEXTURE && special <= BASE_TEXTURE_CUBE) {
                    *base = special;
                    return S_OK;
                }
            } else if (general == BASE_SAMPLER) {
                if (special >= BASE_SAMPLER && special <= BASE_SAMPLER_CUBE) {
                    *base = special;
                    return S_OK;
                }
            }
        }
    }
    return E_FAIL;
}

// Objects are allowed outside functions only.
CNode *CShaderParser::CheckLiteral(CNode *literal)
{
    for (CNodeScope *scope = Scope; scope; scope = (CNodeScope *)scope->Parent) {
        if (scope->Scope == SCOPE_FUNCTION || scope->Scope == SCOPE_BLOCK
            || scope->Scope == SCOPE_LOOP) {
            ErrorAt(this, &Token, 3064, "object literals are not allowed inside functions");
            return NULL;
        }
    }
    return literal;
}

// Gives each value the kind that its component of a type has; returns how many there are.
unsigned int CShaderParser::SetValueTypes(CNode *type, ShaderValue *values)
{
    unsigned int count = 0;
    if (!type) {
        return 0;
    }
    switch (type->Kind) {
    case NODE_LIST:
        while (type && type->Kind == NODE_LIST) {
            count += SetValueTypes(type->Value, values + count);
            type = type->Next;
        }
        if (type) {
            count += SetValueTypes(type, values + count);
        }
        break;
    case NODE_DECLARATION:
        count = SetValueTypes(((CNodeDeclaration *)type)->Type, values);
        break;
    case NODE_ARRAY:
        for (unsigned int i = 0; i < ((CNodeArray *)type)->Count; i++) {
            count += SetValueTypes(((CNodeArray *)type)->Type, values + count);
        }
        break;
    case NODE_TYPE: {
        int kind = VALUE_FLOAT;
        count = ((CNodeType *)type)->Columns * ((CNodeType *)type)->Rows;
        switch (((CNodeType *)type)->Base) {
        case BASE_BOOL:
            kind = VALUE_BOOL;
            break;
        case BASE_INTEGER_LITERAL:
        case BASE_INTEGER_8:
        case BASE_INTEGER_16:
        case BASE_INTEGER_32:
            kind = VALUE_INTEGER;
            break;
        case BASE_UNSIGNED_LITERAL:
        case BASE_UNSIGNED_8:
        case BASE_UNSIGNED_16:
        case BASE_UNSIGNED_32:
            kind = VALUE_UNSIGNED;
            break;
        case BASE_FLOAT_LITERAL:
        case BASE_HALF:
        case BASE_FLOAT:
        case BASE_DOUBLE:
            kind = VALUE_FLOAT;
            break;
        case BASE_SAMPLER:
        case BASE_SAMPLER_1D:
        case BASE_SAMPLER_2D:
        case BASE_SAMPLER_3D:
        case BASE_SAMPLER_CUBE:
            kind = VALUE_NODE;
            break;
        case BASE_NULL:
        case BASE_STRING:
        case BASE_TEXTURE:
        case BASE_TEXTURE_1D:
        case BASE_TEXTURE_2D:
        case BASE_TEXTURE_3D:
        case BASE_TEXTURE_CUBE:
        case BASE_PIXEL_SHADER:
        case BASE_VERTEX_SHADER:
        case BASE_PIXEL_FRAGMENT:
        case BASE_VERTEX_FRAGMENT:
            kind = VALUE_STRING;
            break;
        }
        for (unsigned int i = 0; i < count; i++) {
            values[i].Type = kind;
        }
        break;
    }
    case NODE_VARIABLE:
        count = SetValueTypes(((CNodeVariable *)type)->Type, values);
        break;
    }
    return count;
}

// Reads a value of any kind as a number.
int CShaderParser::ValueToDouble(double *number, const ShaderValue *value, const ShaderToken *token)
{
    switch (value->Type) {
    case VALUE_BOOL:
        *number = value->Integer ? 1.0 : 0.0;
        return S_OK;
    case VALUE_INTEGER:
        *number = value->Integer;
        return S_OK;
    case VALUE_UNSIGNED:
        *number = (unsigned int)value->Integer;
        return S_OK;
    case VALUE_FLOAT:
        *number = value->Float;
        return S_OK;
    }
    return E_FAIL;
}

// Tells whether nothing can be stored in an expression.
int CShaderParser::IsReadOnly(CNode *node)
{
    while (node && node->Kind == NODE_LIST) {
        if (IsReadOnly(node->Value)) {
            return 1;
        }
        node = node->Next;
    }
    if (!node) {
        return 0;
    }
    if (node->Kind == NODE_VALUE) {
        return ((CNodeValue *)node)->Constant.Type != VALUE_VARIABLE;
    }
    if (node->Kind == NODE_EXPRESSION) {
        switch (((CNodeExpression *)node)->Operation) {
        case OPERATION_LIST:
        case OPERATION_KEEP_LEFT:
        case OPERATION_INDEX:
        case OPERATION_SWIZZLE:
            return IsReadOnly(((CNodeExpression *)node)->Left);
        case OPERATION_INITIALIZE:
        case OPERATION_ASSIGN:
        case OPERATION_CALL:
        case OPERATION_INTRINSIC:
            return 0;
        }
        return 1;
    }
    return 0;
}

// Tells whether the compiler can work an expression out by itself.
int CShaderParser::IsConstantExpression(CNode *node)
{
    while (node && node->Kind == NODE_LIST) {
        if (!IsConstantExpression(node->Value)) {
            return 0;
        }
        node = node->Next;
    }
    if (!node) {
        return 1;
    }
    if (node->Kind == NODE_VALUE) {
        return ((CNodeValue *)node)->Constant.Type != VALUE_VARIABLE;
    }
    if (node->Kind == NODE_EXPRESSION) {
        CNodeExpression *expression = (CNodeExpression *)node;
        switch (expression->Operation) {
        case OPERATION_INITIALIZE:
        case OPERATION_ASSIGN:
        case OPERATION_CALL:
            return 0;
        case OPERATION_INTRINSIC:
            switch (((CNodeValue *)expression->Left->Value)->Constant.Integer) {
            case 9:
            case 26:
            case 40:
            case 61:
            case 68:
            case 69:
            case 70:
            case 72:
            case 73:
            case 74:
            case 76:
            case 77:
            case 78:
            case 80:
            case 81:
            case 82:
                return 0;
            }
            if (!IsConstantExpression(expression->Right->Value)
                || !IsConstantExpression(expression->Right->Next)) {
                return 0;
            }
            return 1;
        case 27:
            if (!expression->Right || expression->Right->Kind != NODE_EXPRESSION) {
                return 0;
            }
            return IsConstantExpression(((CNodeExpression *)expression->Right)->Right);
        default:
            if (!IsConstantExpression(expression->Left)
                || !IsConstantExpression(expression->Right)) {
                return 0;
            }
            return 1;
        }
    }
    return 1;
}

// Gives an expression the dimensions of its type.
void CShaderParser::SetDimensions(CNode *node)
{
    if (!node || node->Kind != NODE_EXPRESSION) {
        return;
    }
    CNodeExpression *expression = (CNodeExpression *)node;
    CNode *type = expression->Type;
    if (!type) {
        expression->Rows = 0;
        expression->Columns = 0;
    } else if (type->Kind == NODE_TYPE) {
        expression->Rows = ((CNodeType *)type)->Rows;
        expression->Columns = ((CNodeType *)type)->Columns;
    } else {
        expression->Rows = 1;
        expression->Columns = CountComponents(type);
    }
}

// Makes a list with one statement that holds an expression.
CNode *CShaderParser::MakeStatement(CNode *expression)
{
    CNodeStatement *statement = new CNodeStatement;
    if (!statement) {
        return NULL;
    }
    statement->Statement = STATEMENT_BLOCK;
    CNodeList *list;
    if ((expression && !(statement->First = expression->Copy()))
        || !(list = new CNodeList(statement, NULL, "Stmts"))) {
        delete statement;
        return NULL;
    }
    return list;
}

// Makes a list with one loop: what runs before it, its test, its step and its body.
CNode *CShaderParser::MakeLoop(CNode *first, CNodeExpression *condition, CNode *step, CNode *body)
{
    if (condition && (condition->Columns * condition->Rows != 1 || !IsNumeric(condition->Type))) {
        ErrorAt(this, &condition->Token, 3019, "float expected");
        return NULL;
    }
    CNodeStatement *statement = new CNodeStatement;
    if (!statement) {
        return NULL;
    }
    statement->Statement = STATEMENT_LOOP;
    CNodeList *list;
    if ((first && !(statement->First = first->Copy()))
        || (condition && !(statement->Condition = condition->Copy()))
        || (step && !(statement->Step = MakeStatement(step)))
        || (body && !(statement->Body = body->Copy()))
        || !(list = new CNodeList(statement, NULL, "Stmts"))) {
        delete statement;
        return NULL;
    }
    return list;
}

// Drops the rest of the line.
CNode *CShaderParser::SkipLine()
{
    Tokenizer->EnterBlock(1);
    Tokenizer->LeaveBlock();
    return NULL;
}

// Hands an asm block to the assembler and keeps the code.
CNode *CShaderParser::ParseAssembly(int bLookUp)
{
    CNodeAssembly *node = NULL;
    CShaderAssembler assembler;
    CShaderNameLookup *lookup = NULL;
    if (bLookUp) {
        lookup = new CShaderNameLookup(this, Scope);
        if (!lookup) {
            goto done;
        }
    }
    node = new CNodeAssembly(&Token, NULL);
    if (!node) {
        goto done;
    }
    if (FAILED(assembler.Assemble(Tokenizer, Flags & 5, lookup, &node->Code))) {
        bError = 1;
        delete node;
        node = NULL;
    }
done:
    delete lookup;
    return node;
}

// Joins a number and the name behind it, as in "2D".
CNode *CShaderParser::PasteName(CNode *number, CNode *name)
{
    if (!number || number->Kind != NODE_TOKEN
        || ((CNodeToken *)number)->Token.Type != TOKEN_INTEGER) {
        return NULL;
    }
    if (!name || name->Kind != NODE_TOKEN || ((CNodeToken *)name)->Token.Type != TOKEN_IDENTIFIER) {
        return NULL;
    }
    CNodeToken *node = new CNodeToken(&((CNodeToken *)name)->Token);
    if (!node) {
        return NULL;
    }
    char digits[16];
    unsigned int value = ((CNodeToken *)number)->Token.Integer;
    const char *text = ((CNodeToken *)name)->Token.Name;
    _snprintf(digits, sizeof(digits), "%u", value);
    digits[sizeof(digits) - 1] = 0;
    unsigned int size = strlen(digits) + strlen(text) + 1;
    char *pasted = (char *)Tokenizer->Allocate(size);
    if (!pasted) {
        delete node;
        return NULL;
    }
    _snprintf(pasted, size, "%u%s", value, text);
    pasted[size - 1] = 0;
    node->Token.Name = pasted;
    return node;
}

// Compares a function with the profile and the parameters of another; 0 when they agree.
int CShaderParser::CompareSignatures(CNodeFunction *function, CNodeToken *profile,
    CNode *parameters, int unk4)
{
    ShaderProfile first;
    ShaderProfile second;
    if ((profile == NULL) != (function->Profile == NULL)) {
        return -1;
    }
    if (profile) {
        if (SUCCEEDED(FindProfile(((CNodeToken *)function->Profile)->Token.Name, 0, &first))
            && SUCCEEDED(FindProfile(profile->Token.Name, 0, &second))) {
            if (first.Version != second.Version) {
                return -1;
            }
        } else if (strcmp(profile->Token.Name,
            ((CNodeToken *)function->Profile)->Token.Name) != 0) {
            return -1;
        }
    }
    CNode *own = function->Parameters;
    while (own && parameters) {
        CNodeVariable *left = (CNodeVariable *)((CNodeDeclaration *)own->Value)->Type;
        CNodeVariable *right = (CNodeVariable *)((CNodeDeclaration *)parameters->Value)->Type;
        if (left->Usage != right->Usage || !TypesEqual(left->Type, right->Type)) {
            return -1;
        }
        for (own = own->Next; own && own->Value->Kind != NODE_DECLARATION; own = own->Next) {
        }
        for (parameters = parameters->Next; parameters
            && parameters->Value->Kind != NODE_DECLARATION;
            parameters = parameters->Next) {
        }
    }
    if (own || parameters) {
        return -1;
    }
    return NULL;
}

// Weighs a conversion: a higher number is a worse fit, 0 needs none.
unsigned int CShaderParser::ConversionCost(CNode *to, CNode *from)
{
    unsigned int cost = 0;
    unsigned int toCount = CountComponents(to);
    unsigned int fromCount = CountComponents(from);
    if (TypesEqual(to, from)) {
        return 0;
    }
    int bNarrow = 0;
    int bWiden = 0;
    CNodeType toType;
    CNodeType fromType;
    for (unsigned int i = 0; i < toCount && i < fromCount; i++) {
        int base;
        if (FAILED(GetComponentType(to, i, &toType)) || FAILED(GetComponentType(from, i, &fromType))
            || FAILED(PromoteBase(&toType, &fromType, &base))) {
            bNarrow = 1;
            bWiden = 1;
        } else {
            if (base != toType.Base) {
                bNarrow = 1;
            }
            if (base != fromType.Base) {
                bWiden = 1;
            }
        }
        if (bNarrow && bWiden) {
            break;
        }
    }
    if (fromCount < toCount) {
        cost = 4;
    }
    if (bNarrow) {
        cost += 0x200;
    }
    if (bWiden) {
        cost += 0x10000;
    }
    if (toCount < fromCount) {
        cost += 0x800000;
    }
    return cost;
}

// Applies const, row_major and column_major to a type.
int CShaderParser::ApplyUsage(CNodeUsage *usage, CNode *type)
{
    int flags = usage->Flags;
    if (flags & TYPE_CONST) {
        SetConst(type, 1);
    }
    if (type && type->Kind == NODE_TYPE && ((CNodeType *)type)->Class == CLASS_MATRIX) {
        if (!(flags & (TYPE_ROW_MAJOR | TYPE_COLUMN_MAJOR))) {
            flags |= Tokenizer->DefaultTypeFlags;
        }
        if (!(flags & (TYPE_ROW_MAJOR | TYPE_COLUMN_MAJOR))) {
            if (Flags & 0x10) {
                flags |= TYPE_ROW_MAJOR;
            } else if (Flags & 0x20) {
                flags |= TYPE_COLUMN_MAJOR;
            }
        }
        if (flags & TYPE_ROW_MAJOR) {
            ((CNodeType *)type)->Flags =
                (((CNodeType *)type)->Flags & ~TYPE_COLUMN_MAJOR) | TYPE_ROW_MAJOR;
        }
        if (flags & TYPE_COLUMN_MAJOR) {
            ((CNodeType *)type)->Flags =
                (((CNodeType *)type)->Flags & ~TYPE_ROW_MAJOR) | TYPE_COLUMN_MAJOR;
        }
    } else if (flags & (TYPE_ROW_MAJOR | TYPE_COLUMN_MAJOR)) {
        ErrorAt(this, &Token, 3077,
            "non-matrix types cannot be declared 'row_major' or 'column_major'");
        return E_FAIL;
    }
    return S_OK;
}

// Finds the type in which two operands meet.
int CShaderParser::CommonType(CNode *first, CNode *second, CNode **left, CNode **right,
    CNode **result)
{
    if (!left || !right) {
        return E_FAIL;
    }
    *left = NULL;
    *right = NULL;
    if (result) {
        *result = NULL;
    }
    if (!first && !second) {
        return S_OK;
    }
    if (!first || !second) {
        return E_FAIL;
    }
    CNode *type;
    if (CountComponents(first) >= CountComponents(second) && IsConvertible(first, second, 0)) {
        type = first;
    } else if (IsConvertible(second, first, 0)) {
        type = second;
    } else if (IsConvertible(first, second, 0)) {
        type = first;
    } else {
        return E_FAIL;
    }
    int base;
    int hr = PromoteBase(first, second, &base);
    if (FAILED(hr)) {
        return hr;
    }
    if (((CNodeType *)type)->Base != base) {
        CNodeType *copy = (CNodeType *)type->Copy();
        if (!copy) {
            return E_OUTOFMEMORY;
        }
        copy->Base = base;
        type = copy;
    }
    if (result) {
        *result = type->Copy();
        if (!*result) {
            delete type;
            return E_OUTOFMEMORY;
        }
        SetConst(*result, 1);
    }
    *left = type;
    *right = type;
    return S_OK;
}

// Makes an expression for a number that the shader spells out.
CNode *CShaderParser::MakeConstant(int base, int integer, double number, const ShaderToken *token)
{
    int kind = VALUE_UNSIGNED;
    switch (base) {
    case BASE_BOOL:
        kind = VALUE_BOOL;
        break;
    case BASE_INTEGER_LITERAL:
    case BASE_INTEGER_8:
    case BASE_INTEGER_16:
    case BASE_INTEGER_32:
        kind = VALUE_INTEGER;
        break;
    case BASE_UNSIGNED_LITERAL:
    case BASE_UNSIGNED_8:
    case BASE_UNSIGNED_16:
    case BASE_UNSIGNED_32:
        kind = VALUE_UNSIGNED;
        break;
    case BASE_FLOAT_LITERAL:
    case BASE_HALF:
    case BASE_FLOAT:
    case BASE_DOUBLE:
        kind = VALUE_FLOAT;
        break;
    }
    CNodeExpression *expression = new CNodeExpression(NULL, OPERATION_LIST, NULL, NULL, 1, token);
    if (!expression) {
        return NULL;
    }
    expression->Type = new CNodeType(CLASS_SCALAR, base, 1, 1, TYPE_CONST);
    if (!expression->Type) {
        delete expression;
        return NULL;
    }
    if (kind == VALUE_FLOAT) {
        expression->Left = new CNodeValue(VALUE_FLOAT, number, token);
    } else {
        expression->Left = new CNodeValue(kind, integer, token);
    }
    if (!expression->Left) {
        delete expression;
        return NULL;
    }
    CNodeList *list = new CNodeList(expression->Left, NULL, "Value");
    if (!list) {
        delete expression;
        return NULL;
    }
    expression->Left = list;
    SetDimensions(expression);
    return expression;
}

// Makes an expression for a token that is a number.
CNode *CShaderParser::MakeLiteral(CNode *node)
{
    int integer = 0;
    double number = 0.0;
    const ShaderToken *token = &Token;
    int base = BASE_UNSIGNED_LITERAL;
    if (node && node->Kind == NODE_TOKEN) {
        token = &((CNodeToken *)node)->Token;
        switch (token->Type) {
        case TOKEN_INTEGER:
            base = token->Integer & 0x80000000 ? BASE_UNSIGNED_LITERAL : BASE_INTEGER_LITERAL;
            integer = token->Integer;
            break;
        case TOKEN_UNSIGNED:
            base = BASE_INTEGER_32;
            integer = token->Integer;
            break;
        case TOKEN_BOOLEAN:
            base = BASE_UNSIGNED_32;
            integer = token->Integer;
            break;
        case TOKEN_HALF:
            base = BASE_FLOAT_LITERAL;
            number = token->Float;
            break;
        case TOKEN_FLOAT:
            base = BASE_HALF;
            number = token->Float;
            break;
        case TOKEN_DOUBLE:
            base = BASE_FLOAT;
            number = token->Float;
            break;
        case TOKEN_FLOAT_LITERAL:
            base = BASE_DOUBLE;
            number = token->Float;
            break;
        }
    }
    return MakeConstant(base, integer, number, token);
}

// Makes an expression for the string that was just read.
CNode *CShaderParser::MakeString(CNode *node)
{
    if (!node) {
        return NULL;
    }
    const ShaderToken *token = &((CNodeToken *)node)->Token;
    ID3DXBuffer *string = NULL;
    unsigned int size = strlen(Token.Name) + 1;
    CNodeList *list;
    CNodeExpression *expression = new CNodeExpression(NULL, OPERATION_LIST, NULL, NULL, 1, token);
    if (!expression) {
        goto fail;
    }
    expression->Type = new CNodeType(CLASS_OBJECT, BASE_STRING, 1, 1, TYPE_CONST);
    if (!expression->Type) {
        goto fail;
    }
    if (FAILED(D3DXCreateBuffer(size, &string))) {
        goto fail;
    }
    expression->Left = new CNodeValue(VALUE_STRING, string, token);
    if (!expression->Left) {
        goto fail;
    }
    memcpy(string->GetBufferPointer(), Token.Name, size);
    list = new CNodeList(expression->Left, NULL, "Value");
    if (!list) {
        goto fail;
    }
    expression->Left = list;
    SetDimensions(expression);
    if (string) {
        string->Release();
    }
    return expression;
fail:
    if (string) {
        string->Release();
        string = NULL;
    }
    delete expression;
    return NULL;
}

// Makes an expression for the values between two braces.
CNode *CShaderParser::MakeValueList(CNode *node, CNode *values)
{
    if (node->Kind == NODE_LIST) {
        while (node->Value->Kind != NODE_TOKEN) {
            node = node->Next;
        }
        node = node->Value;
    }
    CNodeExpression *expression = new CNodeExpression(NULL, OPERATION_LIST, NULL, NULL, 1,
        &((CNodeToken *)node)->Token);
    if (!expression) {
        return NULL;
    }
    CNode **link;
    CNode *value;
    if (values) {
        expression->Left = values->Copy();
        if (!expression->Left) {
            goto fail;
        }
    }
    link = &expression->Type;
    for (value = expression->Left; value; value = value->Next) {
        CNodeExpression *element = (CNodeExpression *)value->Value;
        if (element && element->Kind == NODE_EXPRESSION && element->Type) {
            *link = new CNodeList(NULL, NULL, "Types");
            if (!*link) {
                goto fail;
            }
            (*link)->Value = CopyNode(element->Type);
            if (!(*link)->Value) {
                goto fail;
            }
            link = &(*link)->Next;
        }
    }
    SetDimensions(expression);
    return expression;
fail:
    delete expression;
    return NULL;
}

// Makes an expression for compiled code; the first word of the code tells its kind.
CNode *CShaderParser::MakeShader(CNode *node)
{
    if (!node || node->Kind != NODE_ASSEMBLY) {
        return NULL;
    }
    CNodeAssembly *assembly = (CNodeAssembly *)node;
    if (!assembly->Code || assembly->Code->GetBufferSize() < sizeof(unsigned int)) {
        return NULL;
    }
    int base;
    switch (*(unsigned int *)assembly->Code->GetBufferPointer() & 0xffff0000) {
    case 0xffff0000:
        base = BASE_PIXEL_SHADER;
        break;
    case 0xfffe0000:
        base = BASE_VERTEX_SHADER;
        break;
    case 0x7fff0000:
        base = BASE_PIXEL_FRAGMENT;
        break;
    case 0x7ffe0000:
        base = BASE_VERTEX_FRAGMENT;
        break;
    default:
        return NULL;
    }
    CNodeList *list;
    CNodeExpression *expression = new CNodeExpression(NULL, OPERATION_LIST, NULL, NULL, 1,
        &assembly->Token);
    if (!expression) {
        return NULL;
    }
    expression->Type = new CNodeType(CLASS_OBJECT, base, 1, 1, TYPE_CONST);
    if (!expression->Type) {
        goto fail;
    }
    expression->Left = new CNodeValue(VALUE_STRING, assembly->Code, &assembly->Token);
    if (!expression->Left) {
        goto fail;
    }
    list = new CNodeList(expression->Left, NULL, "Value");
    if (!list) {
        goto fail;
    }
    expression->Left = list;
    SetDimensions(expression);
    return expression;
fail:
    delete expression;
    return NULL;
}

// Makes an expression for a sampler and its states.
CNode *CShaderParser::MakeSampler(CNode *states)
{
    CNodeValue *value;
    CNodeList *list;
    CNodeExpression *expression = new CNodeExpression(NULL, OPERATION_LIST, NULL, NULL, 1, &Token);
    if (!expression) {
        return NULL;
    }
    expression->Type = new CNodeType(CLASS_OBJECT, BASE_SAMPLER, 1, 1, TYPE_CONST);
    if (!expression->Type) {
        goto fail;
    }
    value = new CNodeValue(VALUE_NODE, (CNode *)NULL, &Token);
    if (!value) {
        goto fail;
    }
    expression->Left = value;
    if (states) {
        value->Constant.Node = CopyNode(states);
        if (!value->Constant.Node) {
            goto fail;
        }
    }
    list = new CNodeList(expression->Left, NULL, "Value");
    if (!list) {
        goto fail;
    }
    expression->Left = list;
    SetDimensions(expression);
    return expression;
fail:
    delete expression;
    return NULL;
}

// Stores a value in the kind that the target has; fractions are rounded for whole numbers.
int CShaderParser::ConvertValue(ShaderValue *to, const ShaderValue *from, const ShaderToken *token)
{
    switch (to->Type) {
    case VALUE_BOOL:
        switch (from->Type) {
        case VALUE_BOOL:
            to->Integer = from->Integer != 0;
            return S_OK;
        case VALUE_INTEGER:
            to->Integer = from->Integer != 0;
            return S_OK;
        case VALUE_UNSIGNED:
            to->Integer = from->Integer != 0;
            return S_OK;
        case VALUE_FLOAT:
            to->Integer = 0.0 != from->Float;
            return S_OK;
        }
        break;
    case VALUE_INTEGER:
        switch (from->Type) {
        case VALUE_BOOL:
            to->Integer = from->Integer != 0;
            return S_OK;
        case VALUE_INTEGER:
            to->Integer = from->Integer;
            return S_OK;
        case VALUE_UNSIGNED:
            to->Integer = from->Integer;
            return S_OK;
        case VALUE_FLOAT:
            to->Integer = (int)(from->Float >= 0.0 ? from->Float + 1e-6 : from->Float - 1e-6);
            return S_OK;
        }
        break;
    case VALUE_UNSIGNED:
        switch (from->Type) {
        case VALUE_BOOL:
            to->Integer = from->Integer != 0;
            return S_OK;
        case VALUE_INTEGER:
            to->Integer = from->Integer;
            return S_OK;
        case VALUE_UNSIGNED:
            to->Integer = from->Integer;
            return S_OK;
        case VALUE_FLOAT:
            to->Integer = (int)(from->Float >= 0.0 ? from->Float + 1e-6 : from->Float - 1e-6);
            return S_OK;
        }
        break;
    case VALUE_FLOAT:
        switch (from->Type) {
        case VALUE_BOOL:
            to->Float = from->Integer != 0;
            return S_OK;
        case VALUE_INTEGER:
            to->Float = from->Integer;
            return S_OK;
        case VALUE_UNSIGNED:
            to->Float = (unsigned int)from->Integer;
            return S_OK;
        case VALUE_FLOAT:
            to->Float = from->Float;
            return S_OK;
        }
        break;
    case VALUE_NODE:
        switch (from->Type) {
        case VALUE_NODE:
            to->Node = from->Node;
            return S_OK;
        }
        // A string may take the place of a node.
    case VALUE_STRING:
        switch (from->Type) {
        case VALUE_NODE:
            to->Type = VALUE_NODE;
            to->Node = from->Node;
            return S_OK;
        case VALUE_STRING:
            to->String = from->String;
            return S_OK;
        }
        break;
    }
    return E_FAIL;
}

// Reads a value as a whole number; fractions are rounded.
int CShaderParser::ValueToInteger(int *integer, const ShaderValue *value, const ShaderToken *token)
{
    switch (value->Type) {
    case VALUE_BOOL:
        *integer = value->Integer != 0;
        return S_OK;
    case VALUE_INTEGER:
        *integer = value->Integer;
        return S_OK;
    case VALUE_UNSIGNED:
        *integer = value->Integer;
        return S_OK;
    case VALUE_FLOAT:
        *integer = (int)(value->Float >= 0.0 ? value->Float + 1e-6 : value->Float - 1e-6);
        return S_OK;
    }
    return E_FAIL;
}

// Stores a number in the kind that a value has.
int CShaderParser::SetValue(ShaderValue *value, double number, const ShaderToken *token)
{
    switch (value->Type) {
    case VALUE_BOOL:
        value->Integer = 0.0 != number ? 1 : 0;
        return S_OK;
    case VALUE_INTEGER:
        value->Integer = (int)(number >= 0.0 ? number + 1e-6 : number - 1e-6);
        return S_OK;
    case VALUE_UNSIGNED:
        value->Integer = (int)(number >= 0.0 ? number + 1e-6 : number - 1e-6);
        return S_OK;
    case VALUE_FLOAT:
        value->Float = number;
        return S_OK;
    }
    return E_FAIL;
}

// Weighs how well a function fits a call; -1 when it does not.
int CShaderParser::MatchFunction(CNodeFunction *function, CNodeToken *profile, CNode *arguments,
    int flags)
{
    int cost = 0;
    if (profile && function->Profile) {
        ShaderProfile own;
        ShaderProfile asked;
        if (SUCCEEDED(FindProfile(((CNodeToken *)function->Profile)->Token.Name, 0, &own))
            && SUCCEEDED(FindProfile(profile->Token.Name, 0, &asked))) {
            if (own.Version != asked.Version) {
                if ((asked.Version ^ own.Version) & 0xffff0000) {
                    return -1;
                }
                if ((own.Version & 0xffff) && (asked.Version & 0xffff)) {
                    return -1;
                }
                cost = (asked.Version & 0xffff) ? 1 : 2;
            }
        } else if (strcmp(profile->Token.Name,
            ((CNodeToken *)function->Profile)->Token.Name) != 0) {
            return -1;
        }
    } else if ((profile == NULL) != (function->Profile == NULL)) {
        cost = 2;
    }
    CNode *parameter = function->Parameters;
    CNode *argument = arguments;
    while (parameter) {
        CNodeDeclaration *declaration = (CNodeDeclaration *)parameter->Value;
        int bDefault = 0;
        parameter = parameter->Next;
        if (parameter && parameter->Value->Kind == NODE_STATEMENT) {
            parameter = parameter->Next;
            bDefault = 1;
        }
        if ((flags & 0x10) && !(((CNodeVariable *)declaration->Type)->Usage & 0x40)) {
            continue;
        }
        if (argument) {
            CNodeVariable *variable = (CNodeVariable *)declaration->Type;
            CNode *type = variable->Type;
            CNodeExpression *value = (CNodeExpression *)argument->Value;
            CNode *valueType = value ? value->Type : NULL;
            if (variable->Usage & 0x10) {
                if (!IsConvertible(type, valueType, 0)) {
                    return -1;
                }
                cost += ConversionCost(type, valueType);
            }
            if (variable->Usage & 0x20) {
                if (IsConst(valueType)) {
                    return -1;
                }
                if (!IsConvertible(valueType, type, 0)) {
                    return -1;
                }
                cost += ConversionCost(valueType, type);
            }
            argument = argument->Next;
        } else if (!bDefault) {
            return -1;
        }
    }
    if (argument) {
        return -1;
    }
    return cost;
}

// Puts a copy of a usage on the stack and applies it to its type.
int CShaderParser::PushUsage(CNode *usage)
{
    CNodeList *list = new CNodeList(NULL, Usages, "UsageType");
    if (!list) {
        CheckProduction(NULL);
        return E_OUTOFMEMORY;
    }
    Usages = list;
    if (!usage) {
        return S_OK;
    }
    CNodeUsage *copy = (CNodeUsage *)CopyNode(usage);
    list->Value = copy;
    if (!copy) {
        CheckProduction(NULL);
        return E_OUTOFMEMORY;
    }
    int hr = ApplyUsage(copy, copy->Type);
    if (FAILED(hr)) {
        return hr;
    }
    copy->Flags &= ~(TYPE_CONST | TYPE_ROW_MAJOR | TYPE_COLUMN_MAJOR);
    return S_OK;
}

// Finds a declaration by its name, from the innermost scope outwards. Some types need none.
int CShaderParser::LookUp(int kind, const ShaderToken *name, CNode *profile, CNode *arguments,
    CNodeScope *scope, int flags, CNode **found, CNode **values)
{
    CNodeDeclaration *matches[64];
    CNode *list;
    if (found) {
        *found = NULL;
    }
    if (values) {
        *values = NULL;
    }
    unsigned int bestCost = (unsigned int)-1;
    unsigned int matchCount = 0;
    for (; scope && bestCost != 0; scope = (CNodeScope *)scope->Parent) {
        for (list = scope->Declarations; list && bestCost != 0; list = list->Next) {
            CNodeDeclaration *declaration = (CNodeDeclaration *)list->Value;
            if (strcmp(name->Name, ((CNodeToken *)declaration->Name)->Token.Name) != 0) {
                continue;
            }
            if (kind != declaration->Declaration) {
                if (flags & 5) {
                    ErrorAt(this, name, 3005, "'%s': identifier represents a %s, not a %s",
                        name->Name, DeclarationNames[declaration->Declaration],
                        DeclarationNames[kind]);
                }
                if (found) {
                    *found = NULL;
                }
                return E_FAIL;
            }
            unsigned int cost = 0;
            if (flags & 4) {
                cost = MatchFunction((CNodeFunction *)declaration->Type, (CNodeToken *)profile,
                    arguments, flags);
            }
            if (flags & 8) {
                cost += CompareSignatures((CNodeFunction *)declaration->Type, (CNodeToken *)profile,
                    arguments,
                    flags);
            }
            if (cost == (unsigned int)-1) {
                continue;
            }
            if (cost < bestCost) {
                matchCount = 0;
                bestCost = cost;
            }
            if (cost == bestCost && matchCount < 64) {
                matches[matchCount++] = declaration;
            }
            if (bestCost == 0 && declaration->bHidden && !declaration->bWarned) {
                CNode *other;
                CNodeScope *parent = (CNodeScope *)scope->Parent;
                if (parent && parent->Scope == SCOPE_LOOP) {
                    for (other = parent->Declarations; other; other = other->Next) {
                        CNodeDeclaration *outer = (CNodeDeclaration *)other->Value;
                        if (!outer->bHidden
                            && strcmp(name->Name, ((CNodeToken *)outer->Name)->Token.Name) == 0) {
                            WarningAt(this, name, 3078,
                                "'%s': loop control variable used outside for-loop scope conflicts "
                                "with a previous declaration in the outer scope; most recent "
                                "definition used", name->Name);
                            declaration->bWarned = 1;
                            break;
                        }
                    }
                }
                for (other = list->Next; other; other = other->Next) {
                    CNodeDeclaration *outer = (CNodeDeclaration *)other->Value;
                    if (!outer->bHidden && strcmp(name->Name,
                        ((CNodeToken *)outer->Name)->Token.Name) == 0) {
                        WarningAt(this, name, 3078,
                            "'%s': loop control variable used outside for-loop scope conflicts "
                                "with a previous declaration in the outer scope; most recent "
                                "definition used", name->Name);
                        declaration->bWarned = 1;
                        break;
                    }
                }
            }
        }
    }
    if (bestCost != (unsigned int)-1) {
        CNodeDeclaration *best = matches[0];
        if (flags & 4) {
            CNodeFunction *function = (CNodeFunction *)best->Type;
            unsigned int i;
            for (i = 1; i < matchCount; i++) {
                CNodeFunction *other = (CNodeFunction *)matches[i]->Type;
                if (!TypesEqual(function->Type, other->Type)
                    || CompareSignatures(function, (CNodeToken *)function->Profile,
                        other->Parameters, 0) == -1) {
                    break;
                }
            }
            if (i < matchCount) {
                ErrorAt(this, name, 3067, "'%s': ambiguous function call", name->Name);
            }
        }
        if (found) {
            if (flags & 2) {
                *found = best->Type;
            } else if (best->Type) {
                *found = CopyNode(best->Type);
                if (!*found) {
                    return E_OUTOFMEMORY;
                }
            }
        }
        if (values) {
            CNode *result = NULL;
            CNode **link = &result;
            for (unsigned int j = 0; j < matchCount; j++) {
                *link = new CNodeList(NULL, NULL, "Values");
                if (!*link) {
                    goto fail;
                }
                if (!((*link)->Value = new CNodeValue(VALUE_UNSIGNED, matches[j]->Id, name))) {
                    goto fail;
                }
                link = &(*link)->Next;
            }
            *values = result;
            return S_OK;
        fail:
            delete result;
            if (found && !(flags & 2)) {
                delete *found;
            }
            return E_OUTOFMEMORY;
        }
        return S_OK;
    }
    if ((flags & 2) || values) {
        goto undeclared;
    }
    if (kind == DECLARATION_TYPE) {
        int base;
        if (_stricmp(name->Name, "dword") == 0) {
            base = BASE_INTEGER_32;
            goto scalar;
        }
        if (_stricmp(name->Name, "float") == 0) {
            base = BASE_FLOAT;
scalar:
            if (found) {
                *found = new CNodeType(CLASS_SCALAR, base, 1, 1, 0);
                if (!*found) {
                    return E_OUTOFMEMORY;
                }
            }
            return S_OK;
        }
        if (_stricmp(name->Name, "vector") == 0) {
            if (found) {
                *found = new CNodeType(CLASS_VECTOR, BASE_FLOAT, 1, 4, 0);
                if (!*found) {
                    return E_OUTOFMEMORY;
                }
            }
            return S_OK;
        }
        if (_stricmp(name->Name, "matrix") == 0) {
            if (found) {
                *found = new CNodeType(CLASS_MATRIX, BASE_FLOAT, 4, 4, 0);
                if (!*found) {
                    return E_OUTOFMEMORY;
                }
            }
            return S_OK;
        }
        if (_stricmp(name->Name, "string") == 0) {
            base = BASE_STRING;
            goto object;
        }
        if (_stricmp(name->Name, "texture") == 0) {
            base = BASE_TEXTURE;
            goto object;
        }
        if (_stricmp(name->Name, "pixelshader") == 0) {
            base = BASE_PIXEL_SHADER;
            goto object;
        }
        if (_stricmp(name->Name, "vertexshader") == 0) {
            base = BASE_VERTEX_SHADER;
object:
            if (found) {
                *found = new CNodeType(CLASS_OBJECT, base, 1, 1, 0);
                if (!*found) {
                    return E_OUTOFMEMORY;
                }
            }
            return S_OK;
        }
        const char *text = name->Name;
        unsigned int length = strlen(text);
        if (length >= 4 && memcmp(text, "bool", 4) == 0) {
            base = BASE_BOOL;
            text += 4;
            length -= 4;
        } else if (length >= 3 && memcmp(text, "int", 3) == 0) {
            base = BASE_INTEGER_32;
            text += 3;
            length -= 3;
        } else if (length >= 4 && memcmp(text, "half", 4) == 0) {
            base = BASE_HALF;
            text += 4;
            length -= 4;
        } else if (length >= 5 && memcmp(text, "float", 5) == 0) {
            base = BASE_FLOAT;
            text += 5;
            length -= 5;
        } else if (length >= 6 && memcmp(text, "double", 6) == 0) {
            base = BASE_DOUBLE;
            text += 6;
            length -= 6;
        } else {
            goto undeclared;
        }
        if (length == 1) {
            if (text[0] >= '1' && text[0] < '5') {
                if (found) {
                    *found = new CNodeType(CLASS_VECTOR, base, 1, text[0] - '0', 0);
                    if (!*found) {
                        return E_OUTOFMEMORY;
                    }
                }
                return S_OK;
            }
        } else if (length == 3) {
            if (text[0] >= '1' && text[0] < '5' && text[1] == 'x' && text[2] >= '1'
                && text[2] < '5') {
                if (found) {
                    *found = new CNodeType(CLASS_MATRIX, base, text[0] - '0', text[2] - '0', 0);
                    if (!*found) {
                        return E_OUTOFMEMORY;
                    }
                }
                return S_OK;
            }
        }
    } else if (kind == DECLARATION_VARIABLE) {
        if (strcmp(name->Name, "NULL") == 0) {
            if (found) {
                CNodeVariable *variable = new CNodeVariable;
                if (!variable) {
                    return E_OUTOFMEMORY;
                }
                variable->ScopeKind = 0;
                variable->Size = 1;
                variable->Usage = 0x202;
                variable->Type = new CNodeType(CLASS_OBJECT, BASE_NULL, 1, 1, TYPE_CONST);
                if (!variable->Type) {
                    return E_OUTOFMEMORY;
                }
                variable->Value = new CNodeValue(VALUE_STRING, (ID3DXBuffer *)NULL, name);
                if (!variable->Value) {
                    return E_OUTOFMEMORY;
                }
                *found = variable;
            }
            return S_OK;
        }
    }
undeclared:
    if (flags & 1) {
        ErrorAt(this, name, 3004, "undeclared identifier '%s'", name->Name);
    }
    return S_FALSE;
}

// Makes an expression for a variable that the shader names.
CNode *CShaderParser::MakeVariable(CNode *node, CNodeVariable *variable)
{
    CNode *found = NULL;
    if (!node || node->Kind != NODE_TOKEN) {
        return NULL;
    }
    CNodeVariable *source = variable;
    CNodeList *list;
    CNodeExpression *expression;
    const ShaderToken *token = &((CNodeToken *)node)->Token;
    if (!source) {
        if (LookUp(1, token, NULL, NULL, Scope, 1, &found, NULL)) {
            source = (CNodeVariable *)found;
            goto fail2;
        }
        source = (CNodeVariable *)found;
    }
    expression = new CNodeExpression(NULL, OPERATION_LIST, NULL, NULL, 1, token);
    if (!expression) {
        goto fail2;
    }
    if (source->Value) {
        expression->Left = source->Value->Copy();
    } else {
        expression->Left = new CNodeValue(VALUE_VARIABLE, source->Id, source->Size, token);
    }
    if (!expression->Left) {
        goto fail;
    }
    expression->Type = CopyNode(source->Type);
    if (variable) {
        SetConst(expression->Type, 0);
    }
    list = new CNodeList(expression->Left, NULL, "Value");
    if (!list) {
        goto fail;
    }
    expression->Left = list;
    SetDimensions(expression);
    goto done;
fail:
    delete expression;
fail2:
    expression = NULL;
done:
    if (!variable) {
        delete source;
    }
    return expression;
}

// Turns an expression into another type, or builds a type from a list of values.
CNode *CShaderParser::MakeCast(CNode *type, CNode *value, int bConstructor, int bImplicit)
{
    CNode *found = NULL;
    const ShaderToken *token;
    CNode *valueType;
    CNode *element;
    unsigned int count;
    int bConst;
    CNodeExpression *expression;
    if (type && type->Kind == NODE_TOKEN) {
        LookUp(0, &((CNodeToken *)type)->Token, NULL, NULL, Scope, 1, &found, NULL);
        type = found;
    }
    token = &Token;
    if (bConstructor) {
        if (!type || type->Kind != NODE_TYPE || !IsNumeric(type)) {
            ErrorAt(this, token, 3037, "constructors only defined for numeric base types");
            goto fail2;
        }
        if (value && value->Kind != NODE_LIST) {
            goto fail2;
        }
        bConst = IsConst(type);
    } else {
        valueType = NULL;
        if (value) {
            if (value->Kind != NODE_EXPRESSION) {
                goto fail2;
            }
            valueType = ((CNodeExpression *)value)->Type;
            token = &((CNodeExpression *)value)->Token;
        }
        if (!IsConvertible(type, valueType, bImplicit)) {
            ConversionError(token, NULL, type, valueType, bImplicit);
            goto fail2;
        }
        bConst = IsConst(type) || IsConst(valueType);
    }
    bConst |= IsReadOnly(value);
    expression = new CNodeExpression(NULL, OPERATION_LIST, NULL, NULL, 1, token);
    if (!expression) {
        goto fail2;
    }
    if (type) {
        expression->Type = type->Copy();
        if (!expression->Type) {
            goto fail;
        }
    }
    if (value) {
        expression->Left = value->Copy();
        if (!expression->Left) {
            goto fail;
        }
    }
    if (bConstructor) {
        for (element = expression->Left; element; element = element->Next) {
            CNodeExpression *item = (CNodeExpression *)element->Value;
            if (item && item->Kind == NODE_EXPRESSION) {
                if (!IsNumeric(item->Type)) {
                    ErrorAt(this, token, 3017,
                        "cannot convert from 'object type' to 'numeric type'");
                    goto fail;
                }
                if (!bConst) {
                    bConst = IsConst(((CNodeExpression *)element->Value)->Type);
                }
            }
        }
    }
    if (bConst) {
        SetConst(expression->Type, 1);
    }
    if (bConstructor) {
        count = 0;
        for (element = expression->Left; element; element = element->Next) {
            CNodeExpression *item = (CNodeExpression *)element->Value;
            if (item && item->Kind == NODE_EXPRESSION) {
                count += CountComponents(item->Type);
            }
        }
        if (count != CountComponents(expression->Type)) {
            ErrorAt(this, token, 3014, "incorrect number of arguments to numeric-type constructor");
        }
    }
    SetDimensions(expression);
    goto done;
fail:
    delete expression;
fail2:
    expression = NULL;
done:
    delete found;
    return expression;
}

// Makes an expression that takes one value or the other, by a condition.
CNode *CShaderParser::MakeConditional(CNode *condition, CNode *positive, CNode *negative)
{
    if ((condition && condition->Kind != NODE_EXPRESSION) || (positive
        && positive->Kind != NODE_EXPRESSION)
        || (negative && negative->Kind != NODE_EXPRESSION)) {
        return NULL;
    }
    const ShaderToken *token = condition ? &((CNodeExpression *)condition)->Token : &Token;
    CNode *conditionType = condition ? ((CNodeExpression *)condition)->Type : NULL;
    CNode *positiveType = positive ? ((CNodeExpression *)positive)->Type : NULL;
    CNode *negativeType = negative ? ((CNodeExpression *)negative)->Type : NULL;
    CNode *positiveCast = positiveType;
    CNode *negativeCast = negativeType;
    CNode *testType = NULL;
    CNodeExpression *values;
    CNodeExpression *expression = new CNodeExpression(NULL, OPERATION_CONDITIONAL, NULL, NULL, 1,
        token);
    if (!expression) {
        goto fail2;
    }
    if (!IsNumeric(conditionType)) {
        ErrorAt(this, token, 3020, "conditional must be numeric");
        goto fail;
    }
    if (FAILED(CommonType(positiveType, negativeType, &positiveCast, &negativeCast,
        &expression->Type))) {
        ErrorAt(this, token, 3020, "type mismatch between conditional values");
        goto fail;
    }
    if (expression->Type) {
        if (expression->Type->Kind == NODE_TYPE) {
            testType = new CNodeType(CLASS_MATRIX, BASE_BOOL, ((CNodeType *)expression->Type)->Rows,
                ((CNodeType *)expression->Type)->Columns, TYPE_CONST);
        } else {
            testType = new CNodeType(CLASS_MATRIX, BASE_BOOL, 1, CountComponents(expression->Type),
                TYPE_CONST);
        }
        if (!testType) {
            goto fail;
        }
    }
    if (!IsConvertible(testType, conditionType, 0)) {
        ErrorAt(this, token, 3020, "dimension of conditional does not match value");
        goto fail;
    }
    if (condition) {
        if (!(expression->Left = MakeCast(testType, condition, 0, 0))) {
            goto fail;
        }
    }
    values = new CNodeExpression(NULL, OPERATION_LIST, NULL, NULL, 1, token);
    expression->Right = values;
    if (!values) {
        goto fail;
    }
    if (!(values->Type = new CNodeList(NULL, NULL, "Types"))) {
        goto fail;
    }
    if (positiveCast) {
        if (!(values->Type->Value = positiveCast->Copy())) {
            goto fail;
        }
    }
    if (!(values->Left = new CNodeList(NULL, NULL, "Value"))) {
        goto fail;
    }
    if (positive) {
        if (positiveType != positiveCast && !TypesEqual(positiveType, positiveCast)) {
            values->Left->Value = MakeCast(positiveCast, positive, 0, 0);
            if (!values->Left->Value) {
                goto fail;
            }
        } else {
            values->Left->Value = CopyNode(positive);
            if (!values->Left->Value) {
                goto fail;
            }
        }
    }
    if (!(values->Type->Next = new CNodeList(NULL, NULL, "Types"))) {
        goto fail;
    }
    if (negativeCast) {
        if (!(values->Type->Next->Value = negativeCast->Copy())) {
            goto fail;
        }
    }
    if (!(values->Left->Next = new CNodeList(NULL, NULL, "Value"))) {
        goto fail;
    }
    if (negative) {
        if (negativeType != negativeCast && !TypesEqual(negativeType, negativeCast)) {
            values->Left->Next->Value = MakeCast(negativeCast, negative, 0, 0);
            if (!values->Left->Next->Value) {
                goto fail;
            }
        } else {
            values->Left->Next->Value = CopyNode(negative);
            if (!values->Left->Next->Value) {
                goto fail;
            }
        }
    }
    SetDimensions(values);
    SetDimensions(expression);
done:
    delete testType;
    if (positiveCast != positiveType && positiveCast != negativeType) {
        delete positiveCast;
    }
    if (negativeCast != positiveType && negativeCast != negativeType
        && negativeCast != positiveCast) {
        delete negativeCast;
    }
    return expression;
fail:
    delete expression;
fail2:
    expression = NULL;
    goto done;
}

// Works out the value of every component of an expression.
int CShaderParser::Evaluate(CNodeExpression *expression, ShaderValue *values)
{
    if (!expression || expression->Kind != NODE_EXPRESSION) {
        return E_FAIL;
    }
    unsigned int count = expression->Rows * expression->Columns;
    if (count != SetValueTypes(expression->Type, values)) {
        return E_FAIL;
    }
    switch (expression->Operation) {
    case OPERATION_INCREMENT:
    case OPERATION_DECREMENT:
    case OPERATION_INITIALIZE:
    case OPERATION_ASSIGN:
    case OPERATION_CALL:
    case OPERATION_COMPILE:
        return E_FAIL;
    case OPERATION_INTRINSIC:
        return EvaluateIntrinsic(expression, values);
    }
    CNodeExpression *left = NULL;
    CNodeExpression *right = NULL;
    ShaderValue *leftValues = NULL;
    ShaderValue *rightValues = NULL;
    unsigned int leftCount = 0;
    unsigned int rightCount = 0;
    int hr;
    if (expression->Left && expression->Left->Kind == NODE_EXPRESSION) {
        left = (CNodeExpression *)expression->Left;
        leftCount = left->Columns * left->Rows;
        leftValues = (ShaderValue *)operator new(leftCount * sizeof(ShaderValue));
        if (!leftValues) {
            goto memory;
        }
    }
    if (expression->Right && expression->Right->Kind == NODE_EXPRESSION) {
        right = (CNodeExpression *)expression->Right;
        rightCount = right->Columns * right->Rows;
        rightValues = (ShaderValue *)operator new(rightCount * sizeof(ShaderValue));
        if (!rightValues) {
            goto memory;
        }
    }
    if (expression->bLeftFirst) {
        if (left) {
            hr = Evaluate(left, leftValues);
            if (FAILED(hr)) {
                goto done;
            }
        }
        if (right) {
            hr = Evaluate(right, rightValues);
            if (FAILED(hr)) {
                goto done;
            }
        }
    } else {
        if (right) {
            hr = Evaluate(right, rightValues);
            if (FAILED(hr)) {
                goto done;
            }
        }
        if (left) {
            hr = Evaluate(left, leftValues);
            if (FAILED(hr)) {
                goto done;
            }
        }
    }
    switch (expression->Operation) {
    case OPERATION_CONDITIONAL: {
        for (unsigned int i = 0; i < leftCount; i++) {
            double condition;
            hr = ValueToDouble(&condition, &leftValues[i], &expression->Token);
            if (FAILED(hr)) {
                goto done;
            }
            hr = ConvertValue(&values[i], condition != 0.0
                ? &rightValues[i] : &rightValues[count + i],
                &expression->Token);
            if (FAILED(hr)) {
                goto done;
            }
        }
        break;
    }
    case OPERATION_SWIZZLE:
        if (expression->Right->Kind == NODE_VALUE) {
            int first;
            hr = ValueToInteger(&first, &((CNodeValue *)expression->Right)->Constant,
                &expression->Token);
            if (FAILED(hr)) {
                goto done;
            }
            for (unsigned int i = 0; i < count; i++) {
                hr = ConvertValue(&values[i], &leftValues[first + i], &expression->Token);
                if (FAILED(hr)) {
                    goto done;
                }
            }
        } else if (expression->Right->Kind == NODE_LIST) {
            CNode *component = expression->Right;
            for (unsigned int i = 0; i < count; i++) {
                int index;
                hr = ValueToInteger(&index, &((CNodeValue *)component->Value)->Constant,
                    &expression->Token);
                if (FAILED(hr)) {
                    goto done;
                }
                hr = ConvertValue(&values[i], &leftValues[index], &expression->Token);
                if (FAILED(hr)) {
                    goto done;
                }
                component = component->Next;
            }
        } else {
            goto fail;
        }
        break;
    case OPERATION_INDEX: {
        int index;
        hr = ValueToInteger(&index, rightValues, &expression->Token);
        if (FAILED(hr)) {
            goto done;
        }
        if (index * count >= leftCount) {
            ErrorAt(this, &expression->Token, 3030, "array index out of bounds");
            goto fail;
        }
        for (unsigned int i = 0; i < count; i++) {
            hr = ConvertValue(&values[i], &leftValues[index * count + i], &expression->Token);
            if (FAILED(hr)) {
                goto done;
            }
        }
        break;
    }
    case OPERATION_LIST:
    case OPERATION_KEEP_LEFT:
        if (left) {
            if (leftCount == 1) {
                for (unsigned int i = 0; i < count; i++) {
                    hr = ConvertValue(&values[i], leftValues, &expression->Token);
                    if (FAILED(hr)) {
                        goto done;
                    }
                }
            } else if (count != leftCount && expression->Rows <= left->Rows
                && expression->Columns <= left->Columns) {
                for (unsigned int row = 0; row < expression->Rows; row++) {
                    for (unsigned int column = 0; column < expression->Columns; column++) {
                        hr = ConvertValue(&values[expression->Columns * row + column],
                            &leftValues[left->Columns * row + column], &expression->Token);
                        if (FAILED(hr)) {
                            goto done;
                        }
                    }
                }
            } else {
                for (unsigned int i = 0; i < count; i++) {
                    hr = ConvertValue(&values[i], &leftValues[i], &expression->Token);
                    if (FAILED(hr)) {
                        goto done;
                    }
                }
            }
        } else if (expression->Left && expression->Left->Kind == NODE_VALUE) {
            ShaderValue *constant = &((CNodeValue *)expression->Left)->Constant;
            if (constant->Type == VALUE_VARIABLE) {
                goto fail;
            }
            hr = ConvertValue(values, constant, &expression->Token);
            if (FAILED(hr)) {
                goto done;
            }
        } else if (expression->Left && expression->Left->Kind == NODE_LIST) {
            for (CNode *list = expression->Left; list; list = list->Next) {
                if (list->Value && list->Value->Kind == NODE_VALUE) {
                    ShaderValue *constant = &((CNodeValue *)list->Value)->Constant;
                    if (constant->Type == VALUE_VARIABLE) {
                        goto fail;
                    }
                    hr = ConvertValue(values, constant, &expression->Token);
                    if (FAILED(hr)) {
                        goto done;
                    }
                    values++;
                } else if (list->Value && list->Value->Kind == NODE_EXPRESSION) {
                    CNodeExpression *item = (CNodeExpression *)list->Value;
                    hr = Evaluate(item, values);
                    if (FAILED(hr)) {
                        goto done;
                    }
                    item = (CNodeExpression *)list->Value;
                    values += item->Columns * item->Rows;
                }
            }
        } else {
            goto fail;
        }
        break;
    default: {
        for (unsigned int i = 0; i < leftCount; i++) {
            hr = ValueToDouble(&leftValues[i].Float, &leftValues[i], &expression->Token);
            if (FAILED(hr)) {
                goto done;
            }
            leftValues[i].Type = VALUE_FLOAT;
        }
        for (unsigned int j = 0; j < rightCount; j++) {
            hr = ValueToDouble(&rightValues[j].Float, &rightValues[j], &expression->Token);
            if (FAILED(hr)) {
                goto done;
            }
            rightValues[j].Type = VALUE_FLOAT;
        }
        if ((left && leftCount != count) || (right && rightCount != count)) {
            goto fail;
        }
        for (unsigned int k = 0; k < count; k++) {
            double x = leftValues ? leftValues[k].Float : 0.0;
            double y = rightValues ? rightValues[k].Float : 0.0;
            double number;
            switch (expression->Operation) {
            case OPERATION_NOT:
                number = x == 0.0 ? 1.0 : 0.0;
                break;
            case OPERATION_NEGATE:
                number = -x;
                break;
            case OPERATION_PLUS:
                number = x;
                break;
            case OPERATION_MULTIPLY:
                number = x * y;
                break;
            case OPERATION_DIVIDE:
                if (0.0 == y) {
                    ErrorAt(this, &expression->Token, 3033, "division by zero");
                }
                number = x / y;
                break;
            case OPERATION_MODULO:
                if (0.0 == y) {
                    ErrorAt(this, &expression->Token, 3033, "division by zero");
                }
                number = fmod(x, y);
                break;
            case OPERATION_ADD:
                number = x + y;
                break;
            case OPERATION_SUBTRACT:
                number = x - y;
                break;
            case OPERATION_LESS:
                number = x < y ? 1.0 : 0.0;
                break;
            case OPERATION_GREATER:
                number = x > y ? 1.0 : 0.0;
                break;
            case OPERATION_LESS_EQUAL:
                number = x <= y ? 1.0 : 0.0;
                break;
            case OPERATION_GREATER_EQUAL:
                number = x >= y ? 1.0 : 0.0;
                break;
            case OPERATION_EQUAL:
                number = x == y ? 1.0 : 0.0;
                break;
            case OPERATION_NOT_EQUAL:
                number = x != y ? 1.0 : 0.0;
                break;
            case OPERATION_AND:
                number = x != 0.0 && y != 0.0 ? 1.0 : 0.0;
                break;
            case OPERATION_OR:
                number = x != 0.0 || y != 0.0 ? 1.0 : 0.0;
                break;
            default:
                goto fail;
            }
            values[k].Float = number;
        }
        for (unsigned int l = 0; l < count; l++) {
            hr = SetValue(&values[l], values[l].Float, &expression->Token);
            if (FAILED(hr)) {
                goto done;
            }
        }
        break;
    }
    }
    hr = S_OK;
done:
    delete rightValues;
    delete leftValues;
    return hr;
fail:
    hr = E_FAIL;
    goto done;
memory:
    hr = E_OUTOFMEMORY;
    goto done;
}

// Tests a condition; what both answers are tried against and when.
CNode *CShaderParser::MakeTest(CNodeExpression *condition, CNode *positive, CNode *negative)
{
    if (!condition) {
        return NULL;
    }
    if (condition->Columns * condition->Rows != 1 || !IsNumeric(condition->Type)) {
        ErrorAt(this, &condition->Token, 3019, "float expected");
        return NULL;
    }
    if (IsConstantExpression(condition)) {
        ShaderValue value;
        double number;
        if (SUCCEEDED(Evaluate(condition, &value))
            && SUCCEEDED(ValueToDouble(&number, &value, &condition->Token))) {
            return CopyNode(0.0 != number ? positive : negative);
        }
    }
    CNodeStatement *statement = new CNodeStatement;
    if (!statement) {
        return NULL;
    }
    statement->Statement = STATEMENT_IF;
    CNodeList *list;
    if (!(statement->Condition = condition->Copy())
        || (positive && !(statement->Body = positive->Copy()))
        || (negative && !(statement->Otherwise = negative->Copy()))
        || !(list = new CNodeList(statement, NULL, "Stmts"))) {
        delete statement;
        return NULL;
    }
    return list;
}

// Reads the next symbol for the grammar. The words of C++ that shaders do not know are reserved.
// The name is invented.
int CShaderParser::NextSymbol()
{
    while (SUCCEEDED(Tokenizer->NextToken(&Token))) {
        switch (Token.Type) {
        case TOKEN_VERSION:
            return SYMBOL_UNKNOWN;
        case TOKEN_CHARACTER:
            if (Token.Character[1] == 0) {
                return Token.Character[0];
            }
            if (Token.Character[2] != 0) {
                return SYMBOL_UNKNOWN;
            }
            if (Token.Character[1] == '=') {
                switch (Token.Character[0]) {
                case '+':
                    return SYMBOL_ADD_ASSIGN;
                case '*':
                    return SYMBOL_MULTIPLY_ASSIGN;
                case '%':
                    return SYMBOL_MODULO_ASSIGN;
                case '!':
                    return SYMBOL_NOT_EQUAL;
                case '-':
                    return SYMBOL_SUBTRACT_ASSIGN;
                case '>':
                    return SYMBOL_GREATER_EQUAL;
                case '=':
                    return SYMBOL_EQUAL;
                case '<':
                    return SYMBOL_LESS_EQUAL;
                case '/':
                    return SYMBOL_DIVIDE_ASSIGN;
                }
            } else if (Token.Character[0] == Token.Character[1]) {
                switch (Token.Character[0]) {
                case '|':
                    return SYMBOL_OR;
                case '-':
                    return SYMBOL_DECREMENT;
                case '+':
                    return SYMBOL_INCREMENT;
                case '&':
                    return SYMBOL_AND;
                }
            }
            return SYMBOL_UNKNOWN;
        case TOKEN_INTEGER:
            return SYMBOL_INTEGER;
        case TOKEN_UNSIGNED:
            return SYMBOL_UNSIGNED;
        case TOKEN_BOOLEAN:
            return SYMBOL_BOOLEAN;
        case TOKEN_HALF:
            return SYMBOL_HALF_NUMBER;
        case TOKEN_FLOAT:
            return SYMBOL_FLOAT_NUMBER;
        case TOKEN_DOUBLE:
            return SYMBOL_DOUBLE_NUMBER;
        case TOKEN_FLOAT_LITERAL:
            return SYMBOL_NUMBER;
        case TOKEN_IDENTIFIER: {
            int first = Token.Name[0];
            switch (first) {
            case 'a':
                if (strcmp(Token.Name, "auto") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "asm_fragment") == 0) {
                    return SYMBOL_ASM_FRAGMENT;
                }
                break;
            case 'b':
                if (strcmp(Token.Name, "bool") == 0) {
                    return SYMBOL_BOOL;
                }
                if (strcmp(Token.Name, "break") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                break;
            case 'c':
                if (strcmp(Token.Name, "case") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "catch") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "char") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "class") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "column_major") == 0) {
                    return SYMBOL_COLUMN_MAJOR;
                }
                if (strcmp(Token.Name, "compile") == 0) {
                    return SYMBOL_COMPILE;
                }
                if (strcmp(Token.Name, "compile_fragment") == 0) {
                    return SYMBOL_COMPILE_FRAGMENT;
                }
                if (strcmp(Token.Name, "const") == 0) {
                    return SYMBOL_CONST;
                }
                if (strcmp(Token.Name, "const_cast") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "continue") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                break;
            case 'd':
                if (strcmp(Token.Name, "default") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "delete") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "do") == 0) {
                    return SYMBOL_DO;
                }
                if (strcmp(Token.Name, "double") == 0) {
                    return SYMBOL_DOUBLE;
                }
                if (strcmp(Token.Name, "dynamic_cast") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                break;
            case 'e':
                if (strcmp(Token.Name, "else") == 0) {
                    return SYMBOL_ELSE;
                }
                if (strcmp(Token.Name, "enum") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "explicit") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "extern") == 0) {
                    return SYMBOL_EXTERN;
                }
                break;
            case 'f':
                if (strcmp(Token.Name, "false") == 0) {
                    return SYMBOL_FALSE;
                }
                if (strcmp(Token.Name, "float") == 0) {
                    return SYMBOL_FLOAT;
                }
                if (strcmp(Token.Name, "for") == 0) {
                    return SYMBOL_FOR;
                }
                if (strcmp(Token.Name, "friend") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                break;
            case 'g':
                if (strcmp(Token.Name, "goto") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                break;
            case 'h':
                if (strcmp(Token.Name, "half") == 0) {
                    return SYMBOL_HALF;
                }
                break;
            case 'i':
                if (strcmp(Token.Name, "if") == 0) {
                    return SYMBOL_IF;
                }
                if (strcmp(Token.Name, "in") == 0) {
                    return SYMBOL_IN;
                }
                if (strcmp(Token.Name, "inline") == 0) {
                    return SYMBOL_INLINE;
                }
                if (strcmp(Token.Name, "inout") == 0) {
                    return SYMBOL_INOUT;
                }
                if (strcmp(Token.Name, "int") == 0) {
                    return SYMBOL_INT;
                }
                break;
            case 'l':
                if (strcmp(Token.Name, "long") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                break;
            case 'm':
                if (strcmp(Token.Name, "matrix") == 0) {
                    return SYMBOL_MATRIX;
                }
                if (strcmp(Token.Name, "mutable") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                break;
            case 'n':
                if (strcmp(Token.Name, "namespace") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "new") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                break;
            case 'o':
                if (strcmp(Token.Name, "out") == 0) {
                    return SYMBOL_OUT;
                }
                if (strcmp(Token.Name, "operator") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                break;
            case 'p':
                if (strcmp(Token.Name, "pixelfragment") == 0) {
                    return SYMBOL_PIXELFRAGMENT;
                }
                if (strcmp(Token.Name, "private") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "protected") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "public") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (bStates && strcmp(Token.Name, "pixelshader") == 0) {
                    return SYMBOL_PIXELSHADER;
                }
                break;
            case 'r':
                if (strcmp(Token.Name, "register") == 0) {
                    return SYMBOL_REGISTER;
                }
                if (strcmp(Token.Name, "reinterpret_cast") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "row_major") == 0) {
                    return SYMBOL_ROW_MAJOR;
                }
                if (strcmp(Token.Name, "return") == 0) {
                    return SYMBOL_RETURN;
                }
                break;
            case 's':
                if (strcmp(Token.Name, "sampler1D") == 0) {
                    return SYMBOL_SAMPLER_1D;
                }
                if (strcmp(Token.Name, "sampler2D") == 0) {
                    return SYMBOL_SAMPLER_2D;
                }
                if (strcmp(Token.Name, "sampler3D") == 0) {
                    return SYMBOL_SAMPLER_3D;
                }
                if (strcmp(Token.Name, "samplerCUBE") == 0) {
                    return SYMBOL_SAMPLER_CUBE;
                }
                if (strcmp(Token.Name, "sampler_state") == 0) {
                    return SYMBOL_SAMPLER_STATE;
                }
                if (strcmp(Token.Name, "shared") == 0) {
                    return SYMBOL_SHARED;
                }
                if (strcmp(Token.Name, "short") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "signed") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "sizeof") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "static") == 0) {
                    return SYMBOL_STATIC;
                }
                if (strcmp(Token.Name, "static_cast") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "string") == 0) {
                    return SYMBOL_STRING;
                }
                if (strcmp(Token.Name, "struct") == 0) {
                    return SYMBOL_STRUCT;
                }
                if (strcmp(Token.Name, "switch") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (bStates && strcmp(Token.Name, "sampler") == 0) {
                    return SYMBOL_SAMPLER;
                }
                break;
            case 't':
                if (strcmp(Token.Name, "template") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "texture1D") == 0) {
                    return SYMBOL_TEXTURE_1D;
                }
                if (strcmp(Token.Name, "texture2D") == 0) {
                    return SYMBOL_TEXTURE_2D;
                }
                if (strcmp(Token.Name, "texture3D") == 0) {
                    return SYMBOL_TEXTURE_3D;
                }
                if (strcmp(Token.Name, "textureCUBE") == 0) {
                    return SYMBOL_TEXTURE_CUBE;
                }
                if (strcmp(Token.Name, "this") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "throw") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "true") == 0) {
                    return SYMBOL_TRUE;
                }
                if (strcmp(Token.Name, "try") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "typedef") == 0) {
                    return SYMBOL_TYPEDEF;
                }
                if (strcmp(Token.Name, "typename") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (bStates && strcmp(Token.Name, "texture") == 0) {
                    return SYMBOL_TEXTURE;
                }
                break;
            case 'u':
                if (strcmp(Token.Name, "uniform") == 0) {
                    return SYMBOL_UNIFORM;
                }
                if (strcmp(Token.Name, "union") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "unsigned") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "using") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                break;
            case 'v':
                if (strcmp(Token.Name, "vector") == 0) {
                    return SYMBOL_VECTOR;
                }
                if (strcmp(Token.Name, "vertexfragment") == 0) {
                    return SYMBOL_VERTEXFRAGMENT;
                }
                if (strcmp(Token.Name, "virtual") == 0) {
                    return SYMBOL_UNKNOWN;
                }
                if (strcmp(Token.Name, "void") == 0) {
                    return SYMBOL_VOID;
                }
                if (strcmp(Token.Name, "volatile") == 0) {
                    return SYMBOL_VOLATILE;
                }
                if (bStates && strcmp(Token.Name, "vertexshader") == 0) {
                    return SYMBOL_VERTEXSHADER;
                }
                break;
            case 'w':
                if (strcmp(Token.Name, "while") == 0) {
                    return SYMBOL_WHILE;
                }
                break;
            }
            switch (tolower(first)) {
            case 'a':
                if (_stricmp(Token.Name, "asm") == 0) {
                    return SYMBOL_ASM;
                }
                break;
            case 'd':
                if (_stricmp(Token.Name, "decl") == 0) {
                    return SYMBOL_DECL;
                }
                break;
            case 'p':
                if (_stricmp(Token.Name, "pass") == 0) {
                    return SYMBOL_PASS;
                }
                break;
            case 't':
                if (_stricmp(Token.Name, "technique") == 0) {
                    return SYMBOL_TECHNIQUE;
                }
                break;
            }
            return LookUp(DECLARATION_TYPE, &Token, NULL, NULL, Scope, 0, NULL, NULL) == S_OK
                ? SYMBOL_TYPE_NAME : SYMBOL_NAME;
        }
        case TOKEN_STRING:
            return SYMBOL_STRING_LITERAL;
        case TOKEN_END_OF_FILE:
            return SYMBOL_END;
        }
    }
    bError = 1;
    return SYMBOL_END;
}

// Declares a function and makes it the one whose statements follow.
CNode *CShaderParser::DeclareFunction(CNode *name, CNode *parameters, CNode *semantic)
{
    CNode *values = NULL;
    CNodeUsage *usage = TopUsage();
    CNodeVariable result;
    CNodeList *statements;
    CNodeFunction *function;
    CNodeFunction *previous;
    CNodeScope *scope;
    int hr;
    const ShaderToken *token;
    CNode *returnType;
    int bDefault;
    CNode *list;
    CNodeDeclaration *declaration;
    if (!usage || !name) {
        goto fail2;
    }
    returnType = usage->Type;
    token = &((CNodeToken *)name)->Token;
    if (usage->Flags & 0x40) {
        ErrorAt(this, token, 3047, "'%s': functions cannot be declared 'uniform'", token->Name);
    }
    if (usage->Flags & 1) {
        ErrorAt(this, token, 3006, "'%s': functions cannot be declared 'extern'", token->Name);
    }
    if (!IsNumeric(returnType)) {
        ErrorAt(this, token, 3038, "'%s': function return value must be numeric", token->Name);
    }
    bDefault = 0;
    for (list = parameters; list; list = list->Next) {
        CNodeDeclaration *parameter = (CNodeDeclaration *)list->Value;
        if (parameter && parameter->Kind == NODE_DECLARATION) {
            if (list->Next && list->Next->Value->Kind == NODE_STATEMENT) {
                bDefault = 1;
                list = list->Next;
            } else if (bDefault) {
                ErrorAt(this, token, 3044, "'%s': missing default value for parameter '%s'",
                    token->Name,
                    ((CNodeToken *)parameter->Name)->Token.Name);
            }
        }
    }
    statements = new CNodeList(NULL, NULL, "Stmts");
    if (!statements) {
        goto fail2;
    }
    declaration = new CNodeDeclaration(DECLARATION_FUNCTION, NULL, NULL, NULL);
    if (!declaration) {
        goto fail;
    }
    statements->Value = declaration;
    declaration->Name = CopyNode(name);
    if (!declaration->Name) {
        goto fail;
    }
    function = new CNodeFunction;
    if (!function) {
        goto fail;
    }
    declaration->Type = function;
    function->Usage = usage->Flags;
    if (usage->Token) {
        function->Profile = CopyNode(usage->Token);
        if (!function->Profile) {
            goto fail;
        }
    }
    if (returnType) {
        function->Type = CopyNode(returnType);
        if (!function->Type) {
            goto fail;
        }
    }
    SetConst(function->Type, 1);
    if (semantic && !function->Type) {
        ErrorAt(this, token, 3076, "'%s': void function cannot have a semantic", token->Name);
        semantic = NULL;
    }
    if (semantic) {
        function->Semantic = CopyNode(semantic);
        if (!function->Semantic) {
            goto fail;
        }
        do {
            if (semantic->Value && semantic->Value->Kind == NODE_TOKEN) {
                function->SemanticName = CopyNode(semantic->Value);
                if (!function->SemanticName) {
                    goto fail;
                }
            }
            semantic = semantic->Next;
        } while (semantic);
    }
    if (parameters && parameters->Value) {
        function->Parameters = CopyNode(parameters);
        if (!function->Parameters) {
            goto fail;
        }
    }
    hr = LookUp(DECLARATION_FUNCTION, token, function->Profile, function->Parameters,
        (CNodeScope *)Scope->Parent,
        10, (CNode **)&previous, &values);
    if (FAILED(hr)) {
        ErrorAt(this, token, 3003, "redefinition of '%s'", token->Name);
        goto fail;
    }
    if (hr == S_OK) {
        if (!TypesEqual(function->Type, previous->Type)) {
            ErrorAt(this, token, 3068, "'%s': function return value differs from prototype",
                token->Name);
            goto fail;
        }
        function->Id = previous->Id;
        function->Size = previous->Size;
        declaration->Id = ((CNodeValue *)values->Value)->Constant.Integer;
    } else {
        function->Id = NextComponent;
        function->Size = CountComponents(function->Type);
        NextComponent += function->Size;
    }
    result.Id = function->Id;
    result.Size = function->Size;
    result.Usage = 0;
    result.ScopeKind = SCOPE_BLOCK;
    result.Type = CopyNode(function->Type);
    result.Semantic = CopyNode(semantic);
    SetConst(result.Type, 0);
    function->Result = MakeVariable(name, &result);
    if (!previous) {
        scope = Scope;
        Scope = (CNodeScope *)scope->Parent;
        hr = Declare(declaration, 0);
        Scope = scope;
        if (SUCCEEDED(hr)) {
            FunctionCount++;
        } else {
            goto fail;
        }
    }
    Scope->Context = (int)token->Name;
    Function = function;
    delete values;
    return statements;
fail:
    delete statements;
    delete values;
fail2:
    return NULL;
}

// Works a dimension out.
int CShaderParser::EvaluateDimension(CNode *node, unsigned int *dimension)
{
    int hr;
    CNodeExpression *value = (CNodeExpression *)Fold(node);
    if (!value || !value->Type || value->Type->Kind != NODE_TYPE || !IsScalar(value->Type)) {
        hr = E_FAIL;
        goto done;
    }
    hr = ValueToInteger((int *)dimension, &((CNodeValue *)value->Left->Value)->Constant,
        &value->Token);
    if (FAILED(hr)) {
        goto done;
    }
    hr = S_OK;
done:
    delete value;
    return hr;
}

// Declares one name of a type definition.
CNode *CShaderParser::DeclareType(CNode *type, CNode *name)
{
    CNodeList *names = new CNodeList(name, NULL, "Ids");
    if (!names) {
        return NULL;
    }
    CNode *result = DeclareTypes(type, names);
    names->Value = NULL;
    delete names;
    return result;
}

// Makes the type "vector<base, columns>".
CNode *CShaderParser::MakeVectorType(CNodeType *base, CNode *columns)
{
    unsigned int count;
    if (!base) {
        return NULL;
    }
    if (FAILED(EvaluateDimension(columns, &count))) {
        ErrorAt(this, &Token, 3060, "vector dimension must be a literal scalar expression");
        return NULL;
    }
    if (count < 1 || count > 4) {
        ErrorAt(this, &Token, 3052, "vector dimension must be between 1 and %u", 4);
        return NULL;
    }
    return new CNodeType(CLASS_VECTOR, base->Base, 1, count, 0);
}

// Makes the type "matrix<base, rows, columns>".
CNode *CShaderParser::MakeMatrixType(CNodeType *base, CNode *rows, CNode *columns)
{
    unsigned int rowCount;
    unsigned int columnCount;
    if (!base) {
        return NULL;
    }
    if (FAILED(EvaluateDimension(rows, &rowCount)) || FAILED(EvaluateDimension(columns,
        &columnCount))) {
        ErrorAt(this, &Token, 3061, "matrix dimensions must be literal scalar expressions");
        return NULL;
    }
    if (rowCount < 1 || rowCount > 4 || columnCount < 1 || columnCount > 4) {
        ErrorAt(this, &Token, 3053, "matrix dimensions must be between 1 and %u", 4);
        return NULL;
    }
    return new CNodeType(CLASS_MATRIX, base->Base, rowCount, columnCount, 0);
}

// Puts an array around the innermost element of a type.
CNode *CShaderParser::MakeArrayType(CNode *type, CNode *dimension)
{
    unsigned int count;
    if (FAILED(EvaluateDimension(dimension, &count))) {
        ErrorAt(this, NULL, 3058, "array dimensions must be literal scalar expressions");
        return NULL;
    }
    CNodeArray *array = new CNodeArray(NULL, count);
    if (!array) {
        return NULL;
    }
    CNode **link = &type;
    while (*link && (*link)->Kind == NODE_ARRAY) {
        link = &((CNodeArray *)*link)->Type;
    }
    array->Type = *link;
    *link = array;
    return type;
}

// Makes an expression for one element of an array, a row of a matrix or a component of a vector.
CNode *CShaderParser::MakeIndex(CNode *left, CNode *right)
{
    if (!left || left->Kind != NODE_EXPRESSION || !right || right->Kind != NODE_EXPRESSION) {
        return NULL;
    }
    CNodeExpression *array = (CNodeExpression *)left;
    CNodeExpression *index = (CNodeExpression *)right;
    const ShaderToken *token = &index->Token;
    CNodeExpression *expression = new CNodeExpression(NULL, OPERATION_INDEX, NULL, NULL, 1, token);
    if (!expression) {
        return NULL;
    }
    CNode *type = array->Type;
    CNode *indexType = index->Type;
    unsigned int count;
    if (type && type->Kind == NODE_ARRAY) {
        if (((CNodeArray *)type)->Type) {
            expression->Type = ((CNodeArray *)type)->Type->Copy();
            if (!expression->Type) {
                goto fail;
            }
        }
        count = ((CNodeArray *)type)->Count;
    } else if (type && type->Kind == NODE_TYPE && ((CNodeType *)type)->Class == CLASS_VECTOR) {
        expression->Type = new CNodeType(CLASS_SCALAR, ((CNodeType *)type)->Base, 1, 1,
            ((CNodeType *)type)->Flags & TYPE_CONST);
        if (!expression->Type) {
            goto fail;
        }
        count = ((CNodeType *)type)->Columns;
    } else if (type && type->Kind == NODE_TYPE && ((CNodeType *)type)->Class == CLASS_MATRIX) {
        expression->Type = new CNodeType(CLASS_VECTOR, ((CNodeType *)type)->Base, 1,
            ((CNodeType *)type)->Columns,
            ((CNodeType *)type)->Flags & TYPE_CONST);
        if (!expression->Type) {
            goto fail;
        }
        count = ((CNodeType *)type)->Rows;
    } else {
        ErrorAt(this, token, 3021, "array expected");
        goto fail;
    }
    if (!IsScalar(indexType)) {
        ErrorAt(this, token, 3051, "scalar expected");
        goto fail;
    }
    expression->Left = array->Copy();
    if (!expression->Left) {
        goto fail;
    }
    if (IsConstantExpression(index)) {
        unsigned int element;
        if (FAILED(EvaluateDimension(index, &element))) {
            goto fail;
        }
        if (element >= count) {
            ErrorAt(this, token, 3030, "array index out of bounds");
            element = 0;
        }
        unsigned int size = CountComponents(expression->Type);
        expression->Right = new CNodeValue(VALUE_UNSIGNED, (int)(size * element), token);
        if (!expression->Right) {
            goto fail;
        }
        expression->Operation = OPERATION_SWIZZLE;
    } else {
        expression->Right = CopyNode(index);
        if (!expression->Right) {
            goto fail;
        }
    }
    SetDimensions(expression);
    return expression;
fail:
    delete expression;
    return NULL;
}

// Makes an expression that joins one or two others.
CNode *CShaderParser::MakeOperator(int operation, CNode *left, CNode *right, int bLeftFirst)
{
    CNode *leftType = NULL;
    CNode *leftCast = NULL;
    CNode *rightType = NULL;
    CNode *rightCast = NULL;
    if ((left && left->Kind != NODE_EXPRESSION) || (right && right->Kind != NODE_EXPRESSION)) {
        return NULL;
    }
    const ShaderToken *token = right ? &((CNodeExpression *)right)->Token
        : left ? &((CNodeExpression *)left)->Token : &Token;
    CNode *cast;
    CNodeExpression *expression = new CNodeExpression(NULL, operation, NULL, NULL, bLeftFirst,
        token);
    if (!expression) {
        return NULL;
    }
    if (left) {
        expression->Left = left->Copy();
        if (!expression->Left) {
            goto fail;
        }
    }
    if (operation == OPERATION_MULTIPLY_ASSIGN || operation == OPERATION_DIVIDE_ASSIGN
        || operation == OPERATION_MODULO_ASSIGN || operation == OPERATION_ADD_ASSIGN
        || operation == OPERATION_SUBTRACT_ASSIGN || operation == OPERATION_INCREMENT_AFTER
            || operation == OPERATION_DECREMENT_AFTER) {
        int inner;
        switch (operation) {
        case OPERATION_MULTIPLY_ASSIGN:
            operation = OPERATION_ASSIGN;
            inner = OPERATION_MULTIPLY;
            break;
        case OPERATION_DIVIDE_ASSIGN:
            operation = OPERATION_ASSIGN;
            inner = OPERATION_DIVIDE;
            break;
        case OPERATION_MODULO_ASSIGN:
            operation = OPERATION_ASSIGN;
            inner = OPERATION_MODULO;
            break;
        case OPERATION_ADD_ASSIGN:
            operation = OPERATION_ASSIGN;
            inner = OPERATION_ADD;
            break;
        case OPERATION_SUBTRACT_ASSIGN:
            operation = OPERATION_ASSIGN;
            inner = OPERATION_SUBTRACT;
            break;
        case OPERATION_INCREMENT_AFTER:
            operation = OPERATION_KEEP_LEFT;
            inner = OPERATION_INCREMENT;
            break;
        case OPERATION_DECREMENT_AFTER:
            operation = OPERATION_KEEP_LEFT;
            inner = OPERATION_DECREMENT;
            break;
        }
        expression->Right = MakeOperator(inner, left, right, 0);
        if (!expression->Right) {
            goto fail;
        }
        expression->Operation = operation;
    } else if (right && !(expression->Right = right->Copy())) {
        goto fail;
    }
    if (expression->Left) {
        leftType = ((CNodeExpression *)expression->Left)->Type;
        leftCast = leftType;
    }
    if (operation != OPERATION_LIST && operation != OPERATION_KEEP_LEFT
        && operation != OPERATION_INITIALIZE && operation != OPERATION_ASSIGN
        && operation != OPERATION_EQUAL && operation != OPERATION_NOT_EQUAL
        && (!leftType || leftType->Kind != NODE_TYPE || !IsNumeric(leftType))) {
        ErrorAt(this, token, 3022, "scalar, vector, or matrix expected");
        goto fail;
    }
    if (operation == OPERATION_INCREMENT || operation == OPERATION_DECREMENT
        || operation == OPERATION_INITIALIZE || operation == OPERATION_ASSIGN) {
        if (IsConst(leftType) || IsReadOnly(expression->Left)) {
            ErrorAt(this, token, 3025, "l-value specifies const object");
            goto fail;
        }
        if ((Scope->Scope == 3 || Scope->Scope == 4) && !IsNumeric(leftType)) {
            ErrorAt(this, token, 3065, "object assignments are not allowed inside functions");
            goto fail;
        }
    }
    if (expression->Right) {
        rightType = ((CNodeExpression *)expression->Right)->Type;
        rightCast = rightType;
    }
    if (operation == OPERATION_INITIALIZE || operation == OPERATION_ASSIGN) {
        if (!IsConvertible(leftType, rightType, 0)) {
            ConversionError(token, NULL, leftType, rightType, 0);
            goto fail;
        }
        if (leftType) {
            expression->Type = leftType->Copy();
            if (!expression->Type) {
                goto fail;
            }
        }
        rightCast = leftType;
    } else if (operation == OPERATION_LIST || operation == OPERATION_KEEP_LEFT
        || operation == OPERATION_INCREMENT || operation == OPERATION_DECREMENT) {
        if (leftType) {
            expression->Type = leftType->Copy();
            if (!expression->Type) {
                goto fail;
            }
        }
    } else if (operation == OPERATION_NOT || operation == OPERATION_NEGATE
        || operation == OPERATION_PLUS) {
        if (leftType) {
            expression->Type = leftType->Copy();
            if (!expression->Type) {
                goto fail;
            }
        }
        SetConst(expression->Type, 1);
    } else if (operation == OPERATION_LESS || operation == OPERATION_GREATER
        || operation == OPERATION_LESS_EQUAL || operation == OPERATION_GREATER_EQUAL
        || operation == OPERATION_EQUAL || operation == OPERATION_NOT_EQUAL
        || operation == OPERATION_AND || operation == OPERATION_OR) {
        if (FAILED(CommonType(leftType, rightType, &leftCast, &rightCast, &expression->Type))) {
            ErrorAt(this, token, 3020, "type mismatch");
            goto fail;
        }
        ((CNodeType *)expression->Type)->Base = BASE_BOOL;
    } else {
        if (FAILED(CommonType(leftType, rightType, &leftCast, &rightCast, &expression->Type))) {
            ErrorAt(this, token, 3020, "type mismatch");
            goto fail;
        }
    }
    if (expression->Left && leftType != leftCast && !TypesEqual(leftType, leftCast)) {
        cast = MakeCast(leftCast, expression->Left, 0, 0);
        if (!cast) {
            goto fail;
        }
        delete expression->Left;
        expression->Left = cast;
    }
    if (expression->Right && rightType != rightCast && !TypesEqual(rightType, rightCast)) {
        cast = MakeCast(rightCast, expression->Right, 0, 0);
        if (!cast) {
            goto fail;
        }
        delete expression->Right;
        expression->Right = cast;
    }
    if (!expression->Type) {
        expression->Type = NULL;
    }
    SetDimensions(expression);
    if (IsConstantExpression(expression)) {
        CNode *folded = Fold(expression);
        if (folded) {
            delete expression;
            expression = (CNodeExpression *)folded;
        }
    }
    goto done;
fail:
    delete expression;
    expression = NULL;
done:
    if (leftCast != leftType && leftCast != rightType) {
        delete leftCast;
    }
    if (rightCast != leftType && rightCast != rightType && rightCast != leftCast) {
        delete rightCast;
    }
    return expression;
}

// Makes a list with one return statement.
CNode *CShaderParser::MakeReturn(CNode *value)
{
    if (!Function) {
        return NULL;
    }
    CNodeStatement *statement = new CNodeStatement;
    if (!statement) {
        return NULL;
    }
    statement->Statement = STATEMENT_RETURN;
    if (value && !Function->Type) {
        ErrorAt(this, &Token, 3079, "'%s': void functions cannot return a value",
            (const char *)Scope->Context);
    } else if (!value && Function->Type) {
        ErrorAt(this, &Token, 3080, "'%s': function must return a value",
            (const char *)Scope->Context);
    } else if (value) {
        statement->First = MakeOperator(OPERATION_ASSIGN, Function->Result, value, 1);
    }
    CNodeList *list = new CNodeList(statement, NULL, "Stmts");
    if (!list) {
        delete statement;
        return NULL;
    }
    return list;
}

// Declares a variable of the current scope with the type of the innermost usage and returns the
// statements that this takes. The name is invented.
CNode *CShaderParser::DeclareVariable(CNode *name, CNode *semantics, CNode *annotations,
    CNode *value)
{
    const char *scopeNames[] = { "global variables", "structure members", "function parameters",
        "local variables", "loop control variables", "annotation members" };
    const char *valueNames[] = { "initial value", "initializer", "default value", "initial value",
        "initial value", "value" };
    CNodeUsage *usage = TopUsage();
    if (!usage || !Scope || !name) {
        return NULL;
    }
    CNode *type = usage->Type;
    CNodeList *statements = new CNodeList(NULL, NULL, "Stmts");
    if (!statements) {
        return NULL;
    }
    CNodeVariable *variable;
    CNodeExpression *assignment;
    const ShaderToken *token;
    unsigned int *implicit;
    unsigned int count;
    unsigned int total;
    int problem;
    int scope;
    int flags;
    CNodeDeclaration *declaration = new CNodeDeclaration(DECLARATION_VARIABLE, NULL, NULL, NULL);
    if (!declaration) {
        goto fail;
    }
    statements->Value = declaration;
    variable = new CNodeVariable;
    if (!variable) {
        goto fail;
    }
    declaration->Type = variable;
    if (annotations && !(declaration->Annotations = CopyNode(annotations))) {
        goto fail;
    }
    if (semantics) {
        if (!(variable->Semantics = CopyNode(semantics))) {
            goto fail;
        }
        for (CNode *list = semantics; list; list = list->Next) {
            if (list->Value && list->Value->Kind == NODE_TOKEN
                && !(variable->Semantic = CopyNode(list->Value))) {
                goto fail;
            }
        }
    }
    if (value && value->Kind != NODE_EXPRESSION) {
        variable->Value = MakeValueList(name, value);
    }
    count = 1;
    implicit = NULL;
    problem = 0;
    if (type && !(variable->Type = CopyNode(type))) {
        goto fail;
    }
    while (name->Kind != NODE_TOKEN) {
        CNodeArray *array = new CNodeArray;
        if (!array) {
            goto fail;
        }
        if (implicit) {
            problem = 3073;
        }
        array->Type = variable->Type;
        if (name->Next) {
            if (FAILED(EvaluateDimension(name->Next, &array->Count))) {
                problem = 3058;
                array->Count = 1;
            }
        } else {
            implicit = &array->Count;
            array->Count = 1;
        }
        count *= array->Count;
        variable->Type = array;
        name = name->Value;
    }
    if (!(declaration->Name = CopyNode(name))) {
        goto fail;
    }
    scope = Scope->Scope;
    token = &((CNodeToken *)name)->Token;
    switch (problem) {
    case 3058:
        ErrorAt(this, token, 3058, "'%s': array dimensions must be literal scalar expressions",
            token->Name);
        goto fail;
    case 3073:
        ErrorAt(this, token, 3073, "'%s': secondary array dimensions must be explicit",
            token->Name);
        goto fail;
    }
    if (implicit) {
        if (scope != SCOPE_GLOBAL && scope != SCOPE_BLOCK && scope != SCOPE_LOOP
            && scope != SCOPE_ANNOTATION) {
            ErrorAt(this, token, 3072, "'%s': array dimensions of %s must be explicit",
                token->Name, scopeNames[scope]);
            goto fail;
        }
        unsigned int size = CountComponents(type) * count;
        if (size) {
            if (variable->Value && variable->Value->Kind == NODE_EXPRESSION) {
                unsigned int components = CountComponents(
                    ((CNodeExpression *)variable->Value)->Type);
                if (components % size) {
                    ErrorAt(this, token, 3075, "'%s': implicit array type does not match %s",
                        token->Name, valueNames[scope]);
                    goto fail;
                }
                *implicit = components / size;
                total = *implicit * count;
            } else {
                ErrorAt(this, token, 3074, "'%s': implicit array missing %s", token->Name,
                    valueNames[scope]);
                goto fail;
            }
        } else {
            total = *implicit = 0;
        }
    } else {
        total = count;
    }
    if (total < 1 || total > 65536) {
        ErrorAt(this, token, 3059, "'%s': array dimension must be between 1 and 65536",
            token->Name);
        goto fail;
    }
    variable->Size = CountComponents(variable->Type);
    variable->ScopeKind = Scope->Scope;
    if (Scope->Scope != SCOPE_STRUCTURE) {
        variable->Id = NextComponent;
        NextComponent += variable->Size;
    } else {
        variable->Id = -1;
    }
    flags = usage->Flags;
    if (usage->Token) {
        ErrorAt(this, token, 3039, "'%s': %s cannot be target specific", token->Name,
            scopeNames[scope]);
    }
    if (flags & USAGE_INLINE) {
        ErrorAt(this, token, 3055, "'%s': %s cannot be declared 'inline'", token->Name,
            scopeNames[scope]);
    }
    if (scope == SCOPE_STRUCTURE && IsConst(variable->Type)) {
        ErrorAt(this, token, 3035, "'%s': %s cannot be declared 'const'", token->Name,
            "structure members");
    }
    if (scope == SCOPE_FUNCTION && !(flags & USAGE_IN) && IsConst(variable->Type)) {
        ErrorAt(this, token, 3046, "'%s': output paramaters cannot be declared 'const'",
            token->Name);
    }
    if ((scope == SCOPE_BLOCK || scope == SCOPE_LOOP) && !IsNumeric(variable->Type)) {
        ErrorAt(this, token, 3038, "'%s': %s must be numeric", token->Name, scopeNames[scope]);
    }
    if (scope == SCOPE_GLOBAL) {
        if ((flags & USAGE_STATIC) && (flags & USAGE_EXTERN)) {
            ErrorAt(this, token, 3007, "'%s': extern %s cannot be declared 'static'",
                token->Name, "global variables");
            flags &= ~USAGE_STATIC;
        }
        if ((flags & USAGE_STATIC) && (flags & USAGE_UNIFORM)) {
            ErrorAt(this, token, 3007, "'%s': uniform %s cannot be declared 'static'",
                token->Name, "global variables");
            flags &= ~USAGE_STATIC;
        }
        if (!(flags & USAGE_STATIC)) {
            flags |= USAGE_EXTERN | USAGE_UNIFORM;
        }
    } else {
        if ((flags & USAGE_STATIC) && scope != SCOPE_BLOCK && scope != SCOPE_LOOP) {
            ErrorAt(this, token, 3007, "'%s': %s cannot be declared 'static'", token->Name,
                scopeNames[scope]);
            flags &= ~USAGE_STATIC;
        }
        if ((flags & USAGE_UNIFORM) && scope != SCOPE_FUNCTION) {
            ErrorAt(this, token, 3047, "'%s': %s cannot be declared 'uniform'", token->Name,
                scopeNames[scope]);
            flags &= ~USAGE_UNIFORM;
        }
        if ((flags & USAGE_UNIFORM) && (flags & USAGE_OUT)) {
            ErrorAt(this, token, 3062, "'%s': %s cannot be declared 'uniform out'", token->Name,
                scopeNames[scope]);
            flags &= ~USAGE_UNIFORM;
        }
        if (flags & USAGE_EXTERN) {
            ErrorAt(this, token, 3006, "'%s': %s cannot be declared 'extern'", token->Name,
                scopeNames[scope]);
            flags &= ~USAGE_EXTERN;
        }
        if ((flags & USAGE_VOLATILE) && scope != SCOPE_BLOCK && scope != SCOPE_LOOP
            && scope != SCOPE_FUNCTION) {
            ErrorAt(this, token, 3008, "'%s': %s cannot be declared 'volatile'", token->Name,
                scopeNames[scope]);
            flags &= ~USAGE_VOLATILE;
        }
        if (flags & USAGE_SHARED) {
            ErrorAt(this, token, 3054, "'%s': %s cannot be declared 'shared'", token->Name,
                scopeNames[scope]);
            flags &= ~USAGE_SHARED;
        }
        if (scope == SCOPE_ANNOTATION) {
            SetConst(variable->Type, 1);
            flags |= USAGE_UNIFORM;
        }
    }
    variable->Usage = flags;
    assignment = NULL;
    if (value) {
        if (value->Kind == NODE_EXPRESSION) {
            variable->Value = MakeCast(variable->Type, value, 0, 0);
        } else {
            CNode *list = variable->Value;
            CNode *valueType = list ? ((CNodeExpression *)list)->Type : NULL;
            if (variable->Size == CountComponents(valueType)) {
                variable->Value = MakeCast(variable->Type, list, 0, 1);
            } else {
                ConversionError(token, token->Name, variable->Type, valueType, 1);
                variable->Value = NULL;
            }
            delete list;
        }
    } else if ((scope == SCOPE_BLOCK || scope == SCOPE_LOOP) && (flags & USAGE_STATIC)) {
        variable->Value = MakeConstant(BASE_UNSIGNED_LITERAL, 0, 0.0, token);
    }
    if (variable->Value) {
        if (scope == SCOPE_STRUCTURE) {
            ErrorAt(this, token, 3009, "'%s': %s cannot have %ss", token->Name,
                "structure members", "initializer");
            delete variable->Value;
            variable->Value = NULL;
        } else if (scope == SCOPE_FUNCTION && !IsNumeric(variable->Type)) {
            ErrorAt(this, token, 3009, "'%s': non-numeric uniform %s cannot have %ss",
                token->Name, "function parameters", "default value");
            delete variable->Value;
            variable->Value = NULL;
        } else if (!(flags & USAGE_IN) && (flags & USAGE_OUT)) {
            ErrorAt(this, token, 3045, "'%s': output only %s cannot have %ss", token->Name,
                scopeNames[scope], valueNames[scope]);
            delete variable->Value;
            variable->Value = NULL;
        } else if ((flags & (USAGE_IN | USAGE_UNIFORM))
            && !IsConstantExpression(variable->Value)) {
            ErrorAt(this, token, 3011, "'%s': %s must be a literal expression", token->Name,
                valueNames[scope]);
            delete variable->Value;
            variable->Value = NULL;
        } else if (!IsConvertible(variable->Type, ((CNodeExpression *)variable->Value)->Type,
            0)) {
            ConversionError(token, token->Name, variable->Type,
                ((CNodeExpression *)variable->Value)->Type, 0);
            delete variable->Value;
            variable->Value = NULL;
        } else {
            if (flags & USAGE_UNIFORM) {
                variable->Default = Fold(variable->Value);
            }
            if (!(flags & (USAGE_IN | USAGE_UNIFORM)) && IsConst(variable->Type)) {
                CNode *folded = Fold(variable->Value);
                delete variable->Value;
                variable->Value = folded;
            } else if ((flags & USAGE_IN) || !(flags & USAGE_UNIFORM)) {
                CNode *initial = variable->Value;
                variable->Value = NULL;
                CNode *target = MakeVariable(name, variable);
                assignment = (CNodeExpression *)MakeOperator(OPERATION_INITIALIZE, target,
                    initial, 1);
                delete target;
                delete initial;
            } else {
                delete variable->Value;
                variable->Value = NULL;
            }
        }
    } else if ((scope == SCOPE_GLOBAL && IsConst(variable->Type) && (flags & USAGE_STATIC))
        || ((scope == SCOPE_BLOCK || scope == SCOPE_LOOP) && IsConst(variable->Type))
        || scope == SCOPE_ANNOTATION) {
        ErrorAt(this, token, 3012, "'%s': missing %s", token->Name, valueNames[scope]);
    }
    if (scope != SCOPE_GLOBAL && scope != SCOPE_STRUCTURE && scope != SCOPE_FUNCTION
        && variable->Semantic) {
        ErrorAt(this, token, 3043, "'%s': %s cannot have semantics", token->Name,
            scopeNames[scope]);
        delete variable->Value;
        variable->Value = NULL;
    }
    if (declaration->Annotations && scope != SCOPE_GLOBAL && scope != SCOPE_FUNCTION) {
        ErrorAt(this, token, 3040, "'%s': %s cannot have annotations", token->Name,
            scopeNames[scope]);
        delete declaration->Annotations;
        declaration->Annotations = NULL;
    }
    if (FAILED(Declare(declaration, 0))) {
        delete assignment;
        goto fail;
    }
    if (assignment) {
        statements->Next = MakeStatement(assignment);
        delete assignment;
        if (!statements->Next) {
            goto fail;
        }
    }
    return statements;
fail:
    delete statements;
    return NULL;
}

// Makes an expression that compiles a function for a shader model: "compile vs_1_1 name(...)".
CNode *CShaderParser::MakeCompile(CNode *profile, CNode *function, CNode *arguments, int bFragment)
{
    CNodeExpression *values = NULL;
    if (!profile || !function) {
        return NULL;
    }
    const ShaderToken *token = &((CNodeToken *)profile)->Token;
    ShaderProfile target;
    if (FAILED(FindProfile(token->Name, 2, &target))) {
        ErrorAt(this, token, 3041, "unsupported compiler target '%s'", token->Name);
        return NULL;
    }
    int base;
    switch (target.Version & 0xffff0000) {
    case 0xffff0000:
        base = bFragment ? BASE_PIXEL_FRAGMENT : BASE_PIXEL_SHADER;
        break;
    case 0xfffe0000:
        base = bFragment ? BASE_VERTEX_FRAGMENT : BASE_VERTEX_SHADER;
        break;
    }
    CNodeExpression *expression = new CNodeExpression(NULL, OPERATION_COMPILE, NULL, NULL, 1,
        token);
    if (!expression) {
        return NULL;
    }
    if (!(expression->Type = new CNodeType(CLASS_OBJECT, base, 1, 1, TYPE_CONST))) {
        goto fail;
    }
    if (!(expression->Left = CopyNode(profile))) {
        goto fail;
    }
    if (!(expression->Right = MakeCall(function, arguments, 1))) {
        goto fail;
    }
    if (!(values = new CNodeExpression(NULL, OPERATION_LIST, NULL, NULL, 1, token))) {
        goto fail;
    }
    if (!(values->Type = new CNodeType(CLASS_OBJECT, base, 1, 1, TYPE_CONST))) {
        goto fail;
    }
    if (!(values->Left = new CNodeList(NULL, NULL, "Value"))) {
        goto fail;
    }
    if (!(values->Left->Value = new CNodeValue(VALUE_NODE, expression, token))) {
        goto fail;
    }
    SetDimensions(values);
    return values;
fail:
        delete expression;
        delete values;
        return NULL;
}
