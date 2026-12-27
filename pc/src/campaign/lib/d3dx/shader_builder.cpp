// shader_builder.cpp -- CShaderBuilder: turns the syntax tree of a D3DX 9 shader into instructions
//
// The names are invented: the library keeps none.

#include <float.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "effect_shader.h"
#include "pixel_shader_1.h"
#include "pixel_shader_2.h"
#include "shader_builder.h"
#include "shader_profile.h"
#include "shader_tokens.h"
#include "vertex_shader.h"

// Constructs a builder without a program. Invented name.
CShaderBuilder::CShaderBuilder()
{
    Tokenizer = NULL;
    Program = NULL;
    Target = NULL;
    Values = NULL;
    bFailed = 0;
    bReturned = 0;
    unk_50 = 0;
}

// Deletes the program and the target. Invented name.
CShaderBuilder::~CShaderBuilder()
{
    delete Program;
    delete Target;
    delete[] Values;
}

// Marks values as not there. Invented name.
int CShaderBuilder::ClearValues(int *values, unsigned int count)
{
    for (unsigned int i = 0; i < count; i++) {
        values[i] = -1;
    }
    return S_OK;
}

// Gives the numbers of a scalar, a vector or a matrix their places in the registers of a variable.
// Invented name.
int CShaderBuilder::PlaceValues(int typeClass, unsigned int rows, unsigned int columns, int flags,
    int *values, int variable, unsigned int *offset, CNode *semantic, unsigned int *count)
{
    unsigned int total = rows * columns;
    if (total) {
        int bTransposed = typeClass == CLASS_MATRIX && !(flags & TYPE_ROW_MAJOR);
        if (bTransposed) {
            unsigned int swapped = rows;
            rows = columns;
            columns = swapped;
        }

        unsigned int width = (columns + 3) / 4;
        unsigned int size = width * rows;
        CCodeVariable *target = Target->GetVariable(variable);
        if (!target) {
            return E_FAIL;
        }
        unsigned int first = target->FirstRegister;
        target->FirstRegister = first + size;
        if (target->Flags & VARIABLE_FIXED) {
            target->Registers = first + size;
        }

        for (unsigned int row = 0; row < rows; row++) {
            for (unsigned int column = 0; column < columns; column++) {
                CCodeValue *value;
                if (bTransposed) {
                    value = Target->GetValue(values[column * rows + row]);
                } else {
                    value = Target->GetValue(values[row * columns + column]);
                }
                if (value) {
                    value->Variable = variable;
                    value->Register = first + row * width + column / 4;
                    value->Component = column % 4;
                    value->Semantic = semantic;
                    value->SemanticOffset =
                        *offset + (value->Register - first) * 4 + value->Component;
                }
            }
        }
        *offset += size * 4;
    }
    if (count) {
        *count = total;
    }
    return S_OK;
}

// Notes the numbers that a variable holds before the program starts, in the order of its
// registers. Invented name.
int CShaderBuilder::KeepDefaults(CNodeVariable *variable)
{
    if (variable->Default && !variable->Registers) {
        unsigned int i;
        variable->RegisterCount = 0;
        for (i = 0; i < variable->Size; i++) {
            CCodeValue *value = Target->GetValue(Values[variable->Id + i]);
            if (variable->RegisterCount < value->SemanticOffset + 1) {
                variable->RegisterCount = value->SemanticOffset + 1;
            }
        }
        variable->Registers = new ShaderValue *[variable->RegisterCount];
        if (!variable->Registers) {
            return E_OUTOFMEMORY;
        }
        memset(variable->Registers, 0, variable->RegisterCount * sizeof(ShaderValue *));

        CNode *list = ((CNodeExpression *)variable->Default)->Left;
        for (i = 0; i < variable->Size && list; i++) {
            CCodeValue *value = Target->GetValue(Values[variable->Id + i]);
            if (!(Target->GetVariable(value->Variable)->Flags & VARIABLE_SAMPLER)) {
                variable->Registers[value->SemanticOffset] = &((CNodeValue *)list->Value)->Constant;
            }
            list = list->Next;
        }
    }
    return S_OK;
}

// Computes a value that depends on constants only. It fails for every other value. Invented name.
int CShaderBuilder::Evaluate(int index, double *number)
{
    int result;
    double answer;
    CCodeValue *value = Target->Values[index];
    if (value->Address != -1) {
        double address;
        result = Evaluate(value->Address, &address);
        if (FAILED(result)) {
            return result;
        }
        unsigned int reg = (int)address + value->Register;
        unsigned int count = Target->GetValueCount();
        unsigned int i;
        for (i = 0; i < count; i++) {
            CCodeValue *other = Target->Values[i];
            if (value->Variable == other->Variable && other->Address == -1
                && reg == other->Register && value->Component == other->Component) {
                goto found;
            }
        }
        return E_FAIL;
    found:
        result = Evaluate(i, &answer);
        if (FAILED(result)) {
            return result;
        }
    } else {
        CCodeVariable *variable = Target->Variables[value->Variable];
        if (variable->Flags & VARIABLE_LITERAL || value->Flags & VALUE_COMPUTED) {
            answer = value->Number;
        } else if (variable->Flags & VARIABLE_WRITE) {
            if (value->Instruction == -1) {
                return E_FAIL;
            }
            CCodeInstruction *instruction = Target->Instructions[value->Instruction];
            unsigned int output;
            for (output = 0; output < instruction->OutputCount; output++) {
                if (index == instruction->Outputs[output]) {
                    break;
                }
            }
            if (output == instruction->OutputCount) {
                return E_FAIL;
            }
            if (instruction->IsUnary()) {
                double operand;
                result = Evaluate(instruction->Inputs[output], &operand);
                if (FAILED(result)) {
                    return result;
                }
                switch (instruction->Code & CODE_OPERATION) {
                case DO_MOVE:
                    answer = operand;
                    break;
                case DO_NEGATE:
                    answer = -operand;
                    break;
                case DO_RECIPROCAL:
                    answer = 1.0 / operand;
                    break;
                case DO_FRACTION:
                    answer = _finite(operand) ? operand - floor(operand) : 0.0;
                    break;
                case DO_EXPONENT:
                    answer = pow(2.0, operand);
                    break;
                case DO_LOGARITHM:
                    answer = log(operand) / log(2.0);
                    break;
                case DO_SQUARE_ROOT:
                    answer = sqrt(operand);
                    break;
                case DO_SINE:
                    answer = sin(operand);
                    break;
                case DO_COSINE:
                    answer = cos(operand);
                    break;
                case DO_ARC_SINE:
                    answer = asin(operand);
                    break;
                case DO_ARC_COSINE:
                    answer = acos(operand);
                    break;
                case DO_ARC_TANGENT:
                    answer = atan(operand);
                    break;
                case DO_CHANGE_X:
                    answer = 0.0;
                    break;
                case DO_CHANGE_Y:
                    answer = 0.0;
                    break;
                default:
                    return E_FAIL;
                }
            } else if (instruction->IsBinary()) {
                double first;
                double second;
                result = Evaluate(instruction->Inputs[output], &first);
                if (FAILED(result)) {
                    return result;
                }
                result = Evaluate(instruction->Inputs[output + instruction->OutputCount], &second);
                if (FAILED(result)) {
                    return result;
                }
                switch (instruction->Code & CODE_OPERATION) {
                case DO_MINIMUM:
                    answer = first < second ? first : second;
                    break;
                case DO_MAXIMUM:
                    answer = first > second ? first : second;
                    break;
                case DO_LESS:
                    answer = first < second ? 1.0 : 0.0;
                    break;
                case DO_NOT_LESS:
                    answer = first >= second ? 1.0 : 0.0;
                    break;
                case DO_ADD:
                    answer = first + second;
                    break;
                case DO_MULTIPLY:
                    answer = first * second;
                    break;
                case DO_ARC_TANGENT_2:
                    answer = atan2(first, second);
                    break;
                default:
                    return E_FAIL;
                }
            } else if (instruction->IsTernary()) {
                double condition;
                double positive;
                double negative;
                result = Evaluate(instruction->Inputs[output], &condition);
                if (FAILED(result)) {
                    return result;
                }
                result = Evaluate(instruction->Inputs[output + instruction->OutputCount],
                    &positive);
                if (FAILED(result)) {
                    return result;
                }
                result = Evaluate(instruction->Inputs[output + instruction->OutputCount * 2],
                    &negative);
                if (FAILED(result)) {
                    return result;
                }
                switch (instruction->Code & CODE_OPERATION) {
                case DO_CHOOSE:
                    answer = condition >= 0.0 ? positive : negative;
                    break;
                default:
                    return E_FAIL;
                }
            } else if (instruction->IsSpecial()) {
                unsigned int count = instruction->Code & CODE_COUNT;
                switch (instruction->Code & CODE_OPERATION) {
                case DO_DOT:
                    answer = 0.0;
                    unsigned int i;
                    for (i = 0; i < count; i++) {
                        double left;
                        double right;
                        result = Evaluate(instruction->Inputs[i], &left);
                        if (FAILED(result)) {
                            return result;
                        }
                        result = Evaluate(instruction->Inputs[count + i], &right);
                        if (FAILED(result)) {
                            return result;
                        }
                        answer += left * right;
                    }
                    break;
                case DO_LIGHT:
                    double diffuse;
                    double specular;
                    double power;
                    answer = 0.0;
                    switch (output) {
                    case 0:
                        answer = 1.0;
                        break;
                    case 1:
                        result = Evaluate(instruction->Inputs[0], &diffuse);
                        if (FAILED(result)) {
                            return result;
                        }
                        if (diffuse > 0.0) {
                            answer = diffuse;
                        }
                        break;
                    case 2:
                        result = Evaluate(instruction->Inputs[0], &diffuse);
                        if (FAILED(result)) {
                            return result;
                        }
                        if (diffuse > 0.0) {
                            result = Evaluate(instruction->Inputs[1], &specular);
                            if (FAILED(result)) {
                                return result;
                            }
                            if (specular > 0.0) {
                                result = Evaluate(instruction->Inputs[3], &power);
                                if (FAILED(result)) {
                                    return result;
                                }
                                answer = pow(specular, power);
                            }
                        }
                        break;
                    case 3:
                        answer = 1.0;
                        break;
                    }
                    break;
                default:
                    return E_FAIL;
                }
            } else {
                return E_FAIL;
            }
        } else {
            return E_FAIL;
        }
    }

    value->Number = answer;
    value->Flags |= VALUE_COMPUTED;
    if (number) {
        *number = answer;
    }
    return S_OK;
}

