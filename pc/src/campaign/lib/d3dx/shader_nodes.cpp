// shader_nodes.cpp -- the syntax tree of the D3DX 9 shader compiler: making, comparing and copying
// nodes
//
// The names are invented, see shader_nodes.h.
#include <stddef.h>
#include <string.h>

#include "buffer.h"
#include "shader_nodes.h"

// A node with nothing in it.
CNode::CNode()
{
    Kind = NODE_NONE;
    Value = NULL;
    Next = NULL;
}

// The base of a node of a known kind.
CNode::CNode(int kind)
{
    Kind = kind;
    Value = NULL;
    Next = NULL;
}

// slot 0: deletes a list without a call for each of its nodes
CNode::~CNode()
{
    delete Value;
    while (Next) {
        CNode *node = Next;
        Next = node->Next;
        node->Next = NULL;
        delete node;
    }
}

// slot 1: whether both are of one kind
int CNode::IsEqual(CNode *node)
{
    if (!node) {
        return 0;
    }
    return node->Kind == Kind;
}

// slot 2
CNode *CNode::Copy()
{
    return new CNode(Kind);
}

// slot 3: does nothing in any class
void CNode::Print()
{
}

// Compares two nodes, either of which may be missing.
int NodesEqual(CNode *first, CNode *second)
{
    return first ? first->IsEqual(second) : second == NULL;
}

// Copies a node that may be missing.
CNode *CopyNode(CNode *node)
{
    if (!node) {
        return NULL;
    }
    return node->Copy();
}

// Hangs a node on the end of a list and returns the list.
CNode *AppendNode(CNode *list, CNode *node)
{
    if (!list) {
        return node;
    }
    CNode **link = &list;
    while (*link) {
        link = &(*link)->Next;
    }
    *link = node;
    return list;
}

// An empty list.
CNodeList::CNodeList()
    : CNode(NODE_LIST)
{
    Name = NULL;
}

// One link of a list; the name says what the list holds.
CNodeList::CNodeList(CNode *value, CNode *next, const char *name)
    : CNode(NODE_LIST)
{
    Value = value;
    Next = next;
    Name = name;
}

// slot 0
CNodeList::~CNodeList()
{
}

// slot 1: compares the lists value by value
int CNodeList::IsEqual(CNode *node)
{
    if (!CNode::IsEqual(node)) {
        return 0;
    }
    CNode *list = this;
    while (list && list->Kind == NODE_LIST) {
        if (!node || node->Kind != NODE_LIST || !NodesEqual(list->Value, node->Value)) {
            return 0;
        }
        list = list->Next;
        node = node->Next;
    }
    if (list && !NodesEqual(list, node)) {
        return 0;
    }
    return 1;
}

// slot 2: copies the whole list
CNode *CNodeList::Copy()
{
    CNode *list = this;
    CNode *copy = NULL;
    CNode **link = &copy;
    for (; list; link = &(*link)->Next, list = list->Next) {
        if (list->Kind == NODE_LIST) {
            *link = new CNodeList;
            if (!*link) {
                break;
            }
            ((CNodeList *)*link)->Name = ((CNodeList *)list)->Name;
            CNode *value = list->Value;
            if (value) {
                (*link)->Value = value->Copy();
                if (!(*link)->Value) {
                    delete *link;
                    *link = NULL;
                    break;
                }
            }
        } else {
            *link = list->Copy();
            break;
        }
    }
    return copy;
}

// slot 3
void CNodeList::Print()
{
}

