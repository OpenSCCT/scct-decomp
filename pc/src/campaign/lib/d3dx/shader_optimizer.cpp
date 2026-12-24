// shader_optimizer.cpp -- the steps with which the D3DX 9 shader compiler makes its code smaller
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "buffer.h"
#include "shader_program.h"

// Takes the empty instructions out of the table. Invented name.
int CShaderCompiler::RemoveNothing()
{
    unsigned int i;
    unsigned int count;
    for (count = i = 0; i < InstructionCount; i++) {
        CCodeInstruction *instruction = Instructions[i];
        if (instruction->IsNothing()) {
            delete instruction;
        } else {
            Instructions[count++] = instruction;
        }
    }
    if (count == InstructionCount) {
        return S_FALSE;
    }
    memset(&Instructions[count], 0, (InstructionCount - count) * sizeof(CCodeInstruction *));
    InstructionCount = count;
    return S_OK;
}

// Counts the instructions that must come before one, each once for a visit. Invented name.
int CShaderCompiler::CountNeeds(CCodeInstruction *instruction, unsigned int *count,
    unsigned int visit)
{
    if (visit == instruction->Visit) {
        return S_OK;
    }
    instruction->Visit = visit;
    ++*count;
    for (unsigned int i = 0; i < instruction->NeedCount; i++) {
        CCodeInstruction *need = Instructions[instruction->Needs[i]];
        int result = CountNeeds(need, count, visit);
        if (FAILED(result)) {
            return result;
        }
    }
    return S_OK;
}

// Counts the instructions that must come before one, and compares the ends that others need with
// the ends of others. Invented name.
int CShaderCompiler::CountShared(CCodeInstruction *instruction, unsigned int *count,
    unsigned int *shared, unsigned int visit)
{
    int result = CountNeeds(instruction, count, visit);
    if (FAILED(result)) {
        return result;
    }
    for (unsigned int i = 0; i < InstructionCount; i++) {
        CCodeInstruction *user = Instructions[i];
        if (user->bPlaced) {
            continue;
        }
        for (unsigned int j = 0; j < user->NeedCount; j++) {
            CCodeInstruction *need = Instructions[user->Needs[j]];
            if (visit == user->Visit) {
                if (need->bPlaced) {
                    *shared -= 0x10000;
                }
            } else if (visit == need->Visit) {
                *shared += 0x10000;
            }
        }
    }
    return S_OK;
}

// Puts an instruction behind those that it needs, and then the users that now have all that they
// need. Invented name.
int CShaderCompiler::Place(unsigned int index, unsigned int *order, unsigned int *count)
{
    CCodeInstruction *instruction = Instructions[index];
    int result;
    unsigned int i;
    if (instruction->bPlaced) {
        return S_OK;
    }
    for (i = 0; i < instruction->NeedCount; i++) {
        CCodeInstruction *need = Instructions[instruction->Needs[i]];
        unsigned int shared = 0;
        unsigned int needs = 0;
        result = CountShared(need, &needs, &shared, instruction->Needs[i]);
        if (FAILED(result)) {
            return result;
        }
        need->Priority = shared / (needs + 1);
    }
    HeapSort(CompareInstructions, (unsigned int *)instruction->Needs, instruction->NeedCount,
        this);
    for (i = 0; i < instruction->NeedCount; i++) {
        result = Place(instruction->Needs[i], order, count);
        if (FAILED(result)) {
            return result;
        }
    }
    if (instruction->bPlaced) {
        return S_OK;
    }
    instruction->bPlaced = 1;
    order[*count] = index;
    ++*count;
    for (i = 0; i < instruction->NeedCount; i++) {
        CCodeInstruction *need = Instructions[instruction->Needs[i]];
        unsigned int last = -1;
        unsigned int j;
        for (j = 0; j < need->UserCount; j++) {
            if (!Instructions[need->Users[j]]->bPlaced) {
                if (last != -1) {
                    break;
                }
                last = j;
            }
        }
        if (last != -1 && j == need->UserCount) {
            unsigned int user = need->Users[last];
            for (j = 0; j < Instructions[user]->NeedCount; j++) {
                if (!Instructions[Instructions[user]->Needs[j]]->bPlaced) {
                    break;
                }
            }
            if (j >= Instructions[user]->NeedCount) {
                result = Place(user, order, count);
                if (FAILED(result)) {
                    return result;
                }
            }
        }
    }
    return S_OK;
}