// Tells whether every value belongs to a semantic. Invented name.
int CShaderBuilder::HaveSemantics(int *values, unsigned int count)
{
    for (unsigned int i = 0; i < count; i++) {
        CCodeValue *value = Target->GetValue(values[i]);
        if (!value || !value->Semantic) {
            return 0;
        }
    }
    return 1;
}

// Tells whether values do not stand column by column in the registers of one variable. Invented
// name.
int CShaderBuilder::IsColumnOrderBroken(int *values, int typeClass, unsigned int rows,
    unsigned int columns)
{
    if (typeClass != CLASS_MATRIX) {
        return rows == 1;
    }
    if (!(rows * columns)) {
        return 0;
    }
    CCodeValue *first = Target->GetValue(values[0]);
    if (!first) {
        return 1;
    }
    CCodeVariable *variable = Target->GetVariable(first->Variable);
    if (!variable) {
        return 1;
    }
    if (!(variable->Flags & VARIABLE_FIXED)) {
        return 1;
    }
    unsigned int width = (rows + 3) / 4;
    for (unsigned int row = 0; row < rows; row++) {
        for (unsigned int column = 0; column < columns; column++) {
            CCodeValue *value = Target->GetValue(values[row * columns + column]);
            if (!value || first->Variable != value->Variable
                || first->Register + row / 4 + column * width != value->Register
                || first->Component + row % 4 != value->Component) {
                return 1;
            }
        }
    }
    return 0;
}

// Tells whether values do not stand row by row in the registers of one variable. Invented name.
int CShaderBuilder::IsRowOrderBroken(int *values, int typeClass, unsigned int rows,
    unsigned int columns)
{
    if (typeClass != CLASS_MATRIX) {
        return rows > 1;
    }
    if (!(rows * columns)) {
        return 0;
    }
    CCodeValue *first = Target->GetValue(values[0]);
    if (!first) {
        return 1;
    }
    CCodeVariable *variable = Target->GetVariable(first->Variable);
    if (!variable) {
        return 1;
    }
    if (!(variable->Flags & VARIABLE_FIXED)) {
        return 1;
    }
    unsigned int width = (columns + 3) / 4;
    for (unsigned int row = 0; row < rows; row++) {
        for (unsigned int column = 0; column < columns; column++) {
            CCodeValue *value = Target->GetValue(values[row * columns + column]);
            if (!value || first->Variable != value->Variable
                || first->Register + column / 4 + row * width != value->Register
                || first->Component + column % 4 != value->Component) {
                return 1;
            }
        }
    }
    return 0;
}

// Finds the function with a name that suits the version best. Invented name.
CNodeFunction *CShaderBuilder::FindFunction(const char *name)
{
    CNodeFunction *best = NULL;
    unsigned int bestVersion = (unsigned int)-1;
    if (Program && Program->Kind == NODE_PROGRAM) {
        for (CNode *list = ((CNodeProgram *)Program)->Declarations; list; list = list->Next) {
            CNodeDeclaration *declaration = (CNodeDeclaration *)list->Value;
            if (declaration && declaration->Kind == NODE_DECLARATION
                && declaration->Declaration == DECLARATION_FUNCTION
                && !strcmp(((CNodeToken *)declaration->Name)->Token.Name, name)) {
                CNodeFunction *function = (CNodeFunction *)declaration->Type;
                if (function->bBody && !(function->Usage & USAGE_STATIC)) {
                    unsigned int version = 0;
                    if (function->Profile) {
                        ShaderProfile profile;
                        version = SUCCEEDED(FindProfile(
                            ((CNodeToken *)function->Profile)->Token.Name, 0, &profile))
                            ? profile.Version : (unsigned int)-1;
                    }
                    if ((!(version & 0xffff0000)
                            || (version & 0xffff0000) == (Version & 0xffff0000))
                        && (!(version & 0xffff) || (version & 0xffff) == (Version & 0xffff))
                        && (bestVersion == (unsigned int)-1 || version > bestVersion)) {
                        best = function;
                        bestVersion = version;
                    }
                }
            }
        }
        return best;
    }
    return NULL;
}

// Finds the function that suits the version best among those with the given numbers. Invented name.
CNodeFunction *CShaderBuilder::FindFunction(CNode *ids, const char **name)
{
    CNodeFunction *best = NULL;
    unsigned int bestVersion = (unsigned int)-1;
    const char *bestName = NULL;
    if (Program && Program->Kind == NODE_PROGRAM) {
        for (CNode *list = ((CNodeProgram *)Program)->Declarations; list; list = list->Next) {
            CNodeDeclaration *declaration = (CNodeDeclaration *)list->Value;
            if (declaration && declaration->Kind == NODE_DECLARATION
                && declaration->Declaration == DECLARATION_FUNCTION) {
                CNode *id;
                for (id = ids; id; id = id->Next) {
                    if (declaration->Id == ((CNodeValue *)id->Value)->Constant.Integer) {
                        break;
                    }
                }
                if (id) {
                    CNodeFunction *function = (CNodeFunction *)declaration->Type;
                    if (function->bBody) {
                        unsigned int version = 0;
                        if (function->Profile) {
                            ShaderProfile profile;
                            version = SUCCEEDED(FindProfile(
                                ((CNodeToken *)function->Profile)->Token.Name, 0, &profile))
                                ? profile.Version : (unsigned int)-1;
                        }
                        if ((!(version & 0xffff0000)
                                || (version & 0xffff0000) == (Version & 0xffff0000))
                            && (!(version & 0xffff) || (version & 0xffff) == (Version & 0xffff))
                            && (bestVersion == (unsigned int)-1 || version > bestVersion)) {
                            best = function;
                            bestVersion = version;
                            bestName = ((CNodeToken *)declaration->Name)->Token.Name;
                        }
                    }
                }
            }
        }
        if (name) {
            *name = bestName;
        }
        return best;
    }
    return NULL;
}

// Prints an error at a declaration or an expression. Invented name.
int BuilderError(CShaderBuilder *builder, CNode *node, int number, const char *format, ...)
{
    char text[256];
    va_list arguments;
    va_start(arguments, format);
    _vsnprintf(text, sizeof(text), format, arguments);
    va_end(arguments);
    text[sizeof(text) - 1] = 0;

    const ShaderToken *token = NULL;
    if (node) {
        switch (node->Kind) {
        case NODE_DECLARATION:
            token = &((CNodeToken *)((CNodeDeclaration *)node)->Name)->Token;
            break;
        case NODE_EXPRESSION:
            token = &((CNodeExpression *)node)->Token;
            break;
        }
    }
    builder->Tokenizer->Errors.Error(token, number, "%s", text);
    builder->bFailed = 1;
    return S_OK;
}

// Prints a warning at an expression. Invented name.
int BuilderWarning(CShaderBuilder *builder, CNode *node, int number, const char *format, ...)
{
    char text[256];
    va_list arguments;
    va_start(arguments, format);
    _vsnprintf(text, sizeof(text), format, arguments);
    va_end(arguments);
    text[sizeof(text) - 1] = 0;

    const ShaderToken *token = NULL;
    if (node) {
        switch (node->Kind) {
        case NODE_EXPRESSION:
            token = &((CNodeExpression *)node)->Token;
            break;
        }
    }
    builder->Tokenizer->Errors.Warning(token, number, "%s", text);
    return S_OK;
}

// Orders variables by the places of their values. Invented name.
int __stdcall CompareValuePlaces(unsigned int first, unsigned int second,
    const CShaderBuilder *builder)
{
    CCodeValue *firstValue = builder->Target->GetValue(builder->Values[first]);
    CCodeValue *secondValue = builder->Target->GetValue(builder->Values[second]);
    int result;
    if (firstValue->Place < secondValue->Place) {
        result = -1;
    } else if (firstValue->Place > secondValue->Place) {
        result = 1;
    } else if (firstValue->Component < secondValue->Component) {
        result = -1;
    } else if (firstValue->Component > secondValue->Component) {
        result = 1;
    } else if (first < second) {
        result = -1;
    } else {
        result = first > second;
    }
    return result;
}

// Builds a loop whose condition is known each time. Invented name.
int CShaderBuilder::BuildLoop(CNode *first, CNode *condition, CNode *step, CNode *body)
{
    int result = BuildStatement(first);
    if (FAILED(result)) {
        return result;
    }
    if (condition) {
        for (unsigned int i = 0; i < 1024; i++) {
            int value;
            result = BuildExpression(condition, &value);
            if (FAILED(result)) {
                return result;
            }
            double number;
            result = Evaluate(value, &number);
            if (FAILED(result)) {
                break;
            }
            if (0.0 == number) {
                return S_OK;
            }
            result = BuildStatement(body);
            if (FAILED(result)) {
                return result;
            }
            if (bReturned) {
                return S_OK;
            }
            result = BuildStatement(step);
            if (FAILED(result)) {
                return result;
            }
            if (bReturned) {
                return S_OK;
            }
        }
    }
    return E_NOTIMPL;
}