// Whether two tokens are the same text; the place in the source does not matter.
// Its own bytes (0x6b2956) do not match yet: it has no record and stands here for its callers.
static int TokensEqual(const ShaderToken *first, const ShaderToken *second)
{
    if (first->Type != second->Type) {
        return 0;
    }
    switch (first->Type) {
    case TOKEN_VERSION:
    case TOKEN_INTEGER:
    case TOKEN_UNSIGNED:
    case TOKEN_BOOLEAN:
        if (first->Integer != second->Integer) {
            return 0;
        }
        break;
    case TOKEN_CHARACTER:
        return strcmp(first->Character, second->Character) == 0;
    case TOKEN_HALF:
    case TOKEN_FLOAT:
    case TOKEN_DOUBLE:
    case TOKEN_FLOAT_LITERAL:
        return first->Float == second->Float;
    case TOKEN_IDENTIFIER:
        return strcmp(first->Name, second->Name) == 0;
    case TOKEN_STRING:
        return strcmp(first->Name, second->Name) == 0;
    }
    return 1;
}

// A node without a token.
CNodeToken::CNodeToken()
    : CNode(NODE_TOKEN)
{
}

// A node that keeps a token.
CNodeToken::CNodeToken(const ShaderToken *token)
    : CNode(NODE_TOKEN)
{
    Token = *token;
}

// slot 0
CNodeToken::~CNodeToken()
{
}

// slot 1
int CNodeToken::IsEqual(CNode *node)
{
    if (!CNode::IsEqual(node)) {
        return 0;
    }
    return TokensEqual(&Token, &((CNodeToken *)node)->Token) != 0;
}

// slot 2
CNode *CNodeToken::Copy()
{
    CNodeToken *node = new CNodeToken;
    if (!node) {
        return NULL;
    }
    node->Token = Token;
    return node;
}

// slot 3
void CNodeToken::Print()
{
}

// A node with nothing in it yet.
CNodeProgram::CNodeProgram()
    : CNode(NODE_PROGRAM)
{
    Techniques = 0;
    unk_14 = 0;
    NumberCount = 0;
    Declarations = NULL;
}

// The parser's constructor.
CNodeProgram::CNodeProgram(int techniques, int unk54, int unk58, CNode *declarations)
    : CNode(NODE_PROGRAM)
{
    Techniques = techniques;
    unk_14 = unk54;
    NumberCount = unk58;
    Declarations = declarations;
}

// slot 0
CNodeProgram::~CNodeProgram()
{
    delete Declarations;
}

// slot 1
int CNodeProgram::IsEqual(CNode *node)
{
    CNodeProgram *other = (CNodeProgram *)node;
    if (!CNode::IsEqual(node)
        || Techniques != other->Techniques
        || unk_14 != other->unk_14
        || NumberCount != other->NumberCount) {
        return 0;
    }
    return NodesEqual(Declarations, other->Declarations) != 0;
}

// slot 2
CNode *CNodeProgram::Copy()
{
    CNodeProgram *node = new CNodeProgram;
    if (!node) {
        return NULL;
    }
    node->Techniques = Techniques;
    node->unk_14 = unk_14;
    node->NumberCount = NumberCount;
    CNode *child;
    if (((child = Declarations) && !(node->Declarations = child->Copy()))) {
        delete node;
        return NULL;
    }
    return node;
}

// slot 3
void CNodeProgram::Print()
{
}

// A node with nothing in it yet.
CNodeScope::CNodeScope()
    : CNode(NODE_SCOPE)
{
    Scope = 0;
    Context = 0;
    Declarations = NULL;
    Parent = NULL;
}

// The parser's constructor.
CNodeScope::CNodeScope(int scope, int context, CNode *declarations, CNode *parent)
    : CNode(NODE_SCOPE)
{
    Scope = scope;
    Context = context;
    Declarations = declarations;
    Parent = parent;
}

// slot 0
CNodeScope::~CNodeScope()
{
    delete Declarations;
    delete Parent;
}

// slot 1
int CNodeScope::IsEqual(CNode *node)
{
    CNodeScope *other = (CNodeScope *)node;
    if (!CNode::IsEqual(node)
        || Scope != other->Scope
        || Context != other->Context
        || !NodesEqual(Declarations, other->Declarations)
        || !NodesEqual(Parent, other->Parent)) {
        return 0;
    }
    return 1;
}

