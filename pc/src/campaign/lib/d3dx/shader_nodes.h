// shader_nodes.h -- the syntax tree of the D3DX 9 shader compiler
//
// Every name of a class or a member here is invented: the library keeps none. The kinds are the
// numbers that
// the constructors store; what a node holds comes from the parser's productions (0x6cb2e3), the
// names of its
// lists ("Semantics", "Passes", "States", "Decls") and its messages.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_NODES_H
#define CAMPAIGN_LIB_D3DX_SHADER_NODES_H

struct ID3DXBuffer;
struct ShaderValue;

enum NodeKind {
    NODE_NONE,
    NODE_LIST,
    NODE_TOKEN,
    NODE_PROGRAM,
    NODE_SCOPE,
    NODE_DECLARATION,
    NODE_USAGE,
    NODE_ARRAY,
    NODE_TYPE,
    NODE_FUNCTION,
    NODE_VARIABLE,
    NODE_STATEMENT,
    NODE_EXPRESSION,
    NODE_VALUE,
    NODE_ASSEMBLY,
    NODE_STATE,
    NODE_SEMANTIC,
    NODE_CODE,
    NODE_REGISTER
};

// What the tokenizer hands to the parser.
enum TokenType {
    TOKEN_VERSION,
    TOKEN_CHARACTER,
    TOKEN_INTEGER,
    TOKEN_UNSIGNED,
    TOKEN_BOOLEAN,
    TOKEN_HALF,
    TOKEN_FLOAT,
    TOKEN_DOUBLE,
    TOKEN_FLOAT_LITERAL,
    TOKEN_IDENTIFIER,
    TOKEN_STRING,
    TOKEN_END_OF_LINE = 12,
    TOKEN_END_OF_FILE
};

struct ShaderToken {
    int Type;
    int unk_4;
    union {
        int Integer;
        unsigned int Unsigned;
        double Float;
        const char *Name;
        char Character[8];
    };
    const char *File;
    int Line;
    const char *Text;       // where the token stands in the source
    unsigned int Length;
};

// The base of every node. Next is used by lists only, but each node owns what stands there.
class CNode {
public:
    CNode();
    CNode(int kind);
    virtual ~CNode();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    int Kind;
    CNode *Value;
    CNode *Next;
};

int NodesEqual(CNode *first, CNode *second);
CNode *CopyNode(CNode *node);
CNode *AppendNode(CNode *list, CNode *node);

class CNodeList : public CNode {
public:
    CNodeList();
    CNodeList(CNode *value, CNode *next, const char *name);
    virtual ~CNodeList();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    const char *Name;
};

class CNodeToken : public CNode {
public:
    CNodeToken();
    CNodeToken(const ShaderToken *token);
    virtual ~CNodeToken();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    ShaderToken Token;
};

class CNodeProgram : public CNode {
public:
    CNodeProgram();
    CNodeProgram(int techniques, int unk54, int unk58, CNode *declarations);
    virtual ~CNodeProgram();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    int Techniques;
    int unk_14;
    unsigned int NumberCount;       // of all variables together
    CNode *Declarations;
};

enum ScopeKind {
    SCOPE_GLOBAL,
    SCOPE_STRUCTURE,
    SCOPE_FUNCTION,
    SCOPE_BLOCK,
    SCOPE_LOOP,
    SCOPE_ANNOTATION,
    SCOPE_TECHNIQUE,
    SCOPE_PASS
};

class CNodeScope : public CNode {
public:
    CNodeScope();
    CNodeScope(int scope, int context, CNode *declarations, CNode *parent);
    virtual ~CNodeScope();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    int Scope;
    int Context;
    CNode *Declarations;
    CNode *Parent;
};

enum DeclarationKind {
    DECLARATION_TYPE,
    DECLARATION_VARIABLE,
    DECLARATION_FUNCTION,
    DECLARATION_TECHNIQUE,
    DECLARATION_PASS
};

class CNodeDeclaration : public CNode {
public:
    CNodeDeclaration();
    CNodeDeclaration(int declaration, CNode *name, CNode *type, CNode *annotations);
    virtual ~CNodeDeclaration();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    int Declaration;
    CNode *Name;
    CNode *Type;
    CNode *Annotations;
    int Context;
    int Id;
    int bWarned;
    int bHidden;
};