// Finds or makes the value for a number at a place of a register. Invented name.
int CShaderCompiler::PlaceNumber(int *values, unsigned int reg, unsigned int component,
    unsigned int value)
{
    int *place = &values[reg * 4 + component];
    if (*place == -1) {
        if (Values[value]->Register == -1) {
            Values[value]->Register = reg;
            Values[value]->Component = component;
            *place = value;
        } else {
            *place = AddValue(LiteralVariable, reg, component, Values[value]->Number);
        }
    }
    return *place;
}

// Makes one variable of all that have some flags and lack others. Invented name.
int CShaderCompiler::JoinVariables(unsigned int target, unsigned int flags, unsigned int excluded)
{
    unsigned int i;
    for (i = 0; i < VariableCount; i++) {
        CCodeVariable *variable = Variables[i];
        if ((variable->Flags & flags) == flags && !(variable->Flags & excluded)) {
            variable->Registers = 0;
        }
    }
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        CCodeVariable *variable = Variables[value->Variable];
        if ((variable->Flags & flags) == flags && !(variable->Flags & excluded)
            && variable->Registers <= value->Register + 1) {
            variable->Registers = value->Register + 1;
        }
    }
    unsigned int registers = 0;
    int bIndexed = 0;
    for (i = 0; i < VariableCount; i++) {
        CCodeVariable *variable = Variables[i];
        if ((variable->Flags & flags) == flags && !(variable->Flags & excluded)) {
            variable->FirstRegister = registers;
            variable->Target = target;
            if (variable->Flags & VARIABLE_INDEXED) {
                bIndexed = 1;
            }
            registers += variable->Registers;
            variable->Registers = 0;
        }
    }
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        CCodeVariable *variable = Variables[value->Variable];
        if ((variable->Flags & flags) == flags && !(variable->Flags & excluded)) {
            value->Variable = variable->Target;
            value->Register += variable->FirstRegister;
        }
    }
    Variables[target]->Registers = registers;
    if (bIndexed) {
        Variables[target]->Flags |= VARIABLE_INDEXED;
    }
    return S_OK;
}

// Sorts up to four values by their component. Invented name.
int CShaderCompiler::SortByComponent(int *values, unsigned int *order, unsigned int count,
    int bReset)
{
    unsigned int i;
    int sorted[4];
    if (bReset) {
        for (i = 0; i < count; i++) {
            order[i] = i;
        }
        for (i = 0; i < count; i++) {
            unsigned int first = i;
            unsigned int component = Values[values[order[i]]]->Component;
            for (unsigned int j = i + 1; j < count; j++) {
                unsigned int other = Values[values[order[j]]]->Component;
                if (other < component || (other == component && j < first)) {
                    first = j;
                    component = other;
                }
            }
            unsigned int swap = order[i];
            order[i] = order[first];
            order[first] = swap;
        }
    }
    for (i = 0; i < count; i++) {
        sorted[i] = values[order[i]];
    }
    for (i = 0; i < count; i++) {
        values[i] = sorted[i];
    }
    return S_OK;
}