// slot 2
CNode *CNodeScope::Copy()
{
    CNodeScope *node = new CNodeScope;
    if (!node) {
        return NULL;
    }
    node->Scope = Scope;
    node->Context = Context;
    CNode *child;
    if (((child = Declarations) && !(node->Declarations = child->Copy()))
        || ((child = Parent) && !(node->Parent = child->Copy()))) {
        delete node;
        return NULL;
    }
    return node;
}

// slot 3
void CNodeScope::Print()
{
}

// A node with nothing in it yet.
CNodeDeclaration::CNodeDeclaration()
    : CNode(NODE_DECLARATION)
{
    Declaration = 0;
    Name = NULL;
    Type = NULL;
    Annotations = NULL;
    Context = 0;
    Id = -1;
    bWarned = 0;
    bHidden = 0;
}

// The parser's constructor.
CNodeDeclaration::CNodeDeclaration(int declaration, CNode *name, CNode *type, CNode *annotations)
    : CNode(NODE_DECLARATION)
{
    Declaration = declaration;
    Name = name;
    Type = type;
    Annotations = annotations;
    Context = 0;
    Id = -1;
    bWarned = 0;
    bHidden = 0;
}

// slot 0
CNodeDeclaration::~CNodeDeclaration()
{
    delete Name;
    delete Type;
    delete Annotations;
}

// slot 1
int CNodeDeclaration::IsEqual(CNode *node)
{
    CNodeDeclaration *other = (CNodeDeclaration *)node;
    if (!CNode::IsEqual(node)
        || Declaration != other->Declaration
        || Context != other->Context
        || Id != other->Id
        || bWarned != other->bWarned
        || bHidden != other->bHidden
        || !NodesEqual(Name, other->Name)
        || !NodesEqual(Type, other->Type)
        || !NodesEqual(Annotations, other->Annotations)) {
        return 0;
    }
    return 1;
}

// slot 2
CNode *CNodeDeclaration::Copy()
{
    CNodeDeclaration *node = new CNodeDeclaration;
    if (!node) {
        return NULL;
    }
    node->Declaration = Declaration;
    node->Context = Context;
    node->Id = Id;
    node->bWarned = bWarned;
    node->bHidden = bHidden;
    CNode *child;
    if (((child = Name) && !(node->Name = child->Copy()))
        || ((child = Type) && !(node->Type = child->Copy()))
        || ((child = Annotations) && !(node->Annotations = child->Copy()))) {
        delete node;
        return NULL;
    }
    return node;
}

// slot 3
void CNodeDeclaration::Print()
{
}

// A node with nothing in it yet.
CNodeUsage::CNodeUsage()
    : CNode(NODE_USAGE)
{
    Flags = 0;
    Token = NULL;
    Type = NULL;
}

// The parser's constructor.
CNodeUsage::CNodeUsage(int flags, CNode *token, CNode *type)
    : CNode(NODE_USAGE)
{
    Flags = flags;
    Token = token;
    Type = type;
}

// slot 0
CNodeUsage::~CNodeUsage()
{
    delete Token;
    delete Type;
}

// slot 1
int CNodeUsage::IsEqual(CNode *node)
{
    CNodeUsage *other = (CNodeUsage *)node;
    if (!CNode::IsEqual(node)
        || Flags != other->Flags
        || !NodesEqual(Token, other->Token)
        || !NodesEqual(Type, other->Type)) {
        return 0;
    }
    return 1;
}

// slot 2
CNode *CNodeUsage::Copy()
{
    CNodeUsage *node = new CNodeUsage;
    if (!node) {
        return NULL;
    }
    node->Flags = Flags;
    CNode *child;
    if (((child = Token) && !(node->Token = child->Copy()))
        || ((child = Type) && !(node->Type = child->Copy()))) {
        delete node;
        return NULL;
    }
    return node;
}

// slot 3
void CNodeUsage::Print()
{
}

// A node with nothing in it yet.
CNodeArray::CNodeArray()
    : CNode(NODE_ARRAY)
{
    Type = NULL;
    Count = 0;
}