// Gives the flags of each number of a type and counts the numbers. Invented name.
unsigned int CShaderBuilder::GetValueFlags(CNode *type, unsigned int *flags)
{
    if (!type) {
        return 0;
    }
    unsigned int count = 0;
    unsigned int i;
    switch (type->Kind) {
    case NODE_LIST:
        while (type && type->Kind == NODE_LIST) {
            count += GetValueFlags(type->Value, flags + count);
            type = type->Next;
        }
        if (type) {
            count += GetValueFlags(type, flags + count);
        }
        break;
    case NODE_DECLARATION:
        count = GetValueFlags(((CNodeDeclaration *)type)->Type, flags);
        break;
    case NODE_ARRAY:
        for (i = 0; i < ((CNodeArray *)type)->Count; i++) {
            count += GetValueFlags(((CNodeArray *)type)->Type, flags + count);
        }
        break;
    case NODE_TYPE: {
        count = ((CNodeType *)type)->Columns * ((CNodeType *)type)->Rows;
        unsigned int known = 0;
        switch (((CNodeType *)type)->Base) {
        case BASE_BOOL:
            known = VALUE_HALF | VALUE_UP_TO_ONE | VALUE_NOT_NEGATIVE | VALUE_WHOLE
                | VALUE_ZERO_OR_ONE;
            break;
        case BASE_INTEGER_LITERAL:
        case BASE_UNSIGNED_LITERAL:
            known = VALUE_WHOLE;
            break;
        case BASE_INTEGER_8:
        case BASE_UNSIGNED_8:
            known = VALUE_HALF | VALUE_WHOLE;
            break;
        case BASE_INTEGER_16:
        case BASE_UNSIGNED_16:
            known = VALUE_SINGLE | VALUE_WHOLE;
            break;
        case BASE_INTEGER_32:
        case BASE_UNSIGNED_32:
            known = VALUE_DOUBLE | VALUE_WHOLE;
            break;
        case BASE_HALF:
            known = VALUE_HALF;
            break;
        case BASE_FLOAT:
            known = VALUE_SINGLE;
            break;
        case BASE_DOUBLE:
            known = VALUE_DOUBLE;
            break;
        }
        for (i = 0; i < count; i++) {
            flags[i] = known;
        }
        break;
    }
    case NODE_VARIABLE:
        count = GetValueFlags(((CNodeVariable *)type)->Type, flags);
        break;
    default:
        BuilderError(this, NULL, 0, "internal error: unknown node");
        break;
    }
    return count;
}

// Tells whether a type holds nothing but numbers. Invented name.
int CShaderBuilder::IsNumeric(CNode *type)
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
        if (((CNodeType *)type)->Class >= CLASS_SCALAR
            && ((CNodeType *)type)->Class <= CLASS_MATRIX) {
            return 1;
        }
        return 0;
    case NODE_VARIABLE:
        return IsNumeric(((CNodeVariable *)type)->Type);
    case NODE_EXPRESSION:
        return IsNumeric(((CNodeExpression *)type)->Type);
    default:
        BuilderError(this, NULL, 0, "internal error: unknown node");
        return 0;
    }
}

// Gives the numbers of any type their places in the registers of a variable. A sampler gets a
// variable of its own. Invented name.
int CShaderBuilder::PlaceType(CNode *type, int *values, int variable, int unk_14, int bSampler,
    CNode *semantic, unsigned int *offset, unsigned int *count)
{
    unsigned int total = 0;
    unsigned int start = 0;
    if (!offset) {
        offset = &start;
    }
    if (type) {
        int result;
        unsigned int part;
        switch (type->Kind) {
        case NODE_LIST: {
            unsigned int first;
            result = PlaceType(type->Value, values, variable, unk_14, bSampler, semantic, offset,
                &first);
            if (FAILED(result)) {
                return result;
            }
            result = PlaceType(type->Next, values + first, variable, unk_14, bSampler, semantic,
                offset, &part);
            if (FAILED(result)) {
                return result;
            }
            total = first + part;
            break;
        }
        case NODE_DECLARATION:
            result = PlaceType(((CNodeDeclaration *)type)->Type, values, variable, unk_14,
                bSampler, semantic, offset, &total);
            if (FAILED(result)) {
                return result;
            }
            break;
        case NODE_ARRAY: {
            if (!bSampler) {
                CNode *element = type;
                while (element && element->Kind == NODE_ARRAY) {
                    element = ((CNodeArray *)element)->Type;
                }
                if (element && element->Kind == NODE_TYPE
                    && ((CNodeType *)element)->Class == CLASS_OBJECT) {
                    variable = Target->AddVariable("s", VARIABLE_READ | VARIABLE_SET
                        | VARIABLE_FIXED | VARIABLE_SAMPLER | VARIABLE_CONSTANT, (unsigned int)-1,
                        4);
                    bSampler = 1;
                }
            }
            for (unsigned int i = 0; i < ((CNodeArray *)type)->Count; i++) {
                result = PlaceType(((CNodeArray *)type)->Type, values + total, variable, unk_14,
                    bSampler, semantic, offset, &part);
                if (FAILED(result)) {
                    return result;
                }
                total += part;
            }
            break;
        }
        case NODE_TYPE:
            if (((CNodeType *)type)->Class == CLASS_OBJECT) {
                if (!bSampler) {
                    variable = Target->AddVariable("s", VARIABLE_READ | VARIABLE_SET
                        | VARIABLE_FIXED | VARIABLE_SAMPLER | VARIABLE_CONSTANT, (unsigned int)-1,
                        4);
                } else {
                    Target->GetVariable(variable)->Flags |= VARIABLE_SAMPLER;
                }
            }
            result = PlaceValues(((CNodeType *)type)->Class, ((CNodeType *)type)->Rows,
                ((CNodeType *)type)->Columns, ((CNodeType *)type)->Flags, values, variable, offset,
                semantic, &total);
            if (FAILED(result)) {
                return result;
            }
            break;
        case NODE_VARIABLE:
            result = PlaceParameter(((CNodeVariable *)type)->Type, values, variable, unk_14,
                bSampler, semantic, offset, ((CNodeVariable *)type)->Semantic,
                ((CNodeVariable *)type)->Semantics, &total);
            if (FAILED(result)) {
                return result;
            }
            break;
        default:
            BuilderError(this, NULL, 0, "internal error: unknown node");
            break;
        }
    }
    if (count) {
        *count = total;
    }
    return S_OK;
}

// Adds to values what their type says about them. Invented name.
int CShaderBuilder::SetValueFlags(CNode *type, int *values, unsigned int count)
{
    unsigned int *flags = new unsigned int[count];
    if (!flags) {
        return E_OUTOFMEMORY;
    }
    GetValueFlags(type, flags);
    for (unsigned int i = 0; i < count; i++) {
        CCodeValue *value = Target->GetValue(values[i]);
        value->Flags |= flags[i];
    }
    delete[] flags;
    return S_OK;
}

// Gives the numbers of a parameter their places. A register that is written behind the parameter
// for the target's own version comes before one for its kind of target and one for every target.
// Invented name.
int CShaderBuilder::PlaceParameter(CNode *type, int *values, int variable, int unk_14,
    int bSampler, CNode *semantic, unsigned int *offset, CNode *inherited, CNode *registers,
    unsigned int *count)
{
    unsigned int total = 0;
    unsigned int start = 0;
    if (type) {
        if (!unk_14 && inherited) {
            semantic = inherited;
            offset = &start;
            unk_14 = 1;
        }
        if (!bSampler && registers && !unk_50) {
            const char *exactName = NULL;
            const char *kindName = NULL;
            const char *anyName = NULL;
            for (; registers; registers = registers->Next) {
                CNodeSemantic *entry = (CNodeSemantic *)registers->Value;
                if (entry->Kind == NODE_SEMANTIC) {
                    const char *name = ((CNodeToken *)entry->Name)->Token.Name;
                    if (entry->Target) {
                        ShaderProfile profile;
                        if (SUCCEEDED(FindProfile(((CNodeToken *)entry->Target)->Token.Name, 0,
                                &profile))) {
                            if (Version == profile.Version) {
                                exactName = name;
                            } else if ((Version & 0xffff0000) == profile.Version) {
                                kindName = name;
                            }
                        }
                    } else {
                        anyName = name;
                    }
                }
            }
            if (!exactName) {
                exactName = kindName;
            }
            if (!exactName) {
                exactName = anyName;
            }
            if (exactName) {
                CCodeVariable *source = Target->GetVariable(variable);
                if (!source) {
                    return E_FAIL;
                }
                variable = Target->CopyVariable(source);
                CCodeVariable *copy = Target->GetVariable(variable);
                if (!copy) {
                    return E_OUTOFMEMORY;
                }
                copy->Flags |= VARIABLE_FIXED | VARIABLE_INDEXED | 0x400;
                copy->Name = exactName;
                bSampler = 1;
            }
        }
        int result = PlaceType(type, values, variable, unk_14, bSampler, semantic, offset, &total);
        if (FAILED(result)) {
            return result;
        }
    }
    if (count) {
        *count = total;
    }
    return S_OK;
}

// Gives the numbers of a variable their places in a copy of a variable of the target. Invented
// name.
int CShaderBuilder::PlaceVariable(CNode *type, int *values, int variable, int unk_14,
    int bSampler, CNode *semantic, CNode *registers)
{
    if (!type) {
        return S_OK;
    }
    unsigned int offset = 0;
    CCodeVariable *source = Target->GetVariable(variable);
    if (!source) {
        return E_FAIL;
    }
    int copy = Target->CopyVariable(source);
    CCodeVariable *target = Target->GetVariable(copy);
    if (!target) {
        return E_OUTOFMEMORY;
    }
    target->Flags |= VARIABLE_FIXED | VARIABLE_INDEXED;
    return PlaceParameter(type, values, copy, unk_14, bSampler, semantic, &offset, semantic,
        registers, NULL);
}