// Finds out for every value which instruction sets it, which uses it first and last, and how often
// it is used. Invented name.
int CShaderCompiler::FindUses()
{
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned int index;
    int *writers;
    for (i = 0; i < VariableCount; i++) {
        CCodeVariable *variable = Variables[i];
        variable->FirstUse = -1;
        variable->LastUse = 0;
        variable->UseCount = 0;
    }
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        value->Instruction = -1;
        value->PreviousWriter = -1;
        value->NextWriter = -1;
        value->FirstUse = -1;
        value->LastUse = 0;
        value->UseCount = 0;
    }
    writers = NULL;
    if (unk_40) {
        for (i = 0; i < VariableCount; i++) {
            Variables[i]->FirstRegister = 0;
        }
        for (i = 0; i < ValueCount; i++) {
            CCodeValue *value = Values[i];
            CCodeVariable *variable = Variables[value->Variable];
            if (!(variable->Flags & VARIABLE_FIXED) && (variable->Flags & VARIABLE_WRITE)
                && variable->FirstRegister < value->Register + 1) {
                variable->FirstRegister = value->Register + 1;
            }
        }
        unsigned int count = 0;
        for (i = 0; i < VariableCount; i++) {
            count += Variables[i]->FirstRegister;
        }
        writers = new int[count * 4];
        if (!writers) {
            return E_OUTOFMEMORY;
        }
        memset(writers, 0xff, count * 4 * sizeof(int));
        count = 0;
        for (i = 0; i < VariableCount; i++) {
            Variables[i]->Writers = Variables[i]->FirstRegister ? &writers[count * 4] : NULL;
            count += Variables[i]->FirstRegister;
        }
    }
    for (i = 0; i < InstructionCount; i++) {
        CCodeInstruction *instruction = Instructions[i];
        if (!instruction || instruction->IsNothing()) {
            continue;
        }
        for (k = 0; k < instruction->InputCount; k++) {
            index = instruction->Inputs[k];
            while (index != -1) {
                CCodeValue *value = Values[index];
                if (i < value->FirstUse) {
                    value->FirstUse = i;
                }
                value->UseCount++;
                value->LastUse = i;
                if (value->Address != -1) {
                    CCodeVariable *variable = Variables[value->Variable];
                    if (i < variable->FirstUse) {
                        variable->FirstUse = i;
                    }
                    variable->UseCount++;
                    variable->LastUse = i;
                }
                index = value->Address;
            }
        }
        for (j = 0; j < instruction->OutputCount; j++) {
            CCodeValue *value = Values[instruction->Outputs[j]];
            CCodeVariable *variable = Variables[value->Variable];
            value->Instruction = i;
            if (unk_40 && variable->Writers) {
                unsigned int place = value->Register * 4 + value->Component;
                unsigned int writer = variable->Writers[place];
                if (writer != -1) {
                    CCodeInstruction *other = Instructions[writer];
                    for (k = 0; k < other->OutputCount; k++) {
                        CCodeValue *previous = Values[other->Outputs[k]];
                        if (value->Variable == previous->Variable
                            && value->Address == previous->Address
                            && value->Register == previous->Register
                            && value->Component == previous->Component) {
                            value->PreviousWriter = other->Outputs[k];
                            previous->NextWriter = i;
                            break;
                        }
                    }
                }
                variable->Writers[place] = i;
            }
            index = value->Address;
            while (index != -1) {
                value = Values[index];
                if (i < value->FirstUse) {
                    value->FirstUse = i;
                }
                value->UseCount++;
                value->LastUse = i;
                if (value->Address != -1) {
                    variable = Variables[value->Variable];
                    if (i < variable->FirstUse) {
                        variable->FirstUse = i;
                    }
                    variable->UseCount++;
                    variable->LastUse = i;
                }
                index = value->Address;
            }
        }
    }
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        CCodeVariable *variable = Variables[value->Variable];
        if (value->Address == -1) {
            if (value->FirstUse > variable->FirstUse) {
                value->FirstUse = variable->FirstUse;
            }
            if (value->LastUse < variable->LastUse) {
                value->LastUse = variable->LastUse;
            }
            value->UseCount += variable->UseCount;
        }
    }
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        if (value->PreviousWriter == -1) {
            value->PreviousWriter = 0;
        } else {
            CCodeValue *previous = Values[value->PreviousWriter];
            if (previous->FirstUse == previous->LastUse) {
                value->PreviousWriter = previous->Instruction + 1;
            } else {
                value->PreviousWriter = previous->LastUse;
            }
        }
    }
    delete[] writers;
    return S_OK;
}

// Gives every value its own place. Invented name.
int CShaderCompiler::ResetIndices()
{
    for (unsigned int i = 0; i < ValueCount; i++) {
        Values[i]->Index = i;
    }
    return S_OK;
}

// Puts the value that Index names in the place of each value. Invented name.
int CShaderCompiler::ReplaceValues()
{
    unsigned int i;
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        if (value->Address != -1) {
            value->Address = Values[value->Address]->Index;
        }
    }
    for (i = 0; i < InstructionCount; i++) {
        CCodeInstruction *instruction = Instructions[i];
        if (!instruction->Code) {
            continue;
        }
        unsigned int j;
        for (j = 0; j < instruction->InputCount; j++) {
            instruction->Inputs[j] = Values[instruction->Inputs[j]]->Index;
        }
        for (j = 0; j < instruction->OutputCount; j++) {
            instruction->Outputs[j] = Values[instruction->Outputs[j]]->Index;
        }
    }
    return S_OK;
}

// Reports an error at the place of a node and marks the compilation as failed. Invented name.
int CodeError(CShaderCompiler *compiler, CNode *node, int number, const char *format, ...)
{
    char message[256];
    const ShaderToken *token;
    va_list arguments;
    va_start(arguments, format);
    _vsnprintf(message, sizeof(message), format, arguments);
    message[sizeof(message) - 1] = 0;
    token = NULL;
    if (node) {
        switch (node->Kind) {
        case NODE_TOKEN:
            token = &((CNodeToken *)node)->Token;
            break;
        case NODE_EXPRESSION:
            token = &((CNodeExpression *)node)->Token;
            break;
        }
    }
    compiler->Errors->Error(token, number, "%s", message);
    compiler->bFailed = 1;
    return S_OK;
}