// The parser's constructor.
CNodeArray::CNodeArray(CNode *type, unsigned int count)
    : CNode(NODE_ARRAY)
{
    Type = type;
    Count = count;
}

// slot 0
CNodeArray::~CNodeArray()
{
    delete Type;
}

// slot 1
int CNodeArray::IsEqual(CNode *node)
{
    CNodeArray *other = (CNodeArray *)node;
    if (!CNode::IsEqual(node)) {
        return 0;
    }
    if (Count != other->Count) {
        return 0;
    }
    if (!NodesEqual(Type, other->Type)) {
        return 0;
    }
    return 1;
}

// slot 2
CNode *CNodeArray::Copy()
{
    CNodeArray *node = new CNodeArray;
    if (!node) {
        return NULL;
    }
    node->Count = Count;
    CNode *child;
    if (((child = Type) && !(node->Type = child->Copy()))) {
        delete node;
        return NULL;
    }
    return node;
}

// slot 3
void CNodeArray::Print()
{
}

// A node with nothing in it yet.
CNodeType::CNodeType()
    : CNode(NODE_TYPE)
{
    Class = 0;
    Base = BASE_FLOAT_LITERAL;
    Rows = 0;
    Columns = 0;
    Flags = 0;
}

// The parser's constructor.
CNodeType::CNodeType(int typeClass, int base, unsigned int rows, unsigned int columns, int flags)
    : CNode(NODE_TYPE)
{
    Class = typeClass;
    Base = base;
    Rows = rows;
    Columns = columns;
    Flags = flags;
}

// slot 0
CNodeType::~CNodeType()
{
}

// slot 1
int CNodeType::IsEqual(CNode *node)
{
    CNodeType *other = (CNodeType *)node;
    if (!CNode::IsEqual(node)
        || Class != other->Class
        || Base != other->Base
        || Rows != other->Rows
        || Columns != other->Columns
        || Flags != other->Flags) {
        return 0;
    }
    return 1;
}

// slot 2
CNode *CNodeType::Copy()
{
    CNodeType *node = new CNodeType;
    if (!node) {
        return NULL;
    }
    node->Class = Class;
    node->Base = Base;
    node->Rows = Rows;
    node->Columns = Columns;
    node->Flags = Flags;
    return node;
}

// slot 3
void CNodeType::Print()
{
}

// A node with nothing in it yet.
CNodeFunction::CNodeFunction()
    : CNode(NODE_FUNCTION)
{
    Id = 0;
    Size = 0;
    Usage = 0;
    Profile = NULL;
    Type = NULL;
    Parameters = NULL;
    Body = NULL;
    Result = NULL;
    SemanticName = NULL;
    Semantic = NULL;
    bBuilding = 0;
    bBody = 0;
}

// The parser's constructor.
CNodeFunction::CNodeFunction(int id, unsigned int size, int usage, CNode *profile, CNode *type,
    CNode *parameters, CNode *body, CNode *result, CNode *semanticName, CNode *semantic)
    : CNode(NODE_FUNCTION)
{
    Id = id;
    Size = size;
    Usage = usage;
    Profile = profile;
    Type = type;
    Parameters = parameters;
    Body = body;
    Result = result;
    SemanticName = semanticName;
    Semantic = semantic;
    bBuilding = 0;
    bBody = 0;
}

// slot 0
CNodeFunction::~CNodeFunction()
{
    delete Profile;
    delete Type;
    delete Parameters;
    delete Body;
    delete Result;
    delete SemanticName;
    delete Semantic;
}

// slot 1
int CNodeFunction::IsEqual(CNode *node)
{
    CNodeFunction *other = (CNodeFunction *)node;
    if (!CNode::IsEqual(node)
        || Id != other->Id
        || Size != other->Size
        || Usage != other->Usage
        || bBuilding != other->bBuilding
        || bBody != other->bBody
        || !NodesEqual(Profile, other->Profile)
        || !NodesEqual(Type, other->Type)
        || !NodesEqual(Parameters, other->Parameters)
        || !NodesEqual(Body, other->Body)
        || !NodesEqual(Result, other->Result)
        || !NodesEqual(SemanticName, other->SemanticName)
        || !NodesEqual(Semantic, other->Semantic)) {
        return 0;
    }
    return 1;
}