// Gives numbers that are known, and only those, places of their own. Invented name.
int CShaderBuilder::PlaceNumbers(CNode *type, int *values, unsigned int count)
{
    int bKnown = 1;
    unsigned int i;
    for (i = 0; i < count; i++) {
        CCodeValue *value = Target->GetValue(values[i]);
        while (value->Next != (unsigned int)-1 && value->Address == (unsigned int)-1) {
            values[i] = value->Next;
            value = Target->GetValue(values[i]);
        }
        if (!(Target->GetVariable(value->Variable)->Flags & VARIABLE_LITERAL)
            || value->Address != (unsigned int)-1) {
            bKnown = 0;
        }
    }
    if (type && bKnown) {
        for (i = 0; i < count; i++) {
            CCodeValue *value = Target->GetValue(values[i]);
            values[i] = Target->AddValue(Target->LiteralVariable, 0, 0, value->Number);
            if (values[i] == -1) {
                return E_OUTOFMEMORY;
            }
        }
        int result = PlaceVariable(type, values, Target->LiteralVariable, 1, 1, NULL, NULL);
        if (FAILED(result)) {
            return result;
        }
    }
    return S_OK;
}

// Adds an instruction and the values that it sets. Some targets cannot do every instruction: those
// get simpler ones. Invented name.
int CShaderBuilder::Emit(CNode *node, unsigned int code, int *results, int *first, int *second,
    unsigned int flags)
{
    int result;
    if (code == (DO_DOT | 1)) {
        result = Emit(node, DO_MULTIPLY | 1, results, first, second, flags);
        if (FAILED(result)) {
            return result;
        }
        return S_OK;
    }
    if (code == (DO_DOT | 2) && !Target->Traits.bit_5) {
        int products[2];
        memset(products, 0xff, sizeof(products));
        result = Emit(node, DO_MULTIPLY | 1, &products[0], first, second, flags & VALUE_KEPT);
        if (FAILED(result)) {
            return result;
        }
        result = Emit(node, DO_MULTIPLY | 1, &products[1], first + 1, second + 1,
            flags & VALUE_KEPT);
        if (FAILED(result)) {
            return result;
        }
        result = Emit(node, DO_ADD | 1, results, &products[0], &products[1], flags);
        if (FAILED(result)) {
            return result;
        }
        return S_OK;
    }

    unsigned int i;
    if (Target->Traits.bit_7) {
        unsigned int operation = code & CODE_OPERATION;
        if (operation == DO_MINIMUM || operation == DO_MAXIMUM || operation == DO_LESS
            || operation == DO_NOT_LESS) {
            int *parts[4];
            unsigned int count = code & CODE_COUNT;
            int *memory = new int[count * 4];
            if (!memory) {
                return E_OUTOFMEMORY;
            }
            for (i = 0; i < 4; i++) {
                parts[i] = memory + i * count;
            }
            for (i = 0; i < count; i++) {
                switch (operation) {
                case DO_MINIMUM:
                    parts[2][i] = second[i];
                    parts[3][i] = first[i];
                    break;
                case DO_MAXIMUM:
                    parts[2][i] = first[i];
                    parts[3][i] = second[i];
                    break;
                case DO_LESS:
                    parts[2][i] = Zero;
                    parts[3][i] = One;
                    break;
                case DO_NOT_LESS:
                    parts[2][i] = One;
                    parts[3][i] = Zero;
                    break;
                }
            }
            int hr;
            if (FAILED(hr = ClearValues(parts[0], count))
                || FAILED(hr = ClearValues(parts[1], count))
                || FAILED(hr = Emit(node, DO_NEGATE | (count & CODE_COUNT), parts[0], second,
                    NULL, flags & VALUE_KEPT))
                || FAILED(hr = Emit(node, DO_ADD | (count & CODE_COUNT), parts[1], first,
                    parts[0], flags & VALUE_KEPT))
                || FAILED(hr = Emit(node, DO_CHOOSE | (count & CODE_COUNT), results, parts[1],
                    memory + count * 2, flags))) {
                delete[] memory;
                return hr;
            }
            delete[] memory;
            return S_OK;
        }
    }

    int index = Target->AddInstruction(code, (unsigned int)-1, (unsigned int)-1);
    CCodeInstruction *instruction = Target->GetInstruction(index);
    if (!instruction) {
        return E_OUTOFMEMORY;
    }
    unsigned int outputCount = instruction->GetOutputs(0, NULL);
    unsigned int inputCount = instruction->GetInputs(0, NULL);
    unsigned int otherCount = instruction->InputCount - inputCount;
    memcpy(instruction->Inputs, first, inputCount * sizeof(int));
    memcpy(instruction->Inputs + inputCount, second, otherCount * sizeof(int));
    for (i = 0; i < instruction->InputCount; i++) {
        CCodeValue *input = Target->GetValue(instruction->Inputs[i]);
        if (input) {
            input->UseCount++;
        }
    }

    for (i = 0; i < outputCount; i++) {
        CCodeValue *old = NULL;
        if (results && results[i] != -1) {
            old = Target->GetValue(results[i]);
            if (!old) {
                BuilderError(this, NULL, 0, "internal error: result register invalid");
                return E_FAIL;
            }
        }
        int valueIndex = Target->AddValue(Target->TemporaryVariable, 0, 0, 0.0);
        if (valueIndex == -1) {
            return E_OUTOFMEMORY;
        }
        CCodeValue *value = Target->GetValue(valueIndex);
        if (!value) {
            return E_OUTOFMEMORY;
        }
        value->Flags = flags;
        value->Instruction = index;
        instruction->Outputs[i] = valueIndex;
        if (results) {
            results[i] = valueIndex;
        }
        if (old) {
            value->Index = old->Index;
            value->Node = old->Node;
            value->unk_48 = old->unk_48;
        }
        if (value->Index != -1) {
            Values[value->Index] = instruction->Outputs[i];
            if (!value->Node) {
                BuilderError(this, NULL, 0, "internal error: argument missing context (A%u)",
                    valueIndex);
            }
        }
        if (instruction->IsMove()) {
            CCodeValue *source = Target->GetValue(first[i]);
            value->Next = first[i];
            value->Flags |= source->Flags;
            value->Number = source->Number;
        }
    }
    instruction->Node = node;
    instruction->Visit = Visit;
    return S_OK;
}

// Adds the instructions for sines, cosines or both. The angle is brought into the range of one
// turn. A polynomial in its square gives the cosine. Invented name.
int CShaderBuilder::EmitSineCosine(CNode *node, int *values, int *sines, int *cosines,
    unsigned int count)
{
    int result;
    int *memory = NULL;
    if (Target->Traits.bit_8) {
        if (sines) {
            result = Emit(node, DO_SINE | (count & CODE_COUNT), sines, values, NULL,
                VALUE_UP_TO_ONE);
            if (FAILED(result)) {
                goto done;
            }
        }
        if (cosines) {
            result = Emit(node, DO_COSINE | (count & CODE_COUNT), cosines, values, NULL,
                VALUE_UP_TO_ONE);
            if (SUCCEEDED(result)) {
                goto succeeded;
            }
            goto done;
        }
        goto succeeded;
    } else {
        unsigned int sineCount = sines ? count : 0;
        unsigned int cosineCount = cosines ? count : 0;
        unsigned int total = sineCount + cosineCount;
        int perTurn = Target->AddValue(Target->LiteralVariable, 0, 0, 0.15915493866300567);
        int quarter = Target->AddValue(Target->LiteralVariable, 0, 0, 0.25);
        int half = Target->AddValue(Target->LiteralVariable, 0, 0, 0.5);
        int turn = Target->AddValue(Target->LiteralVariable, 0, 0, 6.2831854820251465);
        int minusPi = Target->AddValue(Target->LiteralVariable, 0, 0, -3.1415927410125732);
        int factor10 = Target->AddValue(Target->LiteralVariable, 0, 0, -2.5239851768993087e-07);
        int factor8 = Target->AddValue(Target->LiteralVariable, 0, 0, 2.47609e-05);
        int factor6 = Target->AddValue(Target->LiteralVariable, 0, 0, -0.0013888397);
        int factor4 = Target->AddValue(Target->LiteralVariable, 0, 0, 0.0416666418);
        int factor2 = Target->AddValue(Target->LiteralVariable, 0, 0, -0.4999999963);

        int *parts[27];
        memory = new int[total * 27];
        if (!memory) {
            result = E_OUTOFMEMORY;
            goto done;
        }
        unsigned int i;
        for (i = 0; i < 27; i++) {
            parts[i] = memory + i * total;
        }
        for (i = 0; i < 15; i++) {
            result = ClearValues(parts[i], total);
            if (FAILED(result)) {
                goto done;
            }
        }
        for (i = 0; i < total; i++) {
            parts[15][i] = i < sineCount ? sines[i] : cosines[i - sineCount];
            parts[16][i] = perTurn;
            parts[17][i] = i < sineCount ? quarter : half;
            parts[18][i] = turn;
            parts[19][i] = minusPi;
            parts[20][i] = factor10;
            parts[21][i] = factor8;
            parts[22][i] = factor6;
            parts[23][i] = factor4;
            parts[24][i] = factor2;
            parts[25][i] = One;
            parts[26][i] = i < sineCount ? values[i] : values[i - sineCount];
        }

        result = Emit(node, DO_MULTIPLY | (total & CODE_COUNT), parts[0], parts[26], parts[16], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (total & CODE_COUNT), parts[1], parts[0], parts[17], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_FRACTION | (total & CODE_COUNT), parts[2], parts[1], NULL,
            VALUE_NOT_NEGATIVE | VALUE_UP_TO_ONE);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (total & CODE_COUNT), parts[3], parts[2], parts[18],
            VALUE_NOT_NEGATIVE);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (total & CODE_COUNT), parts[4], parts[3], parts[19], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (total & CODE_COUNT), parts[5], parts[4], parts[4],
            VALUE_NOT_NEGATIVE);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (total & CODE_COUNT), parts[6], parts[5], parts[20], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (total & CODE_COUNT), parts[7], parts[6], parts[21], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (total & CODE_COUNT), parts[8], parts[5], parts[7], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (total & CODE_COUNT), parts[9], parts[8], parts[22], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (total & CODE_COUNT), parts[10], parts[5], parts[9], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (total & CODE_COUNT), parts[11], parts[10], parts[23], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (total & CODE_COUNT), parts[12], parts[5], parts[11], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (total & CODE_COUNT), parts[13], parts[12], parts[24], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (total & CODE_COUNT), parts[14], parts[5], parts[13], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (total & CODE_COUNT), parts[15], parts[14], parts[25],
            VALUE_UP_TO_ONE);
        if (FAILED(result)) {
            goto done;
        }
        memcpy(sines, parts[15], sineCount * sizeof(int));
        memcpy(cosines, parts[15] + sineCount, cosineCount * sizeof(int));
    }