// Reports a warning at the place of a node. Invented name.
int CodeWarning(CShaderCompiler *compiler, CNode *node, int number, const char *format, ...)
{
    char message[256];
    const ShaderToken *token;
    va_list arguments;
    va_start(arguments, format);
    _vsnprintf(message, sizeof(message), format, arguments);
    message[sizeof(message) - 1] = 0;
    token = NULL;
    if (node) {
        switch (node->Kind) {
        case NODE_TOKEN:
            token = &((CNodeToken *)node)->Token;
            break;
        case NODE_EXPRESSION:
            token = &((CNodeExpression *)node)->Token;
            break;
        }
    }
    compiler->Errors->Warning(token, number, "%s", message);
    return S_OK;
}

// Adds the compiler's own variables and asks the target for its limits. Invented name.
int CShaderCompiler::Initialize(int unk28, CShaderErrors *errors, int version,
    unsigned int compileFlags)
{
    if (!errors) {
        return E_FAIL;
    }
    unk_28 = unk28;
    Errors = errors;
    Version = version;
    CompileFlags = compileFlags;
    bFailed = 0;
    bOptimized = 0;
    unk_40 = 0;
    NothingVariable = AddVariable("x", 0, 0xffffffff, 4);
    LiteralVariable = AddVariable("l", VARIABLE_CONSTANT | VARIABLE_LITERAL | VARIABLE_SET
        | VARIABLE_READ, 0xffffffff, 4);
    ConstantVariable = AddVariable("c", VARIABLE_CONSTANT | VARIABLE_FIXED | VARIABLE_SET
        | VARIABLE_READ, 0xffffffff, 4);
    InputVariable = AddVariable("v", VARIABLE_FIXED | VARIABLE_SET | VARIABLE_READ, 0xffffffff, 4);
    OutputVariable = AddVariable("o", VARIABLE_FIXED | VARIABLE_OUTPUT | VARIABLE_WRITE,
        0xffffffff, 4);
    TemporaryVariable = AddVariable("r", VARIABLE_WRITE | VARIABLE_READ, 0xffffffff, 4);
    AddressVariable = AddVariable("a", VARIABLE_ADDRESS | VARIABLE_WRITE, 0xffffffff, 4);
    SamplerVariable = AddVariable("s", VARIABLE_CONSTANT | VARIABLE_SAMPLER | VARIABLE_FIXED
        | VARIABLE_SET | VARIABLE_READ, 0xffffffff, 4);
    if (VariableCount != 8) {
        return E_OUTOFMEMORY;
    }
    memset(&unk_6c, 0, sizeof(*this) - offsetof(CShaderCompiler, unk_6c));
    int result = SetLimits();
    if (FAILED(result)) {
        return result;
    }
    result = SetName(NULL);
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// Copies the tables of another compiler. Invented name.
int CShaderCompiler::Initialize(const CShaderCompiler *source)
{
    int result;
    unsigned int i;
    if (!source) {
        return E_FAIL;
    }
    unk_28 = source->unk_28;
    Errors = source->Errors;
    Version = source->Version;
    CompileFlags = source->CompileFlags;
    bOptimized = source->bOptimized;
    unk_40 = source->unk_40;
    NothingVariable = source->NothingVariable;
    LiteralVariable = source->LiteralVariable;
    ConstantVariable = source->ConstantVariable;
    InputVariable = source->InputVariable;
    OutputVariable = source->OutputVariable;
    TemporaryVariable = source->TemporaryVariable;
    AddressVariable = source->AddressVariable;
    SamplerVariable = source->SamplerVariable;
    for (i = 0; i < VariableCount; i++) {
        delete Variables[i];
    }
    for (i = 0; i < ValueCount; i++) {
        delete Values[i];
    }
    for (i = 0; i < InstructionCount; i++) {
        delete Instructions[i];
    }
    VariableCount = 0;
    ValueCount = 0;
    InstructionCount = 0;
    if (source->VariableCount > VariableCapacity) {
        delete[] Variables;
        if (!(Variables = new CCodeVariable *[source->VariableCapacity])) {
            goto failed;
        }
        VariableCapacity = source->VariableCapacity;
    }
    if (source->ValueCount > ValueCapacity) {
        delete[] Values;
        if (!(Values = new CCodeValue *[source->ValueCapacity])) {
            goto failed;
        }
        ValueCapacity = source->ValueCapacity;
    }
    if (source->InstructionCount > InstructionCapacity) {
        delete[] Instructions;
        if (!(Instructions = new CCodeInstruction *[source->InstructionCapacity])) {
            goto failed;
        }
        InstructionCapacity = source->InstructionCapacity;
    }
    VariableCount = source->VariableCount;
    ValueCount = source->ValueCount;
    InstructionCount = source->InstructionCount;
    memset(Variables, 0, VariableCount * sizeof(CCodeVariable *));
    memset(Values, 0, ValueCount * sizeof(CCodeValue *));
    memset(Instructions, 0, InstructionCount * sizeof(CCodeInstruction *));
    for (i = 0; i < VariableCount; i++) {
        if (!(Variables[i] = new CCodeVariable)) {
            goto failed;
        }
        result = Variables[i]->Initialize(source->Variables[i]);
        if (FAILED(result)) {
            return result;
        }
    }
    for (i = 0; i < ValueCount; i++) {
        if (!(Values[i] = new CCodeValue)) {
            goto failed;
        }
        result = Values[i]->Initialize(source->Values[i]);
        if (FAILED(result)) {
            return result;
        }
    }
    for (i = 0; i < InstructionCount; i++) {
        if (!(Instructions[i] = new CCodeInstruction)) {
            goto failed;
        }
        result = Instructions[i]->Initialize(source->Instructions[i]);
        if (FAILED(result)) {
            return result;
        }
    }
    result = SetLimits();
    if (FAILED(result)) {
        return result;
    }
    result = SetName(source->Name);
    if (FAILED(result)) {
        return result;
    }
    return S_OK;

failed:
    return E_OUTOFMEMORY;
}

// Reports the values that are read before they are set, and the parts of the target that the
// program uses in a way it must not. Invented name.
int CShaderCompiler::CheckValues()
{
    unsigned int i;
    unsigned int j;
    int bFound = 0;
    for (i = 0; i < VariableCount; i++) {
        CCodeVariable *variable = Variables[i];
        variable->FirstUse = -1;
        variable->FirstWrite = -1;
    }
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        value->FirstUse = -1;
        value->Instruction = -1;
    }
    for (i = 0; i < InstructionCount; i++) {
        CCodeInstruction *instruction = Instructions[i];
        if (instruction->IsNothing()) {
            continue;
        }
        for (j = 0; j < instruction->InputCount; j++) {
            CCodeValue *value = Values[instruction->Inputs[j]];
            if (i < value->FirstUse) {
                value->FirstUse = i;
            }
            while (value->Address != -1) {
                if (i < Variables[value->Variable]->FirstUse) {
                    Variables[value->Variable]->FirstUse = i;
                }
                value = Values[value->Address];
                if (i < value->FirstUse) {
                    value->FirstUse = i;
                }
            }
        }
        for (j = 0; j < instruction->OutputCount; j++) {
            CCodeValue *value = Values[instruction->Outputs[j]];
            if (i < value->Instruction) {
                value->Instruction = i;
            }
            if (value->Address != -1) {
                if (i < Variables[value->Variable]->FirstWrite) {
                    Variables[value->Variable]->FirstWrite = i;
                }
                value = Values[value->Address];
                if (i < value->FirstUse) {
                        value->FirstUse = i;
                    }
                while (value->Address != -1) {
                    if (i < Variables[value->Variable]->FirstUse) {
                        Variables[value->Variable]->FirstUse = i;
                    }
                    value = Values[value->Address];
                    if (i < value->FirstUse) {
                        value->FirstUse = i;
                    }
                }
            }
        }
    }
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        CCodeVariable *variable = Variables[value->Variable];
        if (variable->FirstUse < value->FirstUse) {
            value->FirstUse = variable->FirstUse;
        }
        if (variable->FirstWrite < value->Instruction) {
            value->Instruction = variable->FirstWrite;
        }
        if (!(variable->Flags & VARIABLE_SET) && value->FirstUse != -1
            && value->FirstUse <= value->Instruction) {
            CNodeDeclaration *node = (CNodeDeclaration *)value->Node;
            if (node && node->Kind == NODE_DECLARATION && node->Name
                && node->Name->Kind == NODE_TOKEN) {
                if (!node->bWarned) {
                    CodeError(this, Instructions[value->FirstUse]->Node, 4000,
                        "variable '%s' used without having been completely initialized",
                        ((CNodeToken *)node->Name)->Token.Name);
                    node->bWarned = 1;
                }
            } else {
                CodeError(this, NULL, 0,
                    "internal error: argument used without having been initialized (A%u)", i);
            }
            bFound = 1;
        } else if ((variable->Flags & VARIABLE_OUTPUT) && value->Instruction == -1) {
            CodeError(this, NULL, 0, "internal error: output argument was never initialized (A%u)",
                i);
            bFound = 1;
        } else if (!(variable->Flags & VARIABLE_WRITE) && value->Instruction != -1) {
            CodeError(this, NULL, 0, "internal error: cannot write to argument pool (A%u)", i);
            bFound = 1;
        } else if (!(variable->Flags & (VARIABLE_READ | VARIABLE_ADDRESS))
            && value->FirstUse != -1) {
            CodeError(this, NULL, 0, "internal error: cannot read from argument pool (A%u)", i);
            bFound = 1;
        } else if (bOptimized && !(variable->Flags & (VARIABLE_LITERAL | VARIABLE_OUTPUT))
            && value->FirstUse == -1 && ((variable->Flags & VARIABLE_SET)
            || (value->Instruction != -1 && !Instructions[value->Instruction]->IsSpecial()))) {
            CodeError(this, NULL, 0, "internal error: argument was never used (A%u)", i);
            bFound = 1;
        }
    }
    if (bFound) {
        return E_FAIL;
    }
    return S_OK;
}