// slot 2
CNode *CNodeFunction::Copy()
{
    CNodeFunction *node = new CNodeFunction;
    if (!node) {
        return NULL;
    }
    node->Id = Id;
    node->Size = Size;
    node->Usage = Usage;
    node->bBuilding = bBuilding;
    node->bBody = bBody;
    CNode *child;
    if (((child = Profile) && !(node->Profile = child->Copy()))
        || ((child = Type) && !(node->Type = child->Copy()))
        || ((child = Parameters) && !(node->Parameters = child->Copy()))
        || ((child = Body) && !(node->Body = child->Copy()))
        || ((child = Result) && !(node->Result = child->Copy()))
        || ((child = SemanticName) && !(node->SemanticName = child->Copy()))
        || ((child = Semantic) && !(node->Semantic = child->Copy()))) {
        delete node;
        return NULL;
    }
    return node;
}

// slot 3
void CNodeFunction::Print()
{
}

// A node with nothing in it yet.
CNodeVariable::CNodeVariable()
    : CNode(NODE_VARIABLE)
{
    Id = 0;
    Size = 0;
    ScopeKind = 0;
    Usage = 0;
    Type = NULL;
    Value = NULL;
    Default = NULL;
    Semantic = NULL;
    Semantics = NULL;
    RegisterCount = 0;
    Registers = NULL;
}

// The parser's constructor.
CNodeVariable::CNodeVariable(int id, unsigned int size, int scopeKind, int usage, CNode *type,
    CNode *initial, CNode *defaultValue, CNode *semantic, CNode *semantics)
    : CNode(NODE_VARIABLE)
{
    Id = id;
    Size = size;
    ScopeKind = scopeKind;
    Usage = usage;
    Type = type;
    Value = initial;
    Default = defaultValue;
    Semantic = semantic;
    Semantics = semantics;
    RegisterCount = 0;
    Registers = NULL;
}

// slot 0
CNodeVariable::~CNodeVariable()
{
    delete Type;
    delete Value;
    delete Default;
    delete Semantic;
    delete Semantics;
    delete Registers;
}

// slot 1
int CNodeVariable::IsEqual(CNode *node)
{
    CNodeVariable *other = (CNodeVariable *)node;
    if (!CNode::IsEqual(node)
        || Id != other->Id
        || Size != other->Size
        || ScopeKind != other->ScopeKind
        || Usage != other->Usage
        || RegisterCount != other->RegisterCount
        || !NodesEqual(Type, other->Type)
        || !NodesEqual(Value, other->Value)
        || !NodesEqual(Default, other->Default)
        || !NodesEqual(Semantic, other->Semantic)
        || !NodesEqual(Semantics, other->Semantics)) {
        return 0;
    }
    return memcmp(Registers, other->Registers, RegisterCount * sizeof(ShaderValue *)) == 0;
}

// slot 2
CNode *CNodeVariable::Copy()
{
    CNodeVariable *node = new CNodeVariable;
    if (!node) {
        return NULL;
    }
    node->Id = Id;
    node->Size = Size;
    node->ScopeKind = ScopeKind;
    node->Usage = Usage;
    node->RegisterCount = RegisterCount;
    CNode *child;
    if (((child = Type) && !(node->Type = child->Copy()))
        || ((child = Value) && !(node->Value = child->Copy()))
        || ((child = Default) && !(node->Default = child->Copy()))
        || ((child = Semantic) && !(node->Semantic = child->Copy()))
        || ((child = Semantics) && !(node->Semantics = child->Copy()))) {
        delete node;
        return NULL;
    }
    if (RegisterCount) {
        node->Registers = new ShaderValue *[RegisterCount];
        if (!node->Registers) {
            delete node;
            return NULL;
        }
        memcpy(node->Registers, Registers, RegisterCount * sizeof(ShaderValue *));
    }
    return node;
}