succeeded:
    result = S_OK;
done:
    delete[] memory;
    return result;
}

// Adds the instructions for arc sines, arc cosines or both. Invented name.
int CShaderBuilder::EmitArcSineCosine(CNode *node, int *values, int *sines, int *cosines,
    unsigned int count)
{
    int result;
    int *memory = NULL;
    if (Target->Traits.bit_8) {
        if (sines) {
            result = Emit(node, DO_ARC_SINE | (count & CODE_COUNT), sines, values, NULL, 0);
            if (FAILED(result)) {
                goto done;
            }
        }
        if (cosines) {
            result = Emit(node, DO_ARC_COSINE | (count & CODE_COUNT), cosines, values, NULL,
                VALUE_NOT_NEGATIVE);
            if (SUCCEEDED(result)) {
                goto succeeded;
            }
            goto done;
        }
        goto succeeded;
    } else {
        int factor3 = Target->AddValue(Target->LiteralVariable, 0, 0, -0.0187293);
        int factor2 = Target->AddValue(Target->LiteralVariable, 0, 0, 0.074261);
        int factor1 = Target->AddValue(Target->LiteralVariable, 0, 0, -0.2121144);
        int factor0 = Target->AddValue(Target->LiteralVariable, 0, 0, 1.5707288);
        int minusTwo = Target->AddValue(Target->LiteralVariable, 0, 0, -2.0);
        int pi = Target->AddValue(Target->LiteralVariable, 0, 0, 3.1415927410125732);
        int halfPi = Target->AddValue(Target->LiteralVariable, 0, 0, 1.5707963705062866);

        int *parts[27];
        memory = new int[count * 27];
        if (!memory) {
            result = E_OUTOFMEMORY;
            goto done;
        }
        unsigned int i;
        for (i = 0; i < 27; i++) {
            parts[i] = memory + i * count;
        }
        for (i = 0; i < 19; i++) {
            result = ClearValues(parts[i], count);
            if (FAILED(result)) {
                goto done;
            }
        }
        for (i = 0; i < count; i++) {
            parts[19][i] = One;
            parts[20][i] = factor3;
            parts[21][i] = factor2;
            parts[22][i] = factor1;
            parts[23][i] = factor0;
            parts[24][i] = minusTwo;
            parts[25][i] = pi;
            parts[26][i] = halfPi;
        }

        result = Emit(node, DO_NEGATE | (count & CODE_COUNT), parts[0], values, NULL, 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MAXIMUM | (count & CODE_COUNT), parts[1], values, parts[0],
            VALUE_NOT_NEGATIVE);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_NEGATE | (count & CODE_COUNT), parts[2], parts[1], NULL,
            VALUE_NOT_POSITIVE);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[3], parts[2], parts[19], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_SQUARE_ROOT | (count & CODE_COUNT), parts[4], parts[3], NULL,
            VALUE_NOT_NEGATIVE);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[5], parts[20], parts[1], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[6], parts[5], parts[21], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[7], parts[6], parts[1], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[8], parts[7], parts[22], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[9], parts[8], parts[1], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[10], parts[9], parts[23], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[11], parts[10], parts[4], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[12], parts[11], parts[24], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[13], parts[12], parts[25], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_LESS | (count & CODE_COUNT), parts[14], values, parts[0],
            VALUE_TRUTH);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[15], parts[13], parts[14], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[16], parts[11], parts[15],
            VALUE_NOT_NEGATIVE);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_NEGATE | (count & CODE_COUNT), parts[17], parts[16], NULL,
            VALUE_NOT_POSITIVE);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[18], parts[17], parts[26], 0);
        if (FAILED(result)) {
            goto done;
        }
        if (sines) {
            result = Emit(node, DO_MOVE | (count & CODE_COUNT), sines, parts[18], NULL, 0);
            if (FAILED(result)) {
                goto done;
            }
        }
        if (cosines) {
            result = Emit(node, DO_MOVE | (count & CODE_COUNT), cosines, parts[16], NULL,
                VALUE_NOT_NEGATIVE);
            if (FAILED(result)) {
                goto done;
            }
        }
    }
succeeded:
    result = S_OK;
done:
    delete[] memory;
    return result;
}

// Adds the instructions for arc tangents, with or without divisors of the values. Invented name.
int CShaderBuilder::EmitArcTangent(CNode *node, int *values, int *divisors, int *results,
    unsigned int count)
{
    int result;
    int *memory = NULL;
    if (Target->Traits.bit_8) {
        if (divisors) {
            result = Emit(node, DO_ARC_TANGENT_2 | (count & CODE_COUNT), results, values, divisors,
                0);
        } else {
            result = Emit(node, DO_ARC_TANGENT | (count & CODE_COUNT), results, values, NULL, 0);
        }
        if (FAILED(result)) {
            goto done;
        }
    } else {
        int factor9 = Target->AddValue(Target->LiteralVariable, 0, 0, 0.0208351);
        int factor7 = Target->AddValue(Target->LiteralVariable, 0, 0, -0.085133);
        int factor5 = Target->AddValue(Target->LiteralVariable, 0, 0, 0.180141);
        int factor3 = Target->AddValue(Target->LiteralVariable, 0, 0, -0.3302995);
        int factor1 = Target->AddValue(Target->LiteralVariable, 0, 0, 0.999866);
        int minusTwo = Target->AddValue(Target->LiteralVariable, 0, 0, -2.0);
        int halfPi = Target->AddValue(Target->LiteralVariable, 0, 0, 1.5707963705062866);
        int minusPi = Target->AddValue(Target->LiteralVariable, 0, 0, -3.1415927410125732);

        int *parts[48];
        memory = new int[count * 48];
        if (!memory) {
            result = E_OUTOFMEMORY;
            goto done;
        }
        unsigned int i;
        for (i = 0; i < 48; i++) {
            parts[i] = memory + i * count;
        }
        for (i = 0; i < 39; i++) {
            result = ClearValues(parts[i], count);
            if (FAILED(result)) {
                goto done;
            }
        }
        for (i = 0; i < count; i++) {
            parts[39][i] = factor9;
            parts[40][i] = factor7;
            parts[41][i] = factor5;
            parts[42][i] = factor3;
            parts[43][i] = factor1;
            parts[44][i] = minusTwo;
            parts[45][i] = halfPi;
            parts[46][i] = minusPi;
            parts[47][i] = One;
        }
        if (!divisors) {
            divisors = parts[47];
        }

        result = Emit(node, DO_NEGATE | (count & CODE_COUNT), parts[0], values, NULL, 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MAXIMUM | (count & CODE_COUNT), parts[1], values, parts[0],
            VALUE_NOT_NEGATIVE);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_NEGATE | (count & CODE_COUNT), parts[2], divisors, NULL, 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MAXIMUM | (count & CODE_COUNT), parts[3], divisors, parts[2],
            VALUE_NOT_NEGATIVE);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MINIMUM | (count & CODE_COUNT), parts[4], parts[1], parts[3],
            VALUE_NOT_NEGATIVE);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MAXIMUM | (count & CODE_COUNT), parts[5], parts[1], parts[3],
            VALUE_NOT_NEGATIVE);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_RECIPROCAL | (count & CODE_COUNT), parts[6], parts[5], NULL,
            VALUE_NOT_NEGATIVE);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[7], parts[4], parts[6],
            VALUE_NOT_NEGATIVE | VALUE_UP_TO_ONE);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[8], parts[7], parts[7],
            VALUE_NOT_NEGATIVE | VALUE_UP_TO_ONE);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[9], parts[8], parts[39], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[10], parts[9], parts[40], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[11], parts[8], parts[10], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[12], parts[11], parts[41], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[13], parts[8], parts[12], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[14], parts[13], parts[42], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[15], parts[8], parts[14], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[16], parts[15], parts[43], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[17], parts[7], parts[16], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_LESS | (count & CODE_COUNT), parts[18], parts[3], parts[1],
            VALUE_TRUTH);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[19], parts[17], parts[44], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[20], parts[19], parts[45], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[21], parts[20], parts[18], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[22], parts[21], parts[17], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_LESS | (count & CODE_COUNT), parts[26], divisors, parts[2],
            VALUE_TRUTH);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[27], parts[26], parts[46], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[28], parts[22], parts[27], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MINIMUM | (count & CODE_COUNT), parts[29], values, divisors, 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MAXIMUM | (count & CODE_COUNT), parts[30], values, divisors, 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_NEGATE | (count & CODE_COUNT), parts[31], parts[29], NULL, 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_LESS | (count & CODE_COUNT), parts[32], parts[29], parts[31],
            VALUE_TRUTH);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_NEGATE | (count & CODE_COUNT), parts[33], parts[30], NULL, 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_NOT_LESS | (count & CODE_COUNT), parts[34], parts[30], parts[33],
            VALUE_TRUTH);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[35], parts[32], parts[34],
            VALUE_TRUTH);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[36], parts[28], parts[28], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_NEGATE | (count & CODE_COUNT), parts[37], parts[36], NULL, 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[38], parts[35], parts[37], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), results, parts[28], parts[38], 0);
        if (FAILED(result)) {
            goto done;
        }
    }
    result = S_OK;