// Says how many numbers a type holds. Invented name.
unsigned int CShaderCompiler::CountNumbers(CNode *type)
{
    if (!type) {
        return 0;
    }
    switch (type->Kind) {
    case NODE_LIST:
        return CountNumbers(type->Next) + CountNumbers(type->Value);
    case NODE_ARRAY:
        return CountNumbers(((CNodeArray *)type)->Type) * ((CNodeArray *)type)->Count;
    case NODE_TYPE:
        return ((CNodeType *)type)->Rows * ((CNodeType *)type)->Columns;
    case NODE_DECLARATION:
        return CountNumbers(((CNodeDeclaration *)type)->Type);
    case NODE_VARIABLE:
        return CountNumbers(((CNodeVariable *)type)->Type);
    default:
        CodeError(this, NULL, 0, "internal error: unknown node");
        return 0;
    }
}

// Removes the components that an instruction computes twice from the same operands. Invented name.
int CShaderCompiler::RemoveCopies()
{
    int bChanged = 0;
    ResetIndices();
    for (unsigned int i = 0; i < InstructionCount; i++) {
        CCodeInstruction *instruction = Instructions[i];
        if (!instruction->IsUnary() && !instruction->IsBinary()) {
            continue;
        }
        unsigned int width = instruction->Code & CODE_COUNT;
        unsigned int second = instruction->IsBinary() ? width : 0;
        unsigned int count = width;
        int bCommutative = instruction->IsCommutative();
        unsigned int j;
        unsigned int k;
        for (j = 1; j < width; j++) {
            CCodeValue *value = Values[instruction->Outputs[j]];
            if (Variables[value->Variable]->Flags & VARIABLE_OUTPUT) {
                continue;
            }
            for (k = 0; k < j; k++) {
                if (instruction->Outputs[k] == -1
                    || (Variables[Values[instruction->Outputs[k]]->Variable]->Flags
                    & VARIABLE_OUTPUT)) {
                    continue;
                }
                if ((Values[instruction->Inputs[j]]->Index == Values[instruction->Inputs[k]]->Index
                    && Values[instruction->Inputs[second + j]]->Index
                    == Values[instruction->Inputs[second + k]]->Index)
                    || (bCommutative && Values[instruction->Inputs[j]]->Index
                    == Values[instruction->Inputs[second + k]]->Index
                    && Values[instruction->Inputs[second + j]]->Index
                    == Values[instruction->Inputs[k]]->Index)) {
                    value->Index = Values[instruction->Outputs[k]]->Index;
                    instruction->Outputs[j] = -1;
                    count--;
                    break;
                }
            }
        }
        if (count < width) {
            k = 0;
            for (j = 0; j < width; j++) {
                if (instruction->Outputs[j] != -1) {
                    instruction->Outputs[k] = instruction->Outputs[j];
                    instruction->Inputs[k] = instruction->Inputs[j];
                    if (second) {
                        instruction->Inputs[second + k] = instruction->Inputs[second + j];
                    }
                    k++;
                }
            }
            if (second) {
                for (j = 0; j < count; j++) {
                    instruction->Inputs[count + j] = instruction->Inputs[second + j];
                }
            }
            instruction->Code = (instruction->Code & ~CODE_COUNT) | (count & CODE_COUNT);
            instruction->InputCount = second ? count * 2 : count;
            instruction->OutputCount = count;
            bChanged = 1;
        }
    }
    if (!bChanged) {
        return S_FALSE;
    }
    ReplaceValues();
    return S_OK;
}