// slot 3
void CNodeVariable::Print()
{
}

// A node with nothing in it yet.
CNodeStatement::CNodeStatement()
    : CNode(NODE_STATEMENT)
{
    Statement = 0;
    First = NULL;
    Condition = NULL;
    Step = NULL;
    Body = NULL;
    Otherwise = NULL;
}

// The parser's constructor.
CNodeStatement::CNodeStatement(int statement, CNode *first, CNode *condition, CNode *step,
    CNode *body, CNode *otherwise)
    : CNode(NODE_STATEMENT)
{
    Statement = statement;
    First = first;
    Condition = condition;
    Step = step;
    Body = body;
    Otherwise = otherwise;
}

// slot 0
CNodeStatement::~CNodeStatement()
{
    delete First;
    delete Condition;
    delete Step;
    delete Body;
    delete Otherwise;
}

// slot 1
int CNodeStatement::IsEqual(CNode *node)
{
    CNodeStatement *other = (CNodeStatement *)node;
    if (!CNode::IsEqual(node)
        || Statement != other->Statement
        || !NodesEqual(First, other->First)
        || !NodesEqual(Condition, other->Condition)
        || !NodesEqual(Step, other->Step)
        || !NodesEqual(Body, other->Body)
        || !NodesEqual(Otherwise, other->Otherwise)) {
        return 0;
    }
    return 1;
}

// slot 2
CNode *CNodeStatement::Copy()
{
    CNodeStatement *node = new CNodeStatement;
    if (!node) {
        return NULL;
    }
    node->Statement = Statement;
    CNode *child;
    if (((child = First) && !(node->First = child->Copy()))
        || ((child = Condition) && !(node->Condition = child->Copy()))
        || ((child = Step) && !(node->Step = child->Copy()))
        || ((child = Body) && !(node->Body = child->Copy()))
        || ((child = Otherwise) && !(node->Otherwise = child->Copy()))) {
        delete node;
        return NULL;
    }
    return node;
}

// slot 3
void CNodeStatement::Print()
{
}

// A node with nothing in it yet.
CNodeExpression::CNodeExpression()
    : CNode(NODE_EXPRESSION)
{
    Type = NULL;
    Rows = 0;
    Columns = 0;
    Operation = 0;
    Left = NULL;
    Right = NULL;
    bLeftFirst = 1;
    memset(&Token, 0, sizeof(Token));
}

// The parser's constructor.
CNodeExpression::CNodeExpression(CNode *type, int operation, CNode *left, CNode *right,
    int leftFirst,
    const ShaderToken *token)
    : CNode(NODE_EXPRESSION)
{
    Type = type;
    Rows = 0;
    Columns = 0;
    Operation = operation;
    Left = left;
    Right = right;
    bLeftFirst = leftFirst;
    Token = *token;
}

// slot 0
CNodeExpression::~CNodeExpression()
{
    delete Type;
    delete Left;
    delete Right;
}

// slot 1
int CNodeExpression::IsEqual(CNode *node)
{
    CNodeExpression *other = (CNodeExpression *)node;
    if (!CNode::IsEqual(node)
        || Rows != other->Rows
        || Columns != other->Columns
        || Operation != other->Operation
        || bLeftFirst != other->bLeftFirst
        || !TokensEqual(&Token, &other->Token)
        || !NodesEqual(Type, other->Type)
        || !NodesEqual(Left, other->Left)
        || !NodesEqual(Right, other->Right)) {
        return 0;
    }
    return 1;
}