enum UsageFlags {
    USAGE_EXTERN = 1,
    USAGE_STATIC = 2,
    USAGE_VOLATILE = 4,
    USAGE_SHARED = 8,
    USAGE_IN = 0x10,
    USAGE_OUT = 0x20,
    USAGE_UNIFORM = 0x40,
    USAGE_REPLACED = 0x80,          // its default stands for the variable
    USAGE_INLINE = 0x100
};

class CNodeUsage : public CNode {
public:
    CNodeUsage();
    CNodeUsage(int flags, CNode *token, CNode *type);
    virtual ~CNodeUsage();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    int Flags;
    CNode *Token;
    CNode *Type;
};

class CNodeArray : public CNode {
public:
    CNodeArray();
    CNodeArray(CNode *type, unsigned int count);
    virtual ~CNodeArray();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    CNode *Type;
    unsigned int Count;
};

enum TypeClass {
    CLASS_SCALAR,
    CLASS_VECTOR,
    CLASS_MATRIX,
    CLASS_OBJECT,
    CLASS_STRUCTURE,
    CLASS_COUNT
};

// The names come from the text that the compiler prints for a type (0x6c31e3).
enum BaseType {
    BASE_BOOL,
    BASE_INTEGER_LITERAL,
    BASE_INTEGER_8,
    BASE_INTEGER_16,
    BASE_INTEGER_32,
    BASE_UNSIGNED_LITERAL,
    BASE_UNSIGNED_8,
    BASE_UNSIGNED_16,
    BASE_UNSIGNED_32,
    BASE_FLOAT_LITERAL,
    BASE_HALF,
    BASE_FLOAT,
    BASE_DOUBLE,
    BASE_NULL,
    BASE_STRING,
    BASE_TEXTURE,
    BASE_TEXTURE_1D,
    BASE_TEXTURE_2D,
    BASE_TEXTURE_3D,
    BASE_TEXTURE_CUBE,
    BASE_SAMPLER,
    BASE_SAMPLER_1D,
    BASE_SAMPLER_2D,
    BASE_SAMPLER_3D,
    BASE_SAMPLER_CUBE,
    BASE_PIXEL_SHADER,
    BASE_VERTEX_SHADER,
    BASE_PIXEL_FRAGMENT,
    BASE_VERTEX_FRAGMENT,
    BASE_COUNT
};

enum TypeFlags {
    TYPE_CONST = 0x200,
    TYPE_ROW_MAJOR = 0x400,
    TYPE_COLUMN_MAJOR = 0x800
};

class CNodeType : public CNode {
public:
    CNodeType();
    CNodeType(int typeClass, int base, unsigned int rows, unsigned int columns, int flags);
    virtual ~CNodeType();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    int Class;
    int Base;
    unsigned int Rows;
    unsigned int Columns;
    int Flags;
};

class CNodeFunction : public CNode {
public:
    CNodeFunction();
    CNodeFunction(int id, unsigned int size, int usage, CNode *profile, CNode *type,
        CNode *parameters,
        CNode *body, CNode *result, CNode *semanticName, CNode *semantic);
    virtual ~CNodeFunction();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    int Id;
    unsigned int Size;
    int Usage;
    CNode *Profile;
    CNode *Type;
    CNode *Parameters;
    CNode *Body;
    CNode *Result;
    CNode *SemanticName;
    CNode *Semantic;
    int bBuilding;              // while the builder is inside of it
    int bBody;
};

class CNodeVariable : public CNode {
public:
    CNodeVariable();
    CNodeVariable(int id, unsigned int size, int scopeKind, int usage, CNode *type, CNode *initial,
        CNode *defaultValue, CNode *semantic, CNode *semantics);
    virtual ~CNodeVariable();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    int Id;
    unsigned int Size;
    int ScopeKind;
    int Usage;
    CNode *Type;
    CNode *Value;
    CNode *Default;
    CNode *Semantic;
    CNode *Semantics;
    unsigned int RegisterCount;
    ShaderValue **Registers;
};

enum StatementKind {
    STATEMENT_BLOCK,
    STATEMENT_RETURN,
    STATEMENT_IF,
    STATEMENT_LOOP
};