// Takes the values that nothing uses out of the table. Invented name.
int CShaderCompiler::RemoveUnusedValues()
{
    unsigned int i;
    unsigned int j;
    int bChanged = 0;
    for (i = 0; i < VariableCount; i++) {
        Variables[i]->FirstUse = 0;
    }
    for (i = 0; i < ValueCount; i++) {
        Values[i]->FirstUse = 0;
    }
    for (i = 0; i < InstructionCount; i++) {
        CCodeInstruction *instruction = Instructions[i];
        if (!instruction->Code) {
            continue;
        }
        for (j = 0; j < instruction->InputCount; j++) {
            CCodeValue *value = Values[instruction->Inputs[j]];
            value->FirstUse++;
            while (value->Address != -1) {
                Variables[value->Variable]->FirstUse++;
                CCodeValue *next = Values[value->Address];
                next->FirstUse++;
                value = next;
            }
        }
        for (j = 0; j < instruction->OutputCount; j++) {
            CCodeValue *value = Values[instruction->Outputs[j]];
            value->FirstUse++;
            while (value->Address != -1) {
                Variables[value->Variable]->FirstUse++;
                CCodeValue *next = Values[value->Address];
                next->FirstUse++;
                value = next;
            }
        }
    }
    for (i = 0; i < VariableCount; i++) {
        if ((Variables[i]->Flags & VARIABLE_INDEXED) && !Variables[i]->FirstUse) {
            Variables[i]->Flags &= ~VARIABLE_INDEXED;
            bChanged = 1;
        }
    }
    unsigned int count = 0;
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        if (value->Address == -1 && (Variables[value->Variable]->Flags & VARIABLE_INDEXED)) {
            value->FirstUse += Variables[value->Variable]->FirstUse;
        }
        if (value->FirstUse) {
            value->Index = count++;
        } else {
            value->Index = -1;
        }
    }
    if (count == ValueCount) {
        return bChanged ? S_OK : S_FALSE;
    }
    ReplaceValues();
    count = 0;
    for (i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        if (value->FirstUse) {
            Values[count++] = value;
        } else {
            delete value;
        }
    }
    memset(&Values[count], 0, (ValueCount - count) * sizeof(CCodeValue *));
    ValueCount = count;
    return S_OK;
}