// slot 2
CNode *CNodeExpression::Copy()
{
    CNodeExpression *node = new CNodeExpression;
    if (!node) {
        return NULL;
    }
    node->Rows = Rows;
    node->Columns = Columns;
    node->Operation = Operation;
    node->bLeftFirst = bLeftFirst;
    node->Token = Token;
    CNode *child;
    if (((child = Type) && !(node->Type = child->Copy()))
        || ((child = Left) && !(node->Left = child->Copy()))
        || ((child = Right) && !(node->Right = child->Copy()))) {
        delete node;
        return NULL;
    }
    return node;
}

// slot 3
void CNodeExpression::Print()
{
}

// A node with nothing in it yet.
CNodeValue::CNodeValue()
    : CNode(NODE_VALUE)
{
    memset(&Constant, 0, sizeof(Constant));
    memset(&Token, 0, sizeof(Token));
    Constant.Type = VALUE_FLOAT;
}

// Copies a value; it holds a reference to a string and a copy of a node.
CNodeValue::CNodeValue(const ShaderValue *value, const ShaderToken *token)
    : CNode(NODE_VALUE)
{
    Constant = *value;
    Token = *token;
    if (Constant.Type == VALUE_STRING && Constant.String) {
        Constant.String->AddRef();
    }
    if (Constant.Type == VALUE_NODE && Constant.Node) {
        Constant.Node = CopyNode(Constant.Node);
    }
}

// A whole number or a truth value.
CNodeValue::CNodeValue(int type, int value, const ShaderToken *token)
    : CNode(NODE_VALUE)
{
    Constant.Type = type;
    Constant.Integer = value;
    Token = *token;
}

// A number with a fraction.
CNodeValue::CNodeValue(int type, double value, const ShaderToken *token)
    : CNode(NODE_VALUE)
{
    Constant.Type = type;
    Constant.Float = value;
    Token = *token;
}

// The states of a sampler; the node now belongs to the value.
CNodeValue::CNodeValue(int type, CNode *value, const ShaderToken *token)
    : CNode(NODE_VALUE)
{
    Constant.Type = type;
    Constant.Node = value;
    Token = *token;
}

// A string or compiled code.
CNodeValue::CNodeValue(int type, ID3DXBuffer *value, const ShaderToken *token)
    : CNode(NODE_VALUE)
{
    Constant.Type = type;
    Constant.String = value;
    Token = *token;
    if (Constant.String) {
        Constant.String->AddRef();
    }
}

// One component of a variable.
CNodeValue::CNodeValue(int type, int variable, int component, const ShaderToken *token)
    : CNode(NODE_VALUE)
{
    Constant.Type = type;
    Constant.Variable = variable;
    Constant.Component = component;
    Token = *token;
}

// slot 0
CNodeValue::~CNodeValue()
{
    if (Constant.Type == VALUE_STRING && Constant.String) {
        Constant.String->Release();
        Constant.String = NULL;
    }
    if (Constant.Type == VALUE_NODE) {
        delete Constant.Node;
    }
}

// slot 1
int CNodeValue::IsEqual(CNode *node)
{
    CNodeValue *other = (CNodeValue *)node;
    if (!CNode::IsEqual(node)) {
        return 0;
    }
    if (Constant.Type != other->Constant.Type) {
        return 0;
    }
    if (memcmp(&Constant, &other->Constant, sizeof(Constant)) == 0) {
        return 1;
    }
    if (Constant.Type == VALUE_NODE) {
        if (NodesEqual(Constant.Node, other->Constant.Node)) {
            return 1;
        }
    }
    return 0;
}

// slot 2
// BUG: a node is copied into this value, not into the new one, which keeps the pointer of the
// first.
CNode *CNodeValue::Copy()
{
    CNodeValue *node = new CNodeValue;
    if (!node) {
        return NULL;
    }
    node->Constant = Constant;
    node->Token = Token;
    if (Constant.Type == VALUE_NODE && Constant.Node) {
        Constant.Node = CopyNode(Constant.Node);
        if (!Constant.Node) {
            delete node;
            return NULL;
        }
    }
    if (Constant.Type == VALUE_STRING && Constant.String) {
        Constant.String->AddRef();
    }
    return node;
}

// slot 3
void CNodeValue::Print()
{
}