done:
    delete[] memory;
    return result;
}

// Chooses between two lists of numbers, each by a condition of its own that is one or zero.
// Invented name.
int CShaderBuilder::EmitSelect(CNode *node, int *results, int *second, int *first, int *condition,
    unsigned int count)
{
    int result;
    int *memory;
    unsigned int i;
    if (Target->Traits.bit_7) {
        for (i = 0; i < count; i++) {
            if (!(Target->Values[condition[i]]->Flags & VALUE_ZERO_OR_ONE)) {
                break;
            }
        }
        if (i == count) {
            int *parts[3];
            memory = new int[count * 3];
            if (!memory) {
                goto noMemory;
            }
            for (i = 0; i < 3; i++) {
                parts[i] = memory + i * count;
            }
            for (i = 0; i < count; i++) {
                parts[1][i] = second[i];
                parts[2][i] = first[i];
            }
            result = ClearValues(parts[0], count);
            if (FAILED(result)) {
                goto done;
            }
            result = ClearValues(results, count);
            if (FAILED(result)) {
                goto done;
            }
            result = Emit(node, DO_NEGATE | (count & CODE_COUNT), parts[0], condition, NULL,
                VALUE_WHOLE | VALUE_NOT_POSITIVE | VALUE_UP_TO_ONE);
            if (FAILED(result)) {
                goto done;
            }
            result = Emit(node, DO_CHOOSE | (count & CODE_COUNT), results, parts[0],
                memory + count, 0);
            if (FAILED(result)) {
                goto done;
            }
            result = S_OK;
            goto done;
        }
    }

    if (!Target->Traits.bit_24) {
        int *parts[3];
        memory = new int[count * 3];
        if (!memory) {
            goto noMemory;
        }
        for (i = 0; i < 3; i++) {
            parts[i] = memory + i * count;
        }
        result = ClearValues(parts[0], count);
        if (FAILED(result)) {
            goto done;
        }
        result = ClearValues(parts[1], count);
        if (FAILED(result)) {
            goto done;
        }
        result = ClearValues(parts[2], count);
        if (FAILED(result)) {
            goto done;
        }
        result = ClearValues(results, count);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_NEGATE | (count & CODE_COUNT), parts[0], second, NULL, 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[1], first, parts[0], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[2], condition, parts[1], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), results, second, parts[2], 0);
        if (SUCCEEDED(result)) {
            goto succeeded;
        }
        goto done;
    } else {
        int *parts[5];
        memory = new int[count * 5];
        if (!memory) {
        noMemory:
            result = E_OUTOFMEMORY;
            goto done;
        }
        for (i = 0; i < 5; i++) {
            parts[i] = memory + i * count;
        }
        for (i = 0; i < count; i++) {
            parts[4][i] = One;
        }
        result = ClearValues(parts[0], count);
        if (FAILED(result)) {
            goto done;
        }
        result = ClearValues(parts[1], count);
        if (FAILED(result)) {
            goto done;
        }
        result = ClearValues(parts[2], count);
        if (FAILED(result)) {
            goto done;
        }
        result = ClearValues(parts[3], count);
        if (FAILED(result)) {
            goto done;
        }
        result = ClearValues(results, count);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_NEGATE | (count & CODE_COUNT), parts[0], condition, NULL, 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), parts[1], parts[0], parts[4], 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[2], parts[1], second, 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_MULTIPLY | (count & CODE_COUNT), parts[3], condition, first, 0);
        if (FAILED(result)) {
            goto done;
        }
        result = Emit(node, DO_ADD | (count & CODE_COUNT), results, parts[2], parts[3], 0);
        if (FAILED(result)) {
            goto done;
        }
    }
succeeded:
    result = S_OK;
done:
    delete[] memory;
    return result;
}

// Builds the two sides of a condition. Each value that they leave different is chosen by the
// condition afterwards. Invented name.
int CShaderBuilder::BuildIf(CNode *condition, CNode *body, CNode *otherwise, int *values)
{
    int *before = NULL;
    int *bodyValues = NULL;
    int *otherwiseValues = NULL;
    int *memory = NULL;
    int *pair = NULL;
    int *bodyPart = NULL;
    int *otherwisePart = NULL;
    int bBodyReturned = 0;
    int bOtherwiseReturned = 0;
    unsigned int width = 0;
    int result;
    unsigned int i;

    if (body && body->Kind == NODE_EXPRESSION) {
        width = ((CNodeExpression *)body)->Columns * ((CNodeExpression *)body)->Rows;
        pair = new int[width * 2];
        if (!pair) {
            goto noMemory;
        }
        bodyPart = pair;
        otherwisePart = pair + width;
    }

    int value;
    result = BuildExpression(condition, &value);
    if (FAILED(result)) {
        goto done;
    }
    {
        double number;
        if (SUCCEEDED(Evaluate(value, &number))) {
            if (0.0 != number) {
                result = width ? BuildExpression(body, bodyPart) : BuildStatement(body);
            } else {
                result = width ? BuildExpression(otherwise, otherwisePart)
                    : BuildStatement(otherwise);
            }
            goto done;
        }
    }

    int negative;
    int distance;
    int inverse;
    int bTrue;
    int bFalse;
    negative = -1;
    distance = -1;
    inverse = -1;
    bTrue = -1;
    bFalse = -1;
    result = Emit(condition, DO_NEGATE | 1, &negative, &value, NULL, 0);
    if (FAILED(result)) {
        goto done;
    }
    result = Emit(condition, DO_MAXIMUM | 1, &distance, &value, &negative,
        VALUE_NOT_NEGATIVE);
    if (FAILED(result)) {
        goto done;
    }
    result = Emit(condition, DO_NEGATE | 1, &inverse, &distance, NULL, VALUE_NOT_POSITIVE);
    if (FAILED(result)) {
        goto done;
    }
    result = Emit(condition, DO_LESS | 1, &bTrue, &inverse, &distance, VALUE_TRUTH);
    if (FAILED(result)) {
        goto done;
    }
    result = Emit(condition, DO_NOT_LESS | 1, &bFalse, &inverse, &distance, VALUE_TRUTH);
    if (FAILED(result)) {
        goto done;
    }

    unsigned int size;
    size = ((CNodeProgram *)Program)->NumberCount;
    if (!(before = new int[size]) || !(bodyValues = new int[size])
        || !(otherwiseValues = new int[size])) {
        goto noMemory;
    }
    memcpy(before, Values, size * sizeof(int));

    if (body) {
        int saved = Condition;
        result = Emit(condition, DO_MULTIPLY | 1, &Condition, &Condition, &bTrue, VALUE_TRUTH);
        if (FAILED(result)) {
            goto done;
        }
        result = width ? BuildExpression(body, bodyPart) : BuildStatement(body);
        if (FAILED(result)) {
            goto done;
        }
        Condition = saved;
        memcpy(bodyValues, Values, size * sizeof(int));
        memcpy(Values, before, size * sizeof(int));
        bBodyReturned = bReturned;
        bReturned = 0;
    } else {
        bodyPart = otherwisePart;
        memcpy(bodyValues, before, size * sizeof(int));
    }

    if (otherwise) {
        int saved = Condition;
        result = Emit(condition, DO_MULTIPLY | 1, &Condition, &Condition, &bFalse, VALUE_TRUTH);
        if (FAILED(result)) {
            goto done;
        }
        result = width ? BuildExpression(otherwise, otherwisePart) : BuildStatement(otherwise);
        if (FAILED(result)) {
            goto done;
        }
        Condition = saved;
        memcpy(otherwiseValues, Values, size * sizeof(int));
        memcpy(Values, before, size * sizeof(int));
        bOtherwiseReturned = bReturned;
        bReturned = 0;
    } else {
        otherwisePart = bodyPart;
        memcpy(otherwiseValues, before, size * sizeof(int));
    }

    unsigned int count;
    count = width;
    for (i = 0; i < size; i++) {
        if (bodyValues[i] != otherwiseValues[i]) {
            if (bodyValues[i] == -1
                || Target->NothingVariable == Target->GetValue(bodyValues[i])->Variable) {
                Values[i] = bodyValues[i] = otherwiseValues[i];
            } else if (otherwiseValues[i] == -1
                || Target->NothingVariable == Target->GetValue(otherwiseValues[i])->Variable) {
                Values[i] = otherwiseValues[i] = bodyValues[i];
            } else {
                count++;
            }
        }
    }

    if (count) {
        int *parts[4];
        memory = new int[count * 4];
        if (!memory) {
            goto noMemory;
        }
        for (i = 0; i < 4; i++) {
            parts[i] = memory + i * count;
        }
        unsigned int next;
        for (next = 0; next < width; next++) {
            parts[0][next] = bTrue;
            parts[1][next] = bodyPart[next];
            parts[2][next] = otherwisePart[next];
        }
        for (i = 0; i < size; i++) {
            if (bodyValues[i] != otherwiseValues[i]) {
                parts[0][next] = bTrue;
                parts[1][next] = bodyValues[i];
                parts[2][next] = otherwiseValues[i];
                next++;
            }
        }
        result = EmitSelect(condition, parts[3], parts[2], parts[1], parts[0], count);
        if (FAILED(result)) {
            goto done;
        }
        if (values) {
            memcpy(values, parts[3], width * sizeof(int));
        }
        next = width;
        for (i = 0; i < size; i++) {
            if (bodyValues[i] != otherwiseValues[i]) {
                CCodeValue *from = Target->GetValue(Values[i]);
                CCodeValue *to = Target->GetValue(parts[3][next]);
                to->CopyUse(from);
                Values[i] = parts[3][next];
                to->Index = i;
                next++;
            }
        }
    }

    bReturned = (bBodyReturned && bOtherwiseReturned) ? 1 : 0;
    result = S_OK;
    if (bBodyReturned != bOtherwiseReturned) {
        BuilderError(this, condition, 3500,
            "asymetric returns from if statements not yet implemented");
        result = E_NOTIMPL;
    }
    goto done;

noMemory:
    result = E_OUTOFMEMORY;
done:
    delete[] before;
    delete[] bodyValues;
    delete[] otherwiseValues;
    delete[] memory;
    delete[] pair;
    return result;
}