// Checks the code, makes it smaller and turns it into code of the target. Invented name.
int CShaderCompiler::unk_c_method(int *unk4, int unk8)
{
    int result;
    bOptimized = 0;
    unk_40 = 0;
    unk_44 = 0;
    if (unk4) {
        *unk4 = 0;
    }
    if (FAILED(result = CheckValues()) || FAILED(result = RemoveUnused())
        || FAILED(result = MergeValues()) || FAILED(result = RemoveUnusedValues())) {
        return result;
    }
    if (!(CompileFlags & 8)) {
        result = Optimize();
        if (FAILED(result)) {
            return result;
        }
    }
    bOptimized = 1;
    result = unk_1c_method();
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// Gives the registers their last numbers and removes the moves from a register to itself.
// Invented name.
int CShaderCompiler::FinishVariables()
{
    int result;
    result = JoinVariables(TemporaryVariable, VARIABLE_WRITE | VARIABLE_READ, VARIABLE_INDEXED);
    if (FAILED(result)) {
        return result;
    }
    result = JoinVariables(AddressVariable, VARIABLE_ADDRESS | VARIABLE_WRITE,
        VARIABLE_INDEXED | VARIABLE_READ);
    if (FAILED(result)) {
        return result;
    }
    result = AssignRegisters(TemporaryVariable, unk_70, 1);
    if (FAILED(result)) {
        return result;
    }
    result = AssignRegisters(AddressVariable, unk_74, 1);
    if (FAILED(result)) {
        return result;
    }
    if ((Version & 0xffff0000) == 0x46580000) {
        result = JoinVariables(ConstantVariable, VARIABLE_CONSTANT,
            VARIABLE_LITERAL | VARIABLE_SAMPLER);
        if (FAILED(result)) {
            return result;
        }
    }
    if ((Version & 0xffff0000) != 0xfffe0000) {
        result = JoinVariables(InputVariable, VARIABLE_SET, VARIABLE_CONSTANT);
        if (FAILED(result)) {
            return result;
        }
    }
    result = JoinVariables(OutputVariable, VARIABLE_OUTPUT, 0);
    if (FAILED(result)) {
        return result;
    }
    result = JoinVariables(TemporaryVariable, VARIABLE_WRITE | VARIABLE_READ, 0);
    if (FAILED(result)) {
        return result;
    }
    result = JoinVariables(AddressVariable, VARIABLE_ADDRESS | VARIABLE_WRITE, VARIABLE_READ);
    if (FAILED(result)) {
        return result;
    }
    if ((Version & 0xffff0000) != 0xffff0000) {
        result = JoinVariables(SamplerVariable, VARIABLE_SAMPLER, 0);
        if (FAILED(result)) {
            return result;
        }
    }
    if (!(CompileFlags & 8)) {
        int bChanged = 0;
        ResetIndices();
        for (unsigned int i = 0; i < InstructionCount; i++) {
            CCodeInstruction *instruction = Instructions[i];
            if (!instruction->IsMove()) {
                continue;
            }
            unsigned int count = 0;
            for (unsigned int j = 0; j < instruction->OutputCount; j++) {
                CCodeValue *output = Values[instruction->Outputs[j]];
                CCodeValue *input = Values[instruction->Inputs[j]];
                if (output->Variable == input->Variable && output->Address == input->Address
                    && output->Register == input->Register
                    && output->Component == input->Component) {
                    output->Index = instruction->Inputs[j];
                } else {
                    instruction->Outputs[count] = instruction->Outputs[j];
                    instruction->Inputs[count] = instruction->Inputs[j];
                    count++;
                }
            }
            if (count != instruction->OutputCount) {
                instruction->Code = count ? CODE_MOVE | (count & CODE_COUNT) : 0;
                instruction->InputCount = count;
                instruction->OutputCount = count;
                bChanged = 1;
            }
        }
        if (bChanged) {
            if (FAILED(result = ReplaceValues()) || FAILED(result = RemoveUnusedValues())
                || FAILED(result = RemoveNothing())) {
                return result;
            }
        }
    }
    return S_OK;
}

// Repeats the steps until none of them changes the code. Invented name.
int CShaderCompiler::Optimize()
{
    if (CompileFlags & 8) {
        return S_OK;
    }
    int result = JoinOutputs();
    if (FAILED(result)) {
        return result;
    }
    unsigned int round;
    for (round = 0; round < 256; round++) {
        int bChanged;
        if (FAILED(result = unk_6c123a())) {
            return result;
        }
        bChanged = result == S_OK;
        if (FAILED(result = RemoveUnused())) {
            return result;
        }
        bChanged |= result == S_OK;
        if (FAILED(result = MergeValues())) {
            return result;
        }
        bChanged |= result == S_OK;
        if (FAILED(result = RemoveCopies())) {
            return result;
        }
        bChanged |= result == S_OK;
        if (FAILED(result = unk_6bb068())) {
            return result;
        }
        bChanged |= result == S_OK;
        if (FAILED(result = unk_6bbbe1())) {
            return result;
        }
        bChanged |= result == S_OK;
        if (FAILED(result = FoldAddresses())) {
            return result;
        }
        bChanged |= result == S_OK;
        if (!bChanged) {
            break;
        }
    }
    if (round == 256) {
        CodeWarning(this, NULL, 0, "internal warning: optimization did not converge");
    }
    bOptimized = 1;
    if (FAILED(result = RemoveMoves()) || FAILED(result = RemoveNothing())
        || FAILED(result = RemoveUnusedValues())) {
        return result;
    }
    for (unsigned int i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        CCodeVariable *variable = Variables[value->Variable];
        if ((variable->Flags & VARIABLE_LITERAL) && !(variable->Flags & VARIABLE_INDEXED)) {
            value->Variable = LiteralVariable;
        }
    }
    return S_OK;
}

// Gives the values their registers and the instructions their order. Invented name.
int CShaderCompiler::unk_1c_method()
{
    int result;
    for (unsigned int i = 0; i < ValueCount; i++) {
        CCodeValue *value = Values[i];
        if (!(Variables[value->Variable]->Flags & VARIABLE_FIXED)) {
            value->Register = -1;
            value->Component = -1;
        }
    }
    if (FAILED(result = RemoveNothing()) || FAILED(result = RemoveUnusedValues())
        || FAILED(result = unk_6b8233()) || FAILED(result = SplitInstructions())
        || FAILED(result = RemoveNothing()) || FAILED(result = unk_6be1ff())
        || FAILED(result = unk_6bf5d1()) || FAILED(result = unk_6c1cc8())) {
        return result;
    }
    unk_40 = 1;
    if (!(CompileFlags & 8) && FAILED(result = OrderInstructions())) {
        return result;
    }
    if (!(CompileFlags & 8) && FAILED(result = BalanceRegisters())) {
        return result;
    }
    if (FAILED(result = RemoveNothing()) || FAILED(result = RemoveUnusedValues())
        || FAILED(result = FinishVariables()) || FAILED(result = SortOperands())) {
        return result;
    }
    return S_OK;
}