// A node with nothing in it yet.
CNodeAssembly::CNodeAssembly()
    : CNode(NODE_ASSEMBLY)
{
    Code = NULL;
}

// The code that an asm block became.
CNodeAssembly::CNodeAssembly(const ShaderToken *token, ID3DXBuffer *code)
    : CNode(NODE_ASSEMBLY)
{
    Token = *token;
    Code = code;
    if (Code) {
        Code->AddRef();
    }
}

// slot 0
CNodeAssembly::~CNodeAssembly()
{
    if (Code) {
        Code->Release();
        Code = NULL;
    }
}

// slot 1
int CNodeAssembly::IsEqual(CNode *node)
{
    CNodeAssembly *other = (CNodeAssembly *)node;
    if (!CNode::IsEqual(node)) {
        return 0;
    }
    if (!TokensEqual(&Token, &other->Token)) {
        return 0;
    }
    if (other->Code != Code) {
        return 0;
    }
    return 1;
}

// slot 2
CNode *CNodeAssembly::Copy()
{
    CNodeAssembly *node = new CNodeAssembly;
    if (!node) {
        return NULL;
    }
    node->Token = Token;
    node->Code = Code;
    ID3DXBuffer *code = Code;
    if (code) {
        code->AddRef();
    }
    return node;
}

// slot 3
void CNodeAssembly::Print()
{
}

// A node with nothing in it yet.
CNodeState::CNodeState()
    : CNode(NODE_STATE)
{
    Name = NULL;
    Index = NULL;
    Setting = NULL;
}

// The parser's constructor.
CNodeState::CNodeState(CNode *name, CNode *index, CNode *setting)
    : CNode(NODE_STATE)
{
    Name = name;
    Index = index;
    Setting = setting;
}

// slot 0
CNodeState::~CNodeState()
{
    delete Name;
    delete Index;
    delete Setting;
}

// slot 1
int CNodeState::IsEqual(CNode *node)
{
    CNodeState *other = (CNodeState *)node;
    if (!CNode::IsEqual(node)
        || !NodesEqual(Name, other->Name)
        || !NodesEqual(Index, other->Index)
        || !NodesEqual(Setting, other->Setting)) {
        return 0;
    }
    return 1;
}

// slot 2
CNode *CNodeState::Copy()
{
    CNodeState *node = new CNodeState;
    if (!node) {
        return NULL;
    }
    CNode *child;
    if (((child = Name) && !(node->Name = child->Copy()))
        || ((child = Index) && !(node->Index = child->Copy()))
        || ((child = Setting) && !(node->Setting = child->Copy()))) {
        delete node;
        return NULL;
    }
    return node;
}

// slot 3
void CNodeState::Print()
{
}

// A node with nothing in it yet.
CNodeSemantic::CNodeSemantic()
    : CNode(NODE_SEMANTIC)
{
    Target = NULL;
    Name = NULL;
}

// The parser's constructor.
CNodeSemantic::CNodeSemantic(CNode *target, CNode *name)
    : CNode(NODE_SEMANTIC)
{
    Target = target;
    Name = name;
}

// slot 0
CNodeSemantic::~CNodeSemantic()
{
    delete Target;
    delete Name;
}

// slot 1
int CNodeSemantic::IsEqual(CNode *node)
{
    CNodeSemantic *other = (CNodeSemantic *)node;
    if (!CNode::IsEqual(node)
        || !NodesEqual(Target, other->Target)
        || !NodesEqual(Name, other->Name)) {
        return 0;
    }
    return 1;
}

// slot 2
CNode *CNodeSemantic::Copy()
{
    CNodeSemantic *node = new CNodeSemantic;
    if (!node) {
        return NULL;
    }
    CNode *child;
    if (((child = Target) && !(node->Target = child->Copy()))
        || ((child = Name) && !(node->Name = child->Copy()))) {
        delete node;
        return NULL;
    }
    return node;
}

// slot 3
void CNodeSemantic::Print()
{
}