class CNodeStatement : public CNode {
public:
    CNodeStatement();
    CNodeStatement(int statement, CNode *first, CNode *condition, CNode *step, CNode *body,
        CNode *otherwise);
    virtual ~CNodeStatement();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    int Statement;
    CNode *First;
    CNode *Condition;
    CNode *Step;
    CNode *Body;
    CNode *Otherwise;
};

// What an expression does with its two sides.
enum ExpressionOperation {
    OPERATION_LIST,
    OPERATION_KEEP_LEFT,
    OPERATION_INCREMENT,
    OPERATION_DECREMENT,
    OPERATION_NOT,
    OPERATION_NEGATE,
    OPERATION_PLUS,
    OPERATION_MULTIPLY,
    OPERATION_DIVIDE,
    OPERATION_MODULO,
    OPERATION_ADD,
    OPERATION_SUBTRACT,
    OPERATION_LESS,
    OPERATION_GREATER,
    OPERATION_LESS_EQUAL,
    OPERATION_GREATER_EQUAL,
    OPERATION_EQUAL,
    OPERATION_NOT_EQUAL,
    OPERATION_AND,
    OPERATION_OR,
    OPERATION_INITIALIZE,
    OPERATION_ASSIGN,
    OPERATION_INDEX,
    OPERATION_SWIZZLE,
    OPERATION_CONDITIONAL,
    OPERATION_CALL,
    OPERATION_INTRINSIC,
    OPERATION_COMPILE,
    OPERATION_MULTIPLY_ASSIGN,
    OPERATION_DIVIDE_ASSIGN,
    OPERATION_MODULO_ASSIGN,
    OPERATION_ADD_ASSIGN,
    OPERATION_SUBTRACT_ASSIGN,
    OPERATION_INCREMENT_AFTER,
    OPERATION_DECREMENT_AFTER
};

class CNodeExpression : public CNode {
public:
    CNodeExpression();
    CNodeExpression(CNode *type, int operation, CNode *left, CNode *right, int leftFirst,
        const ShaderToken *token);
    virtual ~CNodeExpression();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    CNode *Type;
    unsigned int Rows;
    unsigned int Columns;
    int Operation;
    CNode *Left;
    CNode *Right;
    int bLeftFirst;
    int unk_2c;
    ShaderToken Token;
};

enum ValueType {
    VALUE_BOOL,
    VALUE_INTEGER,
    VALUE_UNSIGNED,
    VALUE_FLOAT,
    VALUE_NODE,
    VALUE_STRING,
    VALUE_VARIABLE
};

struct ShaderValue {
    int Type;
    union {
        int Integer;
        unsigned int Unsigned;
        double Float;
        CNode *Node;
        ID3DXBuffer *String;
        struct {
            int Variable;
            int Component;
        };
    };
};

class CNodeValue : public CNode {
public:
    CNodeValue();
    CNodeValue(const ShaderValue *value, const ShaderToken *token);
    CNodeValue(int type, int value, const ShaderToken *token);
    CNodeValue(int type, double value, const ShaderToken *token);
    CNodeValue(int type, CNode *value, const ShaderToken *token);
    CNodeValue(int type, ID3DXBuffer *value, const ShaderToken *token);
    CNodeValue(int type, int variable, int component, const ShaderToken *token);
    virtual ~CNodeValue();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    ShaderValue Constant;
    ShaderToken Token;
};

class CNodeAssembly : public CNode {
public:
    CNodeAssembly();
    CNodeAssembly(const ShaderToken *token, ID3DXBuffer *code);
    virtual ~CNodeAssembly();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    ShaderToken Token;
    ID3DXBuffer *Code;
};

class CNodeState : public CNode {
public:
    CNodeState();
    CNodeState(CNode *name, CNode *index, CNode *setting);
    virtual ~CNodeState();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    CNode *Name;
    CNode *Index;
    CNode *Setting;
};

class CNodeSemantic : public CNode {
public:
    CNodeSemantic();
    CNodeSemantic(CNode *target, CNode *name);
    virtual ~CNodeSemantic();
    virtual int IsEqual(CNode *node);
    virtual CNode *Copy();
    virtual void Print();

    CNode *Target;
    CNode *Name;
};

#endif // CAMPAIGN_LIB_D3DX_SHADER_NODES_H