// Builds a statement and everything in it. Invented name.
int CShaderBuilder::BuildStatement(CNode *node)
{
    if (!node) {
        return S_OK;
    }
    if (bReturned) {
        return S_OK;
    }
    int result;
    unsigned int i;
    if (node->Kind == NODE_DECLARATION) {
        CNodeDeclaration *declaration = (CNodeDeclaration *)node;
        unsigned int id;
        unsigned int size;
        CNode *type;
        CNode *registers;
        int bUniform;
        int bKeep;
        int bReplaced;
        if (declaration->Declaration == DECLARATION_VARIABLE) {
            CNodeVariable *variable = (CNodeVariable *)declaration->Type;
            id = variable->Id;
            size = variable->Size;
            bUniform = !variable->ScopeKind && (variable->Usage & USAGE_UNIFORM);
            bKeep = variable->ScopeKind && (variable->Usage & USAGE_STATIC);
            bReplaced = variable->Usage & USAGE_REPLACED;
            type = variable->Type;
            registers = variable->Semantics;
            variable->Usage &= ~(TYPE_ROW_MAJOR | TYPE_COLUMN_MAJOR);
        } else if (declaration->Declaration == DECLARATION_FUNCTION) {
            CNodeFunction *function = (CNodeFunction *)declaration->Type;
            bReplaced = 0;
            bUniform = 0;
            bKeep = 0;
            id = function->Id;
            size = function->Size;
            type = function->Type;
            registers = function->Semantic;
            function->Usage &= ~(TYPE_ROW_MAJOR | TYPE_COLUMN_MAJOR);
        } else {
            return S_OK;
        }

        if (bReplaced) {
            BuildExpression(((CNodeVariable *)declaration->Type)->Default, Values + id);
        } else {
        for (i = 0; i < size; i++) {
            if (bKeep && Values[id + i] != -1) {
                continue;
            }
            int index = Target->AddValue(
                bUniform ? Target->ConstantVariable : Target->NothingVariable, 0, 0, 0.0);
            CCodeValue *value = Target->GetValue(index);
            if (value) {
                value->Index = id + i;
                value->Node = node;
                value->unk_48 = i;
            }
            Values[id + i] = index;
        }
        if (bUniform) {
            result = SetValueFlags(type, Values + id, size);
            if (FAILED(result)) {
                return result;
            }
            result = PlaceVariable(type, Values + id, Target->ConstantVariable, 1, 0, NULL,
                registers);
            if (FAILED(result)) {
                return result;
            }
            result = KeepDefaults((CNodeVariable *)declaration->Type);
            if (FAILED(result)) {
                return result;
            }
        }
        }
    } else if (node->Kind == NODE_STATEMENT) {
        CNodeStatement *statement = (CNodeStatement *)node;
        switch (statement->Statement) {
        case STATEMENT_BLOCK:
        case STATEMENT_RETURN: {
            unsigned int first = Target->InstructionCount;
            result = BuildExpression(statement->First, NULL);
            if (FAILED(result)) {
                return result;
            }
            CNode *last = NULL;
            unsigned int line = 0;
            for (i = first; i < Target->InstructionCount; i++) {
                CCodeInstruction *instruction = Target->Instructions[i];
                if (instruction->Visit == (unsigned int)Visit) {
                    CNode *expression = instruction->Node;
                    if (expression && expression->Kind == NODE_EXPRESSION
                        && ((CNodeExpression *)expression)->Token.Line >= line) {
                        last = expression;
                        line = ((CNodeExpression *)expression)->Token.Line;
                    }
                }
            }
            for (i = first; i < Target->InstructionCount; i++) {
                CCodeInstruction *instruction = Target->Instructions[i];
                if (instruction->Visit == (unsigned int)Visit) {
                    instruction->Node = last;
                }
            }
            bReturned = statement->Statement == STATEMENT_RETURN;
            break;
        }
        case STATEMENT_IF:
            result = BuildIf(statement->Condition, statement->Body, statement->Otherwise, NULL);
            if (FAILED(result)) {
                return result;
            }
            break;
        case STATEMENT_LOOP:
            result = BuildLoop(statement->First, statement->Condition, statement->Step,
                statement->Body);
            if (FAILED(result)) {
                if (result == E_NOTIMPL) {
                    BuilderError(this, node, 3500,
                        "general for/do/while statements are not yet implemented");
                    return E_FAIL;
                }
                return result;
            }
            break;
        }
    } else if (node->Kind == NODE_LIST) {
        for (; node && !bReturned; node = node->Next) {
            result = BuildStatement(node->Value);
            if (FAILED(result)) {
                return result;
            }
        }
    } else {
        BuilderError(this, NULL, 0, "internal error: unrecognized statement");
        return E_FAIL;
    }
    return S_OK;
}

// Builds everything that stands outside of functions. Invented name.
int CShaderBuilder::BuildProgram()
{
    CNodeProgram *program = (CNodeProgram *)Program;
    if (!program || program->Kind != NODE_PROGRAM) {
        return S_OK;
    }
    if (!Target) {
        return E_FAIL;
    }
    int result = Target->Initialize((int)program, &Tokenizer->Errors, Version, CompileFlags);
    if (FAILED(result)) {
        return result;
    }
    delete[] Values;
    Values = new int[program->NumberCount];
    if (!Values) {
        return E_OUTOFMEMORY;
    }
    memset(Values, 0xff, program->NumberCount * sizeof(int));
    One = Target->AddValue(Target->LiteralVariable, 0, 0, 1.0);
    Zero = Target->AddValue(Target->LiteralVariable, 0, 0, 0.0);
    MinusOne = Target->AddValue(Target->LiteralVariable, 0, 0, -1.0);
    Condition = One;
    result = BuildStatement(program->Declarations);
    if (FAILED(result)) {
        return result;
    }
    return bFailed ? E_FAIL : S_OK;
}

// Builds the values of a list. Without one, every value is made anew. Invented name.
int CShaderBuilder::BuildValues(CNode *node, int *values, unsigned int count)
{
    unsigned int i;
    if (!node) {
        if (values) {
            for (i = 0; i < count; i++) {
                values[i] = Target->AddValue(Target->TemporaryVariable, 0, 0, 0.0);
                CCodeValue *value = Target->GetValue(values[i]);
                if (value) {
                    value->Index = (unsigned int)-1;
                }
            }
        }
        return S_OK;
    }
    if (node->Kind == NODE_VALUE) {
        ShaderValue *constant = &((CNodeValue *)node)->Constant;
        if (values) {
            if (constant->Type == VALUE_VARIABLE) {
                if (constant->Variable == -1) {
                    for (i = 0; i < count; i++) {
                        values[i] = Default[i];
                    }
                } else {
                    for (i = 0; i < count; i++) {
                        values[i] = Values[constant->Variable + i];
                    }
                }
            } else {
                double number = 0.0;
                unsigned int flags = 0;
                switch (constant->Type) {
                case VALUE_BOOL:
                    number = constant->Integer ? 1.0 : 0.0;
                    flags = VALUE_TRUTH;
                    break;
                case VALUE_INTEGER:
                    number = constant->Integer;
                    flags = VALUE_WHOLE;
                    break;
                case VALUE_UNSIGNED:
                    number = constant->Unsigned;
                    flags = VALUE_WHOLE;
                    break;
                case VALUE_FLOAT:
                    number = constant->Float;
                    break;
                }
                values[0] = Target->AddValue(Target->LiteralVariable, 0, 0, number);
                CCodeValue *value = Target->GetValue(values[0]);
                if (value) {
                    value->Flags |= flags;
                    value->Index = (unsigned int)-1;
                }
            }
        }
        return S_OK;
    }
    if (node->Kind == NODE_EXPRESSION) {
        return BuildExpression(node, values);
    }
    if (node->Kind == NODE_LIST) {
        for (; node; node = node->Next) {
            int result;
            unsigned int size;
            if (node->Value && node->Value->Kind == NODE_VALUE) {
                size = 1;
                if (((CNodeValue *)node->Value)->Constant.Type == VALUE_VARIABLE) {
                    size = ((CNodeValue *)node->Value)->Constant.Component;
                }
                result = BuildValues(node->Value, values, size);
                if (FAILED(result)) {
                    return result;
                }
                if (values) {
                    values += size;
                }
            } else if (node->Value && node->Value->Kind == NODE_EXPRESSION) {
                size = ((CNodeExpression *)node->Value)->Columns
                    * ((CNodeExpression *)node->Value)->Rows;
                result = BuildExpression(node->Value, values);
                if (FAILED(result)) {
                    return result;
                }
                if (values) {
                    values += size;
                }
            } else {
                BuilderError(this, NULL, 0, "internal error: unrecognized value");
                return E_FAIL;
            }
        }
        return S_OK;
    }
    BuilderError(this, NULL, 0, "internal error: unrecognized value");
    return E_FAIL;
}

// Builds an expression whose value is the output of the program. Invented name.
int CShaderBuilder::BuildResult(CNode *node)
{
    CNodeExpression *expression = (CNodeExpression *)node;
    if (expression->Kind != NODE_EXPRESSION) {
        return S_OK;
    }
    int result;
    unsigned int count = expression->Columns * expression->Rows;
    int *values = new int[count];
    if (!values) {
        result = E_OUTOFMEMORY;
        goto done;
    }
    result = ClearValues(values, count);
    if (FAILED(result)) {
        goto done;
    }
    result = BuildExpression(node, values);
    if (FAILED(result)) {
        goto done;
    }
    result = Emit(node, DO_MOVE | (count & CODE_COUNT), values, values, NULL, 0);
    if (FAILED(result)) {
        goto done;
    }
    unsigned int i;
    for (i = 0; i < count; i++) {
        CCodeValue *value = Target->GetValue(values[i]);
        if (value) {
            value->Variable = Target->OutputVariable;
        }
    }
    result = PlaceVariable(expression->Type, values, Target->OutputVariable, 1, 1, NULL, NULL);
done:
    delete[] values;
    if (bFailed) {
        result = E_FAIL;
    }
    return result;
}

// Compiles a function or an expression of a program. The program is parsed first unless the caller
// has it already. Invented name.
int CShaderBuilder::Compile(CShaderTokenizer *tokenizer, CNode *program, const char *function,
    CNode *ids, CNode *expression, CNode *arguments, int unk50, const char *profile,
    unsigned int flags, ID3DXBuffer **code, ID3DXConstantTable **table)
{
    int bVertex10 = 0;
    int bPixel10 = 0;
    if (flags & ~0x3d) {
        return D3DERR_INVALIDCALL;
    }
    if (!code) {
        return D3DERR_INVALIDCALL;
    }

    delete Program;
    delete Target;
    delete[] Values;
    Program = NULL;
    Target = NULL;
    Values = NULL;
    Default = NULL;
    bFailed = 0;
    Tokenizer = tokenizer;
    bReturned = 0;
    Profile = profile;
    Visit = 0;
    unk_3c[0] = 0;
    unk_3c[1] = 0;
    unk_3c[2] = 0;
    unk_3c[3] = 0;
    unk_3c[4] = 0;
    CompileFlags = flags;
    unk_50 = unk50;

    if (expression) {
        Version = VERSION_EFFECT;
        Target = new CEffectShader;
    } else {
        ShaderProfile found;
        if (FAILED(FindProfile(profile, 2, &found))) {
            BuilderError(this, NULL, 3506, "unrecognized compiler target '%s'", Profile);
            return D3DERR_INVALIDCALL;
        }
        Version = found.Version;
        if (Version == 0xfffe0100) {
            Version = 0xfffe0101;
            bVertex10 = 1;
        }
        if (Version == 0xffff0100) {
            Version = 0xffff0101;
            bPixel10 = 1;
        }

        switch (Version) {
        case VERSION_TEXTURE:
            Target = new CEffectShader;
            break;
        case 0xfffe0101:
        case 0xfffe0200:
        case 0xfffe02ff:
            Target = new CVertexShader(unk50);
            break;
        case 0xffff0101:
        case 0xffff0102:
        case 0xffff0103:
        case 0xffff0104:
            CompileFlags &= ~COMPILE_NO_OPTIMIZATION;
            Target = new CPixelShader1;
            break;
        case 0xffff0200:
        case 0xffff02ff:
            Target = new CPixelShader2;
            break;
        default:
            Target = NULL;
            break;
        }
    }
    if (!Target) {
        return E_OUTOFMEMORY;
    }

    int result;
    if (!program) {
        result = CShaderParser().Parse(Tokenizer, CompileFlags, &Program);
        if (FAILED(result)) {
            goto done;
        }
    } else {
        Program = program;
    }
    if (bVertex10) {
        BuilderWarning(this, NULL, 3505, "vs_1_0 is no longer supported; using vs_1_1");
    }
    if (bPixel10) {
        BuilderWarning(this, NULL, 3505, "ps_1_0 is no longer supported; using ps_1_1");
    }

    result = BuildProgram();
    if (FAILED(result)) {
        goto done;
    }
    if (expression) {
        result = BuildResult(expression);
    } else {
        CNodeFunction *found;
        int bVariant;
        if (function) {
            found = FindFunction(function);
            if (!found) {
                BuilderError(this, NULL, 3501, "'%s': entrypoint not found", function);
                goto failed;
            }
            bVariant = 0;
        } else {
            found = FindFunction(ids, &function);
            if (!found) {
                BuilderError(this, NULL, 3501, "overloaded function not found");
                goto failed;
            }
            bVariant = 1;
        }
        result = BuildFunction(function, found, arguments, NULL, 1, bVariant);
    }
    if (FAILED(result)) {
        goto done;
    }
    if (bFailed) {
        result = E_FAIL;
        goto done;
    }
    result = Target->unk_c_method((int *)code, 0);
    if (FAILED(result)) {
        goto done;
    }
    if (table) {
        result = D3DXGetShaderConstantTable((const DWORD *)(*code)->GetBufferPointer(), table);
        if (FAILED(result)) {
            goto done;
        }
    }
    result = S_OK;
    goto done;

failed:
    result = E_FAIL;

done:
    if (!program) {
        delete Program;
    }
    Program = NULL;
    delete Target;
    Target = NULL;
    delete[] Values;
    Values = NULL;
    return result;
}

// Compiles the function with a name. Invented name.
int CShaderBuilder::Compile(CShaderTokenizer *tokenizer, CNode *program, const char *function,
    int unk50, const char *profile, unsigned int flags, ID3DXBuffer **code,
    ID3DXConstantTable **table)
{
    if (code) {
        *code = NULL;
    }
    if (table) {
        *table = NULL;
    }
    if (!function) {
        return D3DERR_INVALIDCALL;
    }
    return Compile(tokenizer, program, function, NULL, NULL, NULL, unk50, profile, flags, code,
        table);
}

// Compiles the function out of a list that suits the profile best. Invented name.
int CShaderBuilder::Compile(CShaderTokenizer *tokenizer, CNode *program, CNode *ids,
    CNode *arguments, int unk50, const char *profile, unsigned int flags, ID3DXBuffer **code,
    ID3DXConstantTable **table)
{
    if (code) {
        *code = NULL;
    }
    if (table) {
        *table = NULL;
    }
    return Compile(tokenizer, program, NULL, ids, NULL, arguments, unk50, profile, flags, code,
        table);
}

// Compiles an expression that stands in a state of an effect. An expression of numbers becomes a
// program. A string or a finished shader is handed over as it is. Invented name.
int CShaderBuilder::CompileExpression(CShaderTokenizer *tokenizer, CNode *program,
    CNode *expression, const char *profile, unsigned int flags, ID3DXBuffer **code,
    ID3DXConstantTable **table)
{
    if (code) {
        *code = NULL;
    }
    if (table) {
        *table = NULL;
    }
    if (IsNumeric(expression)) {
        return Compile(tokenizer, program, NULL, NULL, expression, NULL, 0, profile, flags, code,
            table);
    }
    if (expression->Kind != NODE_EXPRESSION) {
        BuilderError(this, expression, 0, "internal error: expression expected");
        return E_FAIL;
    }
    CNode *node = expression;
    if (((CNodeExpression *)expression)->Columns * ((CNodeExpression *)expression)->Rows > 1) {
        BuilderError(this, expression, 3500,
            "expressions returning objects in an array or struct not yet implemented");
        return E_NOTIMPL;
    }

    while (expression->Kind == NODE_EXPRESSION
        && ((CNodeExpression *)expression)->Operation == OPERATION_LIST) {
        expression = ((CNodeExpression *)expression)->Left;
    }
    while (expression && expression->Kind == NODE_LIST) {
        expression = expression->Value;
    }
    if (expression) {
        if (expression->Kind == NODE_EXPRESSION
            && ((CNodeExpression *)expression)->Operation == OPERATION_COMPILE) {
            profile = ((CNodeToken *)((CNodeExpression *)expression)->Left)->Token.Name;
            expression = ((CNodeExpression *)expression)->Right;
            CNode *ids = ((CNodeExpression *)expression)->Left;
            CNode *arguments = ((CNodeExpression *)expression)->Right;
            return Compile(tokenizer, program, ids, arguments, 0, profile,
                flags, code, table);
        }
        if (expression->Kind == NODE_VALUE) {
            CNodeValue *constant = (CNodeValue *)expression;
            if (constant->Constant.Type == VALUE_NODE
                && constant->Constant.Node->Kind == NODE_EXPRESSION) {
                return CompileExpression(tokenizer, program, constant->Constant.Node, profile,
                    flags, code, table);
            }
            if (constant->Constant.Type == VALUE_STRING) {
                if (code) {
                    *code = constant->Constant.String;
                    (*code)->AddRef();
                }
                if (table) {
                    *table = NULL;
                }
                return S_OK;
            }
            if (constant->Constant.Type == VALUE_VARIABLE
                && constant->Token.Type == TOKEN_IDENTIFIER && constant->Token.Name) {
                if (code) {
                    int result = CreateBuffer(strlen(constant->Token.Name) + 1, code);
                    if (FAILED(result)) {
                        return result;
                    }
                    memcpy((*code)->GetBufferPointer(), constant->Token.Name,
                        (*code)->GetBufferSize());
                }
                if (table) {
                    // The caller learns from this that the buffer holds the name of a variable.
                    *table = (ID3DXConstantTable *)1;
                }
                return S_OK;
            }
        }
    }
    BuilderError(this, node, 3500, "non-trivial object expressions not yet implemented");
    return E_NOTIMPL;
}
