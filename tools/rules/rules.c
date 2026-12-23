/* rules.c -- the project's code-rule checker (the `rules` command in AGENTS.md)
 *
 * Reads the unit manifests and the C and C++ sources they name, tests each source
 * against the rules in docs/code-rules/rules.md, and reports two numbers per
 * executable: bytes matched, and bytes matched under the rules. A unit whose bytes
 * match but whose source breaks a [match] rule is MATCH-PENDING.
 *
 * A finding belongs to the declaration or function it sits in. A unit's function is
 * charged with its own findings and with those of everything it names: the types,
 * globals, macros and inline helpers its source refers to, followed transitively.
 *
 * Build:  cc -std=c99 -O2 -Wall -Wextra -o rules tools/rules/rules.c
 * Usage:  rules [--root DIR] [--findings] [--units FILE] [--explain UNIT]
 *               [--json FILE] [--check] [--markdown] [--helpers]
 */

#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_MSC_VER)
#include <io.h>
#else
#include <dirent.h>
#endif

/*
===============================================================================

RULE TABLE

===============================================================================
*/

/* [match] rules block a match; the others are advisory and never change a count. */
enum {
	RULE_R1, RULE_R2, RULE_R4, RULE_R13, RULE_R17, RULE_R18,
	NUM_MATCH_RULES,
	RULE_R4_REVIEW = NUM_MATCH_RULES, RULE_R7, RULE_R12, RULE_R22, RULE_R25, RULE_R27,
	RULE_R33, RULE_R35, RULE_R37,
	NUM_RULES
};

static const char *const ruleNames[NUM_RULES] = {
	"R1", "R2", "R4", "R13", "R17", "R18",
	"R4", "R7", "R12", "R22", "R25", "R27", "R33", "R35", "R37"
};

/* Placeholder spellings reported as open naming work (R7). AGENTS.md lists them. */
static const char *const placeholderPrefixes[] = {
	"FUN_", "DAT_", "sub_", "unk_", "local_", "param_", "field_0x", "uStack", "iVar",
	"m_Unk", "UnkType_", "VirtualSlot", "virtual_slot", NULL
};

/* Numbered generic names: the word, then digits only. */
static const char *const numberedGenerics[] = {
	"temp", "tmp", "ptr", "result", "value", "var", "arg", "local", "v", "t", NULL
};

/* Filler members that stand for an unknown range without naming its offset (R27). */
static const char *const fillerWords[] = {
	"gap", "unknown", "unused", "reserved", "filler", "skip", "before", "after",
	"align", "alignment", NULL
};

/* Byte types whose pointer casts carry offset arithmetic (R4). */
static const char *const byteTypes[] = {
	"char", "BYTE", "byte", "u8", "uint8", "uint8_t", "uchar", "Uint8", NULL
};

/* Tokens the profile's compilers reject (R22). */
static const char *const dialectTokens[] = {
	"__attribute__", "regparm", "nullptr", "constexpr", "static_assert", "_Static_assert",
	"alignas", "noexcept", "decltype", NULL
};

/* Inline-assembly tokens of the dialect (R18). */
static const char *const asmTokens[] = {
	"__asm", "_asm", "__emit", "_emit", "naked", "INCLUDE_ASM", NULL
};

/* The only ones an original helper may hold: instructions in a block, not emitted bytes. */
static const char *const asmBlockTokens[] = {
	"__asm", "_asm", NULL
};

/* The original assembly helpers of an edition, below its folder (R18). */
#define ASM_HELPER_LIST "config/asm_helpers.tsv"

/*
===============================================================================

MEMORY AND STRINGS

===============================================================================
*/

/* Prints a message and stops: every error here is a broken input or a bug. */
static void Fatal( const char *format, ... ) {
	va_list args;

	va_start( args, format );
	fprintf( stderr, "rules: " );
	vfprintf( stderr, format, args );
	fprintf( stderr, "\n" );
	va_end( args );
	exit( 2 );
}

/* Allocates zeroed memory or stops. Nothing is freed: the run is short. */
static void *Alloc( size_t size ) {
	void *memory = calloc( 1, size ? size : 1 );

	if ( !memory ) {
		Fatal( "out of memory" );
	}
	return memory;
}

/* Grows an array to hold at least `need` elements of `size` bytes. */
static void *Grow( void *memory, int *capacity, int need, size_t size ) {
	int old = *capacity;

	if ( need <= old ) {
		return memory;
	}
	*capacity = old ? old * 2 : 64;
	if ( *capacity < need ) {
		*capacity = need;
	}
	memory = realloc( memory, (size_t)*capacity * size );
	if ( !memory ) {
		Fatal( "out of memory" );
	}
	memset( (char *)memory + (size_t)old * size, 0, (size_t)( *capacity - old ) * size );
	return memory;
}

/* Copies `length` bytes into a new terminated string. */
static char *CopyString( const char *text, int length ) {
	char *copy = Alloc( (size_t)length + 1 );

	memcpy( copy, text, (size_t)length );
	return copy;
}

/* Formats into a new string. */
static char *Format( const char *format, ... ) {
	char buffer[2048];
	va_list args;

	va_start( args, format );
	vsnprintf( buffer, sizeof( buffer ), format, args );
	va_end( args );
	return CopyString( buffer, (int)strlen( buffer ) );
}

/* Reads a whole file; returns NULL when it cannot be opened. */
static char *ReadFile( const char *path, int *length ) {
	FILE *file = fopen( path, "rb" );
	char *data;
	long size;

	if ( !file ) {
		return NULL;
	}
	fseek( file, 0, SEEK_END );
	size = ftell( file );
	fseek( file, 0, SEEK_SET );
	data = Alloc( (size_t)size + 1 );
	if ( size && fread( data, 1, (size_t)size, file ) != (size_t)size ) {
		Fatal( "cannot read %s", path );
	}
	fclose( file );
	*length = (int)size;
	return data;
}

/* True when `text` ends with `suffix`. */
static int EndsWith( const char *text, const char *suffix ) {
	size_t length = strlen( text );
	size_t tail = strlen( suffix );

	return length >= tail && !strcmp( text + length - tail, suffix );
}

/* True when `word` is one of a NULL-terminated list. */
static int InList( const char *word, const char *const *list ) {
	int i;

	for ( i = 0; list[i]; i++ ) {
		if ( !strcmp( word, list[i] ) ) {
			return 1;
		}
	}
	return 0;
}

/*
===============================================================================

SYMBOL TABLE

Identifier and punctuator spellings are interned, so tokens compare as integers.

===============================================================================
*/

static char **symbolText;
static int *symbolNext;
static int *symbolFirstNode;		/* head of the list of nodes with this name */
static int numSymbols, symbolCapacity, firstNodeCapacity;
static int symbolBuckets[1 << 16];

/* Interns a spelling and returns its index. Index 0 is never used. */
static int Intern( const char *text, int length ) {
	unsigned hash = 2166136261u;
	int i, symbol;

	for ( i = 0; i < length; i++ ) {
		hash = ( hash ^ (unsigned char)text[i] ) * 16777619u;
	}
	hash &= 0xffff;
	for ( symbol = symbolBuckets[hash]; symbol; symbol = symbolNext[symbol] ) {
		if ( (int)strlen( symbolText[symbol] ) == length && !memcmp( symbolText[symbol], text, (size_t)length ) ) {
			return symbol;
		}
	}
	if ( !numSymbols ) {
		numSymbols = 1;
	}
	i = symbolCapacity;
	symbolText = Grow( symbolText, &i, numSymbols + 1, sizeof( *symbolText ) );
	symbolNext = Grow( symbolNext, &symbolCapacity, numSymbols + 1, sizeof( *symbolNext ) );
	symbolFirstNode = Grow( symbolFirstNode, &firstNodeCapacity, numSymbols + 1, sizeof( *symbolFirstNode ) );
	symbol = numSymbols++;
	symbolText[symbol] = CopyString( text, length );
	symbolNext[symbol] = symbolBuckets[hash];
	symbolBuckets[hash] = symbol;
	symbolFirstNode[symbol] = -1;
	return symbol;
}

static int InternString( const char *text ) {
	return Intern( text, (int)strlen( text ) );
}

/* Keyword and punctuator symbols the parser tests by value. */
static int sLParen, sRParen, sLBrace, sRBrace, sLBracket, sRBracket, sSemi, sComma, sStar,
	sAssign, sColon, sScope, sTilde, sPlus, sMinus, sNot, sArrow, sAmp, sPaste, sLess, sGreater,
	sStruct, sClass, sUnion, sEnum, sTypedef, sExtern, sStatic, sInline, sInline2, sForceInline,
	sVolatile, sConst, sVirtual, sIf, sElse, sFor, sWhile, sDo, sThis, sOperator, sDeclspec,
	sAttribute, sFastcall, sNamespace, sUnsigned, sSigned, sVoid, sReturn, sRegister, sPublic,
	sPrivate, sProtected, sFriend, sTemplate, sSwitch, sCase, sDefault, sGoto, sSizeof, sShiftRight, sUsing,
	sMscVer, sWin32, sIx86, sCplusplus, sNoInline, sProgramSelector;

static void InternKeywords( void ) {
	sLParen = InternString( "(" );		sRParen = InternString( ")" );
	sLBrace = InternString( "{" );		sRBrace = InternString( "}" );
	sLBracket = InternString( "[" );	sRBracket = InternString( "]" );
	sSemi = InternString( ";" );		sComma = InternString( "," );
	sStar = InternString( "*" );		sAssign = InternString( "=" );
	sColon = InternString( ":" );		sScope = InternString( "::" );
	sTilde = InternString( "~" );		sPlus = InternString( "+" );
	sMinus = InternString( "-" );		sNot = InternString( "!" );
	sArrow = InternString( "->" );		sAmp = InternString( "&" );
	sPaste = InternString( "##" );		sLess = InternString( "<" );
	sGreater = InternString( ">" );
	sStruct = InternString( "struct" );	sClass = InternString( "class" );
	sUnion = InternString( "union" );	sEnum = InternString( "enum" );
	sTypedef = InternString( "typedef" );	sExtern = InternString( "extern" );
	sStatic = InternString( "static" );	sInline = InternString( "inline" );
	sInline2 = InternString( "__inline" );	sForceInline = InternString( "__forceinline" );
	sVolatile = InternString( "volatile" );	sConst = InternString( "const" );
	sVirtual = InternString( "virtual" );	sIf = InternString( "if" );
	sElse = InternString( "else" );		sFor = InternString( "for" );
	sWhile = InternString( "while" );	sDo = InternString( "do" );
	sThis = InternString( "this" );		sOperator = InternString( "operator" );
	sDeclspec = InternString( "__declspec" );	sAttribute = InternString( "__attribute__" );
	sFastcall = InternString( "__fastcall" );	sNamespace = InternString( "namespace" );
	sUnsigned = InternString( "unsigned" );	sSigned = InternString( "signed" );
	sVoid = InternString( "void" );		sReturn = InternString( "return" );
	sRegister = InternString( "register" );	sPublic = InternString( "public" );
	sPrivate = InternString( "private" );	sProtected = InternString( "protected" );
	sFriend = InternString( "friend" );	sTemplate = InternString( "template" );
	sSwitch = InternString( "switch" );	sCase = InternString( "case" );
	sDefault = InternString( "default" );	sGoto = InternString( "goto" );
	sSizeof = InternString( "sizeof" );	sShiftRight = InternString( ">>" );
	sUsing = InternString( "using" );		sCplusplus = InternString( "__cplusplus" );
	sMscVer = InternString( "_MSC_VER" );	sWin32 = InternString( "_WIN32" );
	sIx86 = InternString( "_M_IX86" );	sNoInline = InternString( "noinline" );
	/* the one macro that says which program is compiled: AGENTS.md, "Rule changes" */
	sProgramSelector = InternString( "SCCT_VERSUS" );
}

/*
===============================================================================

SOURCE MODEL

===============================================================================
*/

typedef enum { T_ID, T_NUM, T_STR, T_PUNCT } tokenKind_t;

typedef struct {
	int kind;		/* tokenKind_t */
	int symbol;		/* interned spelling */
	int line;
	int condition;		/* +symbol inside #ifdef symbol, -symbol where it is not defined, 0 otherwise */
} token_t;

/* Flags a comment leaves on the lines it covers. */
#define LF_COMMENT			0x01	/* a comment ends on this line */
#define LF_VOLATILE_NOTE	0x02	/* "volatile:" evidence note */
#define LF_EXCEPTION		0x04	/* RULE-EXCEPTION */
#define LF_QUIRK			0x08	/* BUG:, NOTE: or R36 */
#define LF_PROBE			0x10	/* marked as a probe */
#define LF_SDK_NOTE			0x20	/* names the SDK or file format */
#define LF_CODE				0x40	/* a code token sits on this line */
#define LF_DIRECTIVE		0x80	/* a #pragma or a conditional: a comment above it is about what follows */

typedef struct {
	int name;				/* symbol */
	int numParams;
	int params[16];			/* symbols */
	int begin, end;			/* range in the file's macro tokens */
	int line;
	int node;
} macro_t;

/* A conditional directive that sits between two code tokens. */
enum { BRANCH_IF, BRANCH_ELSE, BRANCH_ENDIF };

typedef struct {
	int kind;
	int token;				/* the first code token behind the directive */
	int line;
} branch_t;

/* An #if with everything up to its #endif. Whether a line in it is compiled can depend on each
   name that one of its conditions spells. */
typedef struct {
	int *names;				/* symbols of the #if and #elif lines */
	int numNames, nameCapacity;
	int line;
	int tokenBegin, tokenEnd;
	int macroBegin, macroEnd;		/* the #defines in it */
	int includeBegin, includeEnd;	/* the #includes in it */
} region_t;

/* A function that a file's text declares or defines, for the switches a source sets (R17). */
typedef struct {
	int begin, end;			/* code tokens; a `template <...>` in front is left out */
	int bodyOpen, bodyClose;	/* the braces of its body, or -1 */
	int isWritten;			/* a constructor, destructor or assignment the compiler writes when undeclared,
							   or an explicit specialisation */
	int *owners;			/* the names a use of the function shows: its class, or its own; none: unknown */
	int numOwners, ownerCapacity;
	const char *name;
} declared_t;

/* A macro one source sets that changes which function bodies a header gives it. */
typedef struct {
	int symbol;
	int finding;			/* index into `findings` */
	int isCommandLine;		/* set by /D: it counts for the units that have the option */
	int isAnyUnit;			/* a function whose uses cannot be told: every unit of the source */
	int *owners;			/* a unit that names one of these is charged */
	int numOwners, ownerCapacity;
	int numFunctions;
	const char *first;		/* the first of the functions, for the message */
} switch_t;

typedef struct {
	char *path;				/* edition-relative, forward slashes: "src/unit.c" */
	int isHeader;
	token_t *tokens;		/* code outside macro definitions */
	int *mates;				/* matching bracket for each code token, or -1 */
	int *alternates;		/* for a bracket one branch opens, the one the other branch opens instead, or 0 */
	branch_t *branches;		/* the #if, #else and #endif lines among the code tokens */
	int numBranches, branchCapacity;
	token_t *deadNames;		/* the names under "#if 0": a local used only there is not unused */
	int numDeadNames, deadNameCapacity;
	int numTokens, tokenCapacity, mateCapacity;
	token_t *macroTokens;	/* replacement lists of every #define */
	int *macroMates;
	int numMacroTokens, macroTokenCapacity;
	macro_t *macros;
	int numMacros, macroCapacity;
	int *includes;			/* file indices */
	int *includeAt;			/* for each include, the code token it stands in front of */
	int *includeLines;
	int numIncludes, includeCapacity, includeAtCapacity, includeLineCapacity;
	region_t *regions;		/* every conditional, outer ones first */
	int numRegions, regionCapacity;
	token_t *undefs;		/* the names of the #undef lines */
	int numUndefs, undefCapacity;
	declared_t *declared;	/* the functions of the text, once ListDeclared has run */
	int numDeclared, declaredCapacity, isDeclaredListed;
	switch_t *switches;		/* sources: the switches the file sets for the headers it includes */
	int numSwitches, switchCapacity;
	int *markedDefines;		/* sources: the findings of its #defines marked as a fakematch */
	int numMarkedDefines, markedDefineCapacity;
	int fragment;			/* only ever included inside a class (1) or a function body (2) */
	unsigned char *lineFlags;
	int numLines;
	unsigned char *reach;	/* reach[f]: this file sees file f through its includes */
	unsigned targets;		/* bit per executable whose units compile this file */
	int condition;			/* while lexing: the build conditional the next token sits in */
	int scope;				/* current namespace while parsing declarations */
} file_t;

typedef enum {
	N_TYPE,			/* struct, class, union or enum with a body, or a typedef */
	N_FORWARD,		/* "struct name;" */
	N_GLOBAL,
	N_FUNCTION,
	N_PROTOTYPE,
	N_MACRO,
	N_FRAGMENT		/* a file included inside a class or a function body, named by its path */
} nodeKind_t;

#define NF_STATIC		0x01
#define NF_INLINE		0x02
#define NF_EXTERN		0x04
#define NF_IN_MACRO		0x08	/* its tokens are macro tokens */
#define NF_GENERATED	0x10	/* a function a macro invocation defines */

typedef struct {
	int kind;				/* nodeKind_t */
	int name;				/* symbol */
	int file;
	int scope;				/* enclosing namespace, 0 for global scope */
	int qualifier;			/* first token of an out-of-line type definition's qualifier */
	int line;
	int begin, end;			/* token range, in code or macro tokens (NF_IN_MACRO) */
	int flags;
	int keyword;			/* struct, class, union or enum symbol, for types */
	unsigned specialHash;	/* the arguments a template specialisation is for, or 0 */
	unsigned bodyHash;		/* types and globals: hash of the declaration's spelling */
	int hashBegin, hashEnd;	/* the tokens that spelling covers */
	int skipBegin, skipEnd;	/* ... except the declarators before this one: "typedef int BOOL, INT;" */
	int nameToken;			/* the declared name of a variable, not part of its type */
	int typeKeyword;		/* 1 for "class T *name", 2 for "struct T *name", 0 for "T *name" */
	unsigned fragmentHash;	/* the members it includes from other files */
	int conditional;		/* the macro whose #ifdef divides the declaration, or 0 */
	unsigned variantHash[2];	/* its spelling where that macro is not defined, and where it is */
	unsigned variantTargets[2];	/* the executables that compile each of the two */
	unsigned matchMask;		/* [match] rules this node itself breaks */
	unsigned r1Targets;		/* executables in which another declaration conflicts with this type */
	unsigned r2Targets;		/* the same, for a global */
	int asmBlocks;			/* functions: `__asm` tokens */
	int asmOther;			/* ... and assembly tokens no original helper has */
	unsigned asmHelperTargets;	/* executables for which the list names it as an original helper (R18) */
	int nextSameName;
	int stamp;				/* closure visit marker */
	int numParams;			/* functions: the length of the parameter list, or -1 */
	int *refs;				/* names a macro invocation builds by pasting, and included fragments */
	int numRefs, refCapacity;
} node_t;

typedef struct {
	int file;
	int line;
	int rule;
	int node;				/* owning node, or -1 for a file-level finding */
	char *message;
} finding_t;

static file_t *files;
static int numFiles, fileCapacity;
static node_t *nodes;
static int numNodes, nodeCapacity;
static finding_t *findings;
static int numFindings, findingCapacity;
static int currentEditionFirstFile;	/* files of other editions are never visible */

typedef struct {
	int parent;
	int name;
	const char *qualified;
	int internal;
} namespace_t;

static namespace_t *namespaces;
static int numNamespaces, namespaceCapacity;

/* Namespace blocks can be reopened in any file. A nested name belongs to its parent. */
static int FindNamespace( int parent, int name ) {
	int i;

	for ( i = 1; i <= numNamespaces; i++ ) {
		if ( namespaces[i].parent == parent && namespaces[i].name == name ) {
			return i;
		}
	}
	return -1;
}

static int EnterNamespace( int parent, int name ) {
	int scope = FindNamespace( parent, name );

	if ( scope < 0 ) {
		const char *part = name ? symbolText[name] : "(anonymous)";

		scope = ++numNamespaces;
		namespaces = Grow( namespaces, &namespaceCapacity, scope + 1, sizeof( *namespaces ) );
		namespaces[scope].parent = parent;
		namespaces[scope].name = name;
		namespaces[scope].qualified = parent ? Format( "%s::%s", namespaces[parent].qualified, part ) : part;
		namespaces[scope].internal = !name || ( parent && namespaces[parent].internal );
	}
	return scope;
}

/* Resolve the namespace qualifier before a type name, including a leading "::". */
static int QualifiedNamespace( const token_t *tokens, int first, int name, int scope ) {
	if ( first < name && tokens[first].symbol == sScope ) {
		scope = 0;
		first++;
	}
	do {
		int i, path = scope;

		for ( i = first; i < name && path >= 0; i += 2 ) {
			path = FindNamespace( path, tokens[i].symbol );
		}
		if ( path >= 0 ) {
			return path;
		}
		scope = scope ? namespaces[scope].parent : -1;
	} while ( scope >= 0 );
	return -1;
}

/* Records a finding against a node (or the file, when node is -1). */
static void Report( int file, int line, int rule, int node, const char *message ) {
	finding_t *finding;

	/* A recorded exception excuses a style rule, never a [match] rule. */
	if ( rule >= NUM_MATCH_RULES && line >= 1 && line <= files[file].numLines
		&& ( ( files[file].lineFlags[line] | files[file].lineFlags[line - 1] ) & LF_EXCEPTION ) ) {
		return;
	}
	findings = Grow( findings, &findingCapacity, numFindings + 1, sizeof( *findings ) );
	finding = &findings[numFindings++];
	finding->file = file;
	finding->line = line;
	finding->rule = rule;
	finding->node = node;
	finding->message = CopyString( message, (int)strlen( message ) );
	if ( node >= 0 && rule < NUM_MATCH_RULES ) {
		nodes[node].matchMask |= 1u << rule;
	}
}

/* Adds a node and links it under its name. */
static int AddNode( int kind, int name, int file, int line, int begin, int end, int flags ) {
	node_t *node;

	nodes = Grow( nodes, &nodeCapacity, numNodes + 1, sizeof( *nodes ) );
	node = &nodes[numNodes];
	node->kind = kind;
	node->name = name;
	node->file = file;
	node->scope = files[file].scope;
	node->line = line;
	node->begin = begin;
	node->end = end;
	node->flags = flags;
	node->nextSameName = symbolFirstNode[name];
	symbolFirstNode[name] = numNodes;
	return numNodes++;
}

/* Records a name a node refers to that is not one of its own tokens. */
static void AddRef( int node, int name ) {
	nodes[node].refs = Grow( nodes[node].refs, &nodes[node].refCapacity, nodes[node].numRefs + 1, sizeof( int ) );
	nodes[node].refs[nodes[node].numRefs++] = name;
}

/*
===============================================================================

LEXER

===============================================================================
*/

static const char *const punctuators[] = {
	"...", "<<=", ">>=", "->*", "::", "->", "++", "--", "<<", ">>", "<=", ">=", "==", "!=",
	"&&", "||", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "##", NULL
};

/* Appends a token to the code or macro stream. */
static void PushToken( file_t *file, int toMacro, int kind, const char *text, int length, int line ) {
	token_t *token;

	if ( toMacro ) {
		file->macroTokens = Grow( file->macroTokens, &file->macroTokenCapacity, file->numMacroTokens + 1,
			sizeof( token_t ) );
		token = &file->macroTokens[file->numMacroTokens++];
	} else {
		file->tokens = Grow( file->tokens, &file->tokenCapacity, file->numTokens + 1, sizeof( token_t ) );
		token = &file->tokens[file->numTokens++];
	}
	token->kind = kind;
	token->symbol = Intern( text, length );
	token->line = line;
	token->condition = file->condition;
	file->lineFlags[line] |= LF_CODE;
}

/* Notes where a conditional branch opens, changes or ends among the code tokens. */
static void PushBranch( file_t *file, int kind, int line ) {
	file->branches = Grow( file->branches, &file->branchCapacity, file->numBranches + 1, sizeof( branch_t ) );
	file->branches[file->numBranches].kind = kind;
	file->branches[file->numBranches].line = line;
	file->lineFlags[line] |= kind == BRANCH_IF ? LF_DIRECTIVE : 0;
	file->branches[file->numBranches++].token = file->numTokens;
}

/* Marks the lines a comment covers with what the comment says. */
static void NoteComment( file_t *file, const char *text, int length, int firstLine, int lastLine ) {
	char *copy = CopyString( text, length );
	int flags = 0;
	int line;

	if ( strstr( copy, "volatile:" ) ) {
		flags |= LF_VOLATILE_NOTE;
	}
	if ( strstr( copy, "RULE-EXCEPTION" ) ) {
		flags |= LF_EXCEPTION;
	}
	if ( strstr( copy, "BUG:" ) || strstr( copy, "NOTE:" ) || strstr( copy, "R36" ) ) {
		flags |= LF_QUIRK;
	}
	if ( strstr( copy, "PROBE" ) || strstr( copy, "probe:" ) || strstr( copy, "FAKEMATCH" ) ) {
		flags |= LF_PROBE;
	}
	if ( strstr( copy, "SDK" ) || strstr( copy, "file format" ) ) {
		flags |= LF_SDK_NOTE;
	}
	for ( line = firstLine; line <= lastLine; line++ ) {
		file->lineFlags[line] |= (unsigned char)flags;
	}
	file->lineFlags[lastLine] |= LF_COMMENT;
	free( copy );
}

static int FindFile( const char *path );
static int LoadFile( const char *editionDir, const char *path );

/* Takes every "folder/.." out of a path, so that one file has one name. */
static void CollapseParents( char *path ) {
	char *up, *folder;

	while ( ( up = strstr( path, "/../" ) ) != NULL ) {
		for ( folder = up; folder > path && folder[-1] != '/'; ) {
			folder--;
		}
		memmove( folder, up + 4, strlen( up + 4 ) + 1 );
	}
}

/* Resolves `name` beside the including file and records the include edge. */
static void AddInclude( const char *editionDir, int fileIndex, const char *name, int length, int line ) {
	char path[1024];
	const char *slash = strrchr( files[fileIndex].path, '/' );
	int dirLength = slash ? (int)( slash - files[fileIndex].path ) + 1 : 0;
	int target;
	file_t *file;

	if ( dirLength + length >= (int)sizeof( path ) ) {
		return;
	}
	memcpy( path, files[fileIndex].path, (size_t)dirLength );
	memcpy( path + dirLength, name, (size_t)length );
	path[dirLength + length] = 0;
	CollapseParents( path );
	target = LoadFile( editionDir, path );
	if ( target < 0 ) {
		return;		/* a quoted name the project lacks: the compiler finds it through INCLUDE */
	}
	file = &files[fileIndex];
	file->includes = Grow( file->includes, &file->includeCapacity, file->numIncludes + 1, sizeof( int ) );
	file->includeAt = Grow( file->includeAt, &file->includeAtCapacity, file->numIncludes + 1, sizeof( int ) );
	file->includeLines = Grow( file->includeLines, &file->includeLineCapacity, file->numIncludes + 1, sizeof( int ) );
	file->includeAt[file->numIncludes] = file->numTokens;
	file->includeLines[file->numIncludes] = line;
	file->includes[file->numIncludes++] = target;
}

/* True when "#ifndef NAME" is followed at once by "#define NAME": an include guard. */
static int IsIncludeGuard( const char *p, const char *end, const char *name, int length ) {
	while ( p < end && *p != '\n' ) {
		p++;
	}
	while ( p < end && isspace( (unsigned char)*p ) ) {
		p++;
	}
	if ( p >= end || *p != '#' ) {
		return 0;
	}
	p++;
	while ( p < end && ( *p == ' ' || *p == '\t' ) ) {
		p++;
	}
	if ( end - p < 6 || memcmp( p, "define", 6 ) ) {
		return 0;
	}
	p += 6;
	while ( p < end && ( *p == ' ' || *p == '\t' ) ) {
		p++;
	}
	return end - p > length && !memcmp( p, name, (size_t)length ) && !isalnum( (unsigned char)p[length] ) && p[length] != '_';
}

/* Skips what may stand between the words of a directive: blanks, comments, continued lines. */
static const char *SkipDirectiveBlanks( const char *p, const char *end, int *line ) {
	while ( p < end ) {
		if ( *p == ' ' || *p == '\t' ) {
			p++;
		} else if ( *p == '\\' && p + 1 < end && ( p[1] == '\n' || ( p[1] == '\r' && p + 2 < end && p[2] == '\n' ) ) ) {
			p += p[1] == '\n' ? 2 : 3;
			( *line )++;
		} else if ( *p == '/' && p + 1 < end && p[1] == '*' ) {
			for ( p += 2; p < end && !( *p == '*' && p + 1 < end && p[1] == '/' ); p++ ) {
				*line += *p == '\n';
			}
			p = p < end ? p + 2 : end;
		} else {
			break;
		}
	}
	return p;
}

/* Adds the names that the condition at `p` spells, up to the end of its line, to a region. */
static void AddConditionNames( region_t *region, const char *p, const char *end ) {
	int line = 0;

	for ( p = SkipDirectiveBlanks( p, end, &line ); p < end && *p != '\n'; p = SkipDirectiveBlanks( p, end, &line ) ) {
		const char *start = p;

		if ( *p == '/' && p + 1 < end && p[1] == '/' ) {
			return;
		}
		while ( p < end && ( isalnum( (unsigned char)*p ) || *p == '_' || *p == '$' ) ) {
			p++;
		}
		if ( p == start ) {
			p++;
		} else if ( !isdigit( (unsigned char)*start ) && !( p - start == 7 && !memcmp( start, "defined", 7 ) ) ) {
			region->names = Grow( region->names, &region->nameCapacity, region->numNames + 1, sizeof( int ) );
			region->names[region->numNames++] = Intern( start, (int)( p - start ) );
		}
	}
}

/* Follows the #if ... #endif regions. `open` holds the regions still open. */
static void NoteRegion( file_t *file, int *open, int *numOpen, const char *word, int length, const char *p,
	const char *end, int line ) {
	region_t *region;

	if ( length >= 2 && !memcmp( word, "if", 2 ) ) {
		file->regions = Grow( file->regions, &file->regionCapacity, file->numRegions + 1, sizeof( region_t ) );
		region = &file->regions[file->numRegions];
		region->line = line;
		region->tokenBegin = file->numTokens;
		region->macroBegin = file->numMacros;
		region->includeBegin = file->numIncludes;
		region->tokenEnd = -1;		/* until its #endif */
		AddConditionNames( region, p, end );
		if ( *numOpen < 64 ) {
			open[*numOpen] = file->numRegions;
		}
		( *numOpen )++;
		file->numRegions++;
	} else if ( length == 4 && !memcmp( word, "elif", 4 ) && *numOpen && *numOpen <= 64 ) {
		AddConditionNames( &file->regions[open[*numOpen - 1]], p, end );
	} else if ( length == 5 && !memcmp( word, "endif", 5 ) && *numOpen ) {
		if ( --( *numOpen ) < 64 ) {
			region = &file->regions[open[*numOpen]];
			region->tokenEnd = file->numTokens;
			region->macroEnd = file->numMacros;
			region->includeEnd = file->numIncludes;
		}
	}
}

/* Splits a file into code tokens, macro replacement lists and line notes. */
static void LexFile( const char *editionDir, int fileIndex, const char *text, int length ) {
	file_t *file = &files[fileIndex];
	const char *p = text;
	const char *end = text + length;
	int line = 1;
	int lineStart = 1;		/* only blanks since the last newline */
	int inDefine = 0;		/* tokens go to the macro stream until the line ends */
	int conditions[64];		/* open #if blocks: +symbol, -symbol, or 0 when not a plain #ifdef */
	int dead[64];			/* ... 1 while no build compiles the branch, -1 where #else will be dead */
	int numDead = 0;
	int numConditions = 0;
	int openRegions[64];
	int numOpenRegions = 0;
	int i;

	for ( i = 0; i < length; i++ ) {
		if ( text[i] == '\n' ) {
			file->numLines++;
		}
	}
	file->numLines += 2;
	file->lineFlags = Alloc( (size_t)file->numLines + 2 );

	while ( p < end ) {
		char c = *p;

		if ( numDead && c != '\n' && !( c == '#' && lineStart ) ) {
			/* text under "#if 0" is not source: only its lines and comments are followed */
			if ( c == '/' && p + 1 < end && p[1] == '*' ) {
				for ( p += 2; p < end && !( p[0] == '*' && p + 1 < end && p[1] == '/' ); p++ ) {
					line += *p == '\n';
				}
				p = p < end ? p + 2 : end;
			} else if ( c == '/' && p + 1 < end && p[1] == '/' ) {
				while ( p < end && *p != '\n' ) {
					p++;
				}
			} else if ( c == '"' ) {
				/* a string may hold what looks like a comment */
				for ( p++; p < end && *p != '"' && *p != '\n'; p++ ) {
					p += *p == '\\' && p + 1 < end && p[1] != '\n' && p[1] != '\r';
				}
				p += p < end && *p == '"';
				lineStart = 0;
			} else if ( isalpha( (unsigned char)c ) || c == '_' ) {
				const char *start = p;

				while ( p < end && ( isalnum( (unsigned char)*p ) || *p == '_' ) ) {
					p++;
				}
				file->deadNames = Grow( file->deadNames, &file->deadNameCapacity, file->numDeadNames + 1, sizeof( token_t ) );
				file->deadNames[file->numDeadNames].symbol = Intern( start, (int)( p - start ) );
				file->deadNames[file->numDeadNames++].line = line;
				lineStart = 0;
			} else {
				if ( !isspace( (unsigned char)c ) ) {
					lineStart = 0;
				}
				p++;
			}
			continue;
		}
		if ( c == '\\' && p + 1 < end && ( p[1] == '\n' || ( p[1] == '\r' && p + 2 < end && p[2] == '\n' ) ) ) {
			p += p[1] == '\n' ? 2 : 3;		/* line continuation */
			line++;
			continue;
		}
		if ( c == '\n' ) {
			if ( inDefine ) {
				file->macros[file->numMacros - 1].end = file->numMacroTokens;
				inDefine = 0;
			}
			line++;
			lineStart = 1;
			p++;
			continue;
		}
		if ( c == ' ' || c == '\t' || c == '\r' || c == '\f' || c == '\v' ) {
			p++;
			continue;
		}
		if ( c == '/' && p + 1 < end && p[1] == '/' ) {
			const char *start = p;

			while ( p < end && *p != '\n' ) {
				p++;
			}
			NoteComment( file, start, (int)( p - start ), line, line );
			continue;
		}
		if ( c == '/' && p + 1 < end && p[1] == '*' ) {
			const char *start = p;
			int firstLine = line;

			p += 2;
			while ( p + 1 < end && !( p[0] == '*' && p[1] == '/' ) ) {
				if ( *p == '\n' ) {
					line++;
				}
				p++;
			}
			p = p + 2 <= end ? p + 2 : end;
			NoteComment( file, start, (int)( p - start ), firstLine, line );
			continue;
		}
		if ( c == '#' && lineStart && !inDefine ) {
			const char *word;
			int wordLength;

			p = SkipDirectiveBlanks( p + 1, end, &line );
			word = p;
			while ( p < end && isalpha( (unsigned char)*p ) ) {
				p++;
			}
			wordLength = (int)( p - word );
			lineStart = 0;
			NoteRegion( file, openRegions, &numOpenRegions, word, wordLength, p, end, line );
			if ( !numDead && wordLength == 6 && !memcmp( word, "define", 6 ) ) {
				macro_t *macro;
				const char *name;

				name = p = SkipDirectiveBlanks( p, end, &line );
				while ( p < end && ( isalnum( (unsigned char)*p ) || *p == '_' ) ) {
					p++;
				}
				file->macros = Grow( file->macros, &file->macroCapacity, file->numMacros + 1, sizeof( macro_t ) );
				macro = &file->macros[file->numMacros++];
				macro->name = Intern( name, (int)( p - name ) );
				macro->line = line;
				macro->numParams = -1;		/* object-like */
				macro->node = -1;
				if ( p < end && *p == '(' ) {
					macro->numParams = 0;
					p++;
					while ( p < end && *p != ')' && *p != '\n' ) {
						if ( isalpha( (unsigned char)*p ) || *p == '_' ) {
							const char *param = p;

							while ( p < end && ( isalnum( (unsigned char)*p ) || *p == '_' ) ) {
								p++;
							}
							if ( macro->numParams < 16 ) {
								macro->params[macro->numParams++] = Intern( param, (int)( p - param ) );
							}
						} else {
							p++;
						}
					}
					if ( p < end && *p == ')' ) {
						p++;
					}
				}
				macro->begin = macro->end = file->numMacroTokens;
				inDefine = 1;
				continue;
			}
			if ( wordLength == 6 && !memcmp( word, "pragma", 6 ) ) {
				file->lineFlags[line] |= LF_DIRECTIVE;
			}
			if ( !numDead && wordLength == 5 && !memcmp( word, "undef", 5 ) ) {
				const char *name = p = SkipDirectiveBlanks( p, end, &line );

				while ( p < end && ( isalnum( (unsigned char)*p ) || *p == '_' ) ) {
					p++;
				}
				file->undefs = Grow( file->undefs, &file->undefCapacity, file->numUndefs + 1, sizeof( token_t ) );
				file->undefs[file->numUndefs].symbol = Intern( name, (int)( p - name ) );
				file->undefs[file->numUndefs++].line = line;
			}
			if ( !numDead && wordLength == 7 && !memcmp( word, "include", 7 ) ) {
				p = SkipDirectiveBlanks( p, end, &line );
				/* Only a quoted include can name a project file. An angle-bracket include
				   (<vector>) is the toolchain's own header, which a unit with system_headers
				   compiles against; it is never read, so nothing in it becomes a finding. */
				if ( p < end && *p == '"' ) {
					const char *name = ++p;

					while ( p < end && *p != '"' && *p != '\n' ) {
						p++;
					}
					AddInclude( editionDir, fileIndex, name, (int)( p - name ), line );
					file = &files[fileIndex];		/* the file table may have moved */
				}
			} else if ( ( wordLength == 5 && !memcmp( word, "ifdef", 5 ) ) || ( wordLength == 6 && !memcmp( word, "ifndef", 6 ) ) ) {
				const char *name;
				int symbol;

				name = p = SkipDirectiveBlanks( p, end, &line );
				while ( p < end && ( isalnum( (unsigned char)*p ) || *p == '_' ) ) {
					p++;
				}
				symbol = p > name ? Intern( name, (int)( p - name ) ) : 0;
				if ( wordLength == 6 && symbol && IsIncludeGuard( p, end, name, (int)( p - name ) ) ) {
					symbol = 0;		/* an include guard is not a build variant */
				}
				if ( numConditions < 64 ) {
					dead[numConditions] = 0;
					conditions[numConditions++] = wordLength == 5 ? symbol : -symbol;
				}
				PushBranch( file, BRANCH_IF, line );
			} else if ( wordLength == 4 && !memcmp( word, "else", 4 ) ) {
				if ( numConditions ) {
					conditions[numConditions - 1] = -conditions[numConditions - 1];
					numDead -= dead[numConditions - 1] == 1;
					dead[numConditions - 1] = dead[numConditions - 1] == -1;
					numDead += dead[numConditions - 1];
				}
				PushBranch( file, BRANCH_ELSE, line );
			} else if ( wordLength == 4 && !memcmp( word, "elif", 4 ) ) {
				if ( numConditions ) {
					conditions[numConditions - 1] = 0;
					numDead -= dead[numConditions - 1] == 1;
					dead[numConditions - 1] = 0;
				}
				PushBranch( file, BRANCH_ELSE, line );
			} else if ( wordLength == 5 && !memcmp( word, "endif", 5 ) ) {
				if ( numConditions ) {
					numConditions--;
					numDead -= dead[numConditions] == 1;
				}
				PushBranch( file, BRANCH_ENDIF, line );
			} else if ( wordLength == 2 && !memcmp( word, "if", 2 ) ) {
				const char *q = p;
				int never, always;

				while ( q < end && ( *q == ' ' || *q == '\t' ) ) {
					q++;
				}
				never = q < end && *q == '0' && ( q + 1 == end || isspace( (unsigned char)q[1] ) );
				always = q < end && *q == '1' && ( q + 1 == end || isspace( (unsigned char)q[1] ) );
				if ( numConditions < 64 ) {
					dead[numConditions] = never - always;
					numDead += never;
					conditions[numConditions++] = 0;
				}
				PushBranch( file, BRANCH_IF, line );
			}
			if ( wordLength == 2 && !memcmp( word, "if", 2 ) ) {
				const char *q = p;

				while ( q < end && ( *q == ' ' || *q == '\t' ) ) {
					q++;
				}
				if ( q < end && *q == '0' && ( q + 1 == end || isspace( (unsigned char)q[1] ) ) ) {
					Report( fileIndex, line, RULE_R37, -1, "#if 0 block: no build compiles it" );
				}
			}
			/* tokens take the innermost plain #ifdef they sit in */
			file->condition = 0;
			for ( i = numConditions - 1; i >= 0 && !file->condition; i-- ) {
				file->condition = conditions[i];
			}
			/* the rest of any other directive is not code */
			while ( p < end && *p != '\n' ) {
				if ( *p == '\\' && p + 1 < end && ( p[1] == '\n' || p[1] == '\r' ) ) {
					p += p[1] == '\n' ? 1 : 2;
					line++;
				}
				p++;
			}
			continue;
		}
		lineStart = 0;
		if ( isalpha( (unsigned char)c ) || c == '_' || c == '$' ) {
			const char *start = p;

			while ( p < end && ( isalnum( (unsigned char)*p ) || *p == '_' || *p == '$' ) ) {
				p++;
			}
			PushToken( file, inDefine, T_ID, start, (int)( p - start ), line );
			continue;
		}
		if ( isdigit( (unsigned char)c ) || ( c == '.' && p + 1 < end && isdigit( (unsigned char)p[1] ) ) ) {
			const char *start = p;

			while ( p < end && ( isalnum( (unsigned char)*p ) || *p == '.' || *p == '_'
				|| ( ( *p == '+' || *p == '-' ) && ( p[-1] == 'e' || p[-1] == 'E' )
					&& !( start[0] == '0' && ( start[1] == 'x' || start[1] == 'X' ) ) ) ) ) {
				p++;
			}
			PushToken( file, inDefine, T_NUM, start, (int)( p - start ), line );
			continue;
		}
		if ( c == '"' || c == '\'' ) {
			const char *start = p++;

			while ( p < end && *p != c && *p != '\n' ) {
				if ( *p == '\\' && p + 1 < end ) {
					p++;
				}
				p++;
			}
			if ( p < end && *p == c ) {
				p++;
			}
			PushToken( file, inDefine, T_STR, start, (int)( p - start ), line );
			continue;
		}
		for ( i = 0; punctuators[i]; i++ ) {
			int size = (int)strlen( punctuators[i] );

			if ( p + size <= end && !memcmp( p, punctuators[i], (size_t)size ) ) {
				break;
			}
		}
		if ( punctuators[i] ) {
			PushToken( file, inDefine, T_PUNCT, p, (int)strlen( punctuators[i] ), line );
			p += strlen( punctuators[i] );
		} else {
			PushToken( file, inDefine, T_PUNCT, p, 1, line );
			p++;
		}
	}
	if ( inDefine ) {
		file->macros[file->numMacros - 1].end = file->numMacroTokens;
	}
	for ( i = 0; i < file->numRegions; i++ ) {
		if ( file->regions[i].tokenEnd < 0 ) {
			file->regions[i].tokenEnd = file->numTokens;		/* no #endif */
			file->regions[i].macroEnd = file->numMacros;
			file->regions[i].includeEnd = file->numIncludes;
		}
	}
}

/* Pairs every bracket in [begin, end) with its mate; unpaired ones get -1. The branches
   of a conditional are alternatives: each starts from the brackets open at its #if, and
   where both open one ("class A {" or "struct A {") the closing bracket pairs with both. */
static void MatchBrackets( const token_t *tokens, int *mates, int begin, int end, file_t *file ) {
	typedef struct {
		int *atIf, *atElse;		/* the open brackets at the #if and at the end of its first branch */
		int ifDepth, elseDepth;
	} saved_t;
	saved_t saved[64];
	int *stack = Alloc( sizeof( int ) * (size_t)( end - begin + 1 ) );
	int depth = 0, numSaved = 0, branch = 0;
	int i, j;

	for ( i = begin; i <= end; i++ ) {
		int symbol;

		for ( ; file && branch < file->numBranches && file->branches[branch].token <= i; branch++ ) {
			saved_t *top = numSaved && numSaved <= 64 ? &saved[numSaved - 1] : NULL;

			if ( file->branches[branch].kind == BRANCH_IF ) {
				if ( numSaved++ < 64 ) {
					top = &saved[numSaved - 1];
					top->atIf = Alloc( sizeof( int ) * (size_t)( depth + 1 ) );
					memcpy( top->atIf, stack, sizeof( int ) * (size_t)depth );
					top->ifDepth = depth;
					top->atElse = NULL;
				}
			} else if ( file->branches[branch].kind == BRANCH_ELSE && top ) {
				if ( !top->atElse ) {
					top->atElse = Alloc( sizeof( int ) * (size_t)( depth + 1 ) );
					memcpy( top->atElse, stack, sizeof( int ) * (size_t)depth );
					top->elseDepth = depth;
				}
				memcpy( stack, top->atIf, sizeof( int ) * (size_t)top->ifDepth );
				depth = top->ifDepth;
			} else if ( file->branches[branch].kind == BRANCH_ENDIF && numSaved ) {
				if ( top ) {
					if ( top->atElse && top->elseDepth == depth ) {
						for ( j = 0; j < depth; j++ ) {
							if ( stack[j] > top->atElse[j] ) {
								/* always the later bracket: a chain of alternates ends */
								file->alternates[top->atElse[j]] = stack[j];
							}
							stack[j] = top->atElse[j];
						}
					}
					free( top->atIf );
					free( top->atElse );
				}
				numSaved--;
			}
		}
		if ( i == end ) {
			break;
		}
		symbol = tokens[i].symbol;
		mates[i] = -1;
		if ( tokens[i].kind != T_PUNCT ) {
			continue;
		}
		if ( symbol == sLParen || symbol == sLBrace || symbol == sLBracket ) {
			stack[depth++] = i;
		} else if ( symbol == sRParen || symbol == sRBrace || symbol == sRBracket ) {
			int open = symbol == sRParen ? sLParen : symbol == sRBrace ? sLBrace : sLBracket;

			if ( depth && tokens[stack[depth - 1]].symbol == open ) {
				depth--;
				mates[i] = stack[depth];
				mates[stack[depth]] = i;
				for ( j = stack[depth]; file && file->alternates[j]; ) {
					j = file->alternates[j];
					mates[j] = i;
				}
			}
		}
	}
	free( stack );
}

static int FindFile( const char *path ) {
	int i;

	for ( i = currentEditionFirstFile; i < numFiles; i++ ) {
		if ( !strcmp( files[i].path, path ) ) {
			return i;
		}
	}
	return -1;
}

/* Loads and lexes an edition-relative source once; returns its index or -1. */
static int LoadFile( const char *editionDir, const char *path ) {
	char *full, *text;
	int length, index, i;

	index = FindFile( path );
	if ( index >= 0 ) {
		return index;
	}
	full = Format( "%s/%s", editionDir, path );
	text = ReadFile( full, &length );
	if ( !text ) {
		return -1;
	}
	files = Grow( files, &fileCapacity, numFiles + 1, sizeof( *files ) );
	index = numFiles++;
	files[index].path = CopyString( path, (int)strlen( path ) );
	files[index].isHeader = EndsWith( path, ".h" ) || EndsWith( path, ".hpp" ) || EndsWith( path, ".inl" );
	LexFile( editionDir, index, text, length );
	i = 0;
	files[index].mates = Grow( NULL, &i, files[index].numTokens + 1, sizeof( int ) );
	files[index].alternates = Alloc( sizeof( int ) * (size_t)( files[index].numTokens + 1 ) );
	MatchBrackets( files[index].tokens, files[index].mates, 0, files[index].numTokens, &files[index] );
	i = 0;
	files[index].macroMates = Grow( NULL, &i, files[index].numMacroTokens + 1, sizeof( int ) );
	for ( i = 0; i < files[index].numMacros; i++ ) {
		MatchBrackets( files[index].macroTokens, files[index].macroMates, files[index].macros[i].begin,
			files[index].macros[i].end, NULL );
	}
	return index;
}

/*
===============================================================================

CODE CHECKS

These run over a function body, an inline method or a macro's replacement list.

===============================================================================
*/

static const char *Text( const token_t *token ) {
	return symbolText[token->symbol];
}

/* True when the token ends an operand: a name, a number, ")" or "]". */
static int EndsOperand( const token_t *token ) {
	return token->kind == T_ID || token->kind == T_NUM || token->symbol == sRParen || token->symbol == sRBracket;
}

/* True when the tokens at `i` spell a cast to a byte pointer; sets *close to its ")". */
static int IsBytePointerCast( const token_t *tokens, int i, int end, int *close ) {
	int j = i + 1;

	if ( tokens[i].symbol != sLParen ) {
		return 0;
	}
	while ( j < end && ( tokens[j].symbol == sConst || tokens[j].symbol == sUnsigned || tokens[j].symbol == sSigned ) ) {
		j++;
	}
	if ( j >= end || tokens[j].kind != T_ID || !InList( Text( &tokens[j] ), byteTypes ) ) {
		return 0;
	}
	j++;
	while ( j < end && tokens[j].symbol == sConst ) {
		j++;
	}
	if ( j + 1 >= end || tokens[j].symbol != sStar || tokens[j + 1].symbol != sRParen ) {
		return 0;
	}
	*close = j + 1;
	return 1;
}

/* True when the bracket group ending at `close` is a cast to a pointer type. */
static int IsPointerCast( const token_t *tokens, const int *mates, int close ) {
	int open = mates[close];

	return open >= 0 && close - open >= 3 && tokens[close - 1].symbol == sStar && tokens[open + 1].kind == T_ID;
}

static int DeclaratorParen( const token_t *tokens, const int *mates, int begin, int end );
static int FindMacro( int name, int fromFile, macro_t **macro, int *macroFile );
static int SkipAttributes( const token_t *tokens, const int *mates, int i, int end );
static void ScanMembers( int fileIndex, const token_t *tokens, const int *mates, int begin, int end, int node,
	int isLocal );

/* Tests one code range for the token patterns of R4, R17, R18 and the advisories. */
static void ScanCode( int fileIndex, const token_t *tokens, const int *mates, int begin, int end, int node,
	int inMacro ) {
	int stack[256];
	int depth = 0;
	int i;

	for ( i = begin; i < end; i++ ) {
		const token_t *token = &tokens[i];
		const token_t *next = i + 1 < end ? &tokens[i + 1] : NULL;
		const token_t *previous = i > begin ? &tokens[i - 1] : NULL;
		int symbol = token->symbol;
		int close;

		if ( token->kind == T_ID ) {
			const char *text = Text( token );

			if ( symbol == sVolatile && !( ( files[fileIndex].lineFlags[token->line]
				| files[fileIndex].lineFlags[token->line - 1] ) & LF_VOLATILE_NOTE ) ) {
				Report( fileIndex, token->line, RULE_R17, node,
					"`volatile` on a local, a parameter or a cast, without a `// volatile: <evidence>` note" );
			}
			if ( symbol == sExtern && ( inMacro || i > begin ) && next && next->kind != T_STR ) {
				int semi = i + 1;
				int k, words = 0;

				while ( semi < end && tokens[semi].symbol != sSemi && tokens[semi].symbol != sLBrace ) {
					semi++;
				}
				for ( k = SkipAttributes( tokens, mates, i + 1, semi ); k < semi; k++ ) {
					words += tokens[k].kind == T_ID;
				}
				if ( words < 2 ) {
					/* "#define ZEXTERN extern __declspec(dllimport)" declares nothing itself */
				} else if ( DeclaratorParen( tokens, mates, i + 1, semi ) < 0 ) {
					Report( fileIndex, token->line, RULE_R2, node,
						"`extern` global declared inside a macro or a function: declare it once, in a header" );
				} else {
					Report( fileIndex, token->line, RULE_R25, node,
						"prototype declared inside a macro or a function: it belongs in a header" );
				}
			}
			if ( InList( text, asmTokens ) ) {
				Report( fileIndex, token->line, RULE_R18, node, Format( "assembly token `%s`", text ) );
				if ( node >= 0 ) {
					nodes[node].asmBlocks += InList( text, asmBlockTokens );
					nodes[node].asmOther += !InList( text, asmBlockTokens );
				}
			} else if ( InList( text, dialectTokens ) ) {
				Report( fileIndex, token->line, RULE_R22, node,
					Format( "`%s` is not in the profile compiler's dialect", text ) );
			}
			if ( ( symbol == sIf || symbol == sFor || symbol == sWhile ) && next && next->symbol == sLParen
				&& mates[i + 1] > 0 && mates[i + 1] + 1 < end ) {
				const token_t *after = &tokens[mates[i + 1] + 1];
				int isDoTail = symbol == sWhile && previous && previous->symbol == sRBrace && mates[i - 1] > begin
					&& tokens[mates[i - 1] - 1].symbol == sDo;
				int j;

				if ( symbol == sIf && after->symbol == sSemi ) {
					Report( fileIndex, token->line, RULE_R17, node, "empty `if` statement" );
				} else if ( symbol == sIf && after->symbol == sLBrace && mates[mates[i + 1] + 1] == mates[i + 1] + 2 ) {
					Report( fileIndex, token->line, RULE_R17, node, "empty `if` block" );
				} else if ( !isDoTail && after->symbol != sLBrace && after->symbol != sSemi ) {
					Report( fileIndex, token->line, RULE_R35, node, Format( "`%s` body without braces", text ) );
				}
				if ( isDoTail && !inMacro && mates[i + 1] == i + 3 && !strcmp( Text( &tokens[i + 2] ), "0" ) ) {
					Report( fileIndex, token->line, RULE_R17, node, "`do { } while ( 0 )` outside a macro" );
				}
				if ( symbol == sIf ) {
					for ( j = i + 2; j < mates[i + 1]; j++ ) {
						if ( tokens[j].symbol == sAssign ) {
							Report( fileIndex, token->line, RULE_R35, node, "assignment inside an `if` condition" );
							break;
						}
					}
				}
			}
			if ( symbol == sElse && next ) {
				if ( next->symbol == sSemi ) {
					Report( fileIndex, token->line, RULE_R17, node, "empty `else` statement" );
				} else if ( next->symbol == sLBrace && mates[i + 1] == i + 2 ) {
					Report( fileIndex, token->line, RULE_R17, node, "empty `else` block" );
				} else if ( next->symbol != sLBrace && next->symbol != sIf ) {
					Report( fileIndex, token->line, RULE_R35, node, "`else` body without braces" );
				}
			}
			continue;
		}
		if ( token->kind != T_PUNCT ) {
			continue;
		}
		if ( symbol == sLParen || symbol == sLBracket ) {
			/* R4: *(type *)((char *)object + 0x58), or any byte-pointer cast of `this` */
			if ( symbol == sLParen && IsBytePointerCast( tokens, i, end, &close ) ) {
				int outer = depth ? stack[depth - 1] : -1;
				int reported = 0;

				/* a run-time offset added to `this` is reflection, not a member reached by offset */
				if ( close + 3 < end && tokens[close + 1].symbol == sThis && tokens[close + 3].kind == T_NUM
					&& ( tokens[close + 2].symbol == sPlus || tokens[close + 2].symbol == sMinus ) ) {
					Report( fileIndex, token->line, RULE_R4, node, "`this` cast to a byte pointer plus a fixed offset" );
					reported = 1;
				} else if ( outer > begin && tokens[outer].symbol == sLParen && mates[outer] > close
					&& tokens[outer - 1].symbol == sRParen && IsPointerCast( tokens, mates, outer - 1 ) ) {
					int last = mates[outer] - 1;

					if ( tokens[last].kind == T_NUM && ( tokens[last - 1].symbol == sPlus || tokens[last - 1].symbol == sMinus ) ) {
						Report( fileIndex, token->line, RULE_R4, node,
							Format( "fixed offset %s%s through a byte-pointer cast, then a dereference cast",
								Text( &tokens[last - 1] ), Text( &tokens[last] ) ) );
						reported = 1;
					}
				}
				if ( !reported && close + 3 < end && tokens[close + 1].kind == T_ID && tokens[close + 3].kind == T_NUM
					&& ( tokens[close + 2].symbol == sPlus || tokens[close + 2].symbol == sMinus ) ) {
					Report( fileIndex, token->line, RULE_R4_REVIEW, node,
						Format( "byte-pointer cast of `%s` %s %s: a member's address taken by offset",
							Text( &tokens[close + 1] ), Text( &tokens[close + 2] ), Text( &tokens[close + 3] ) ) );
				}
			} else if ( symbol == sLParen && previous && previous->symbol == sRParen && mates[i] == i + 4
				&& tokens[i + 1].kind == T_ID && tokens[i + 3].kind == T_NUM
				&& ( tokens[i + 2].symbol == sPlus || tokens[i + 2].symbol == sMinus )
				&& IsPointerCast( tokens, mates, i - 1 ) ) {
				/* *(type *)(self + 8): the object pointer is typed as bytes to avoid its real type */
				Report( fileIndex, token->line, RULE_R4_REVIEW, node,
					Format( "`%s %s %s` read through a pointer cast: a member reached by offset",
						Text( &tokens[i + 1] ), Text( &tokens[i + 2] ), Text( &tokens[i + 3] ) ) );
			}
			if ( depth < 256 ) {
				stack[depth++] = i;
			}
			continue;
		}
		if ( symbol == sRParen || symbol == sRBracket ) {
			if ( depth ) {
				depth--;
			}
			continue;
		}
		if ( symbol == sSemi && depth == 0 && previous ) {
			/* a bare ";" statement; "case X: ;", "label: ;" and empty loop bodies are allowed */
			int bare = previous->symbol == sLBrace || previous->symbol == sSemi;

			if ( previous->symbol == sRBrace && mates[i - 1] > begin ) {
				int before = tokens[mates[i - 1] - 1].symbol;

				bare = before == sRParen || before == sElse || before == sLBrace || before == sSemi
					|| before == sRBrace;
			}
			if ( bare ) {
				Report( fileIndex, token->line, RULE_R17, node, "bare `;` statement" );
			}
		}
		if ( ( symbol == sSemi || symbol == sLBrace || symbol == sRBrace ) && depth == 0 && next ) {
			/* self-assignment: "x = x;" at the start of a statement */
			int assign = -1;
			int j;

			for ( j = i + 1; j < end && tokens[j].symbol != sSemi && tokens[j].symbol != sLBrace
				&& tokens[j].symbol != sRBrace; j++ ) {
				if ( tokens[j].symbol == sAssign && assign < 0 ) {
					assign = j;
				}
			}
			if ( assign > i + 1 && j < end && tokens[j].symbol == sSemi && assign - ( i + 1 ) == j - ( assign + 1 ) ) {
				int k, same = 1;

				for ( k = 0; k < assign - ( i + 1 ); k++ ) {
					if ( tokens[i + 1 + k].symbol != tokens[assign + 1 + k].symbol ) {
						same = 0;
					}
				}
				if ( same ) {
					Report( fileIndex, tokens[assign].line, RULE_R17, node, "self-assignment" );
				}
			}
		}
		if ( next && next->kind == T_NUM && previous && EndsOperand( previous )
			&& ( i + 2 >= end || EndsOperand( &tokens[i + 2] ) == 0 || tokens[i + 2].symbol == sRParen
				|| tokens[i + 2].symbol == sRBracket ) ) {
			if ( symbol == sPlus && !strcmp( Text( next ), "0" ) ) {
				Report( fileIndex, token->line, RULE_R17, node, "`+ 0` steers the compiler" );
			} else if ( symbol == sStar && !strcmp( Text( next ), "1" ) && previous->symbol != sRParen ) {
				Report( fileIndex, token->line, RULE_R17, node, "`* 1` steers the compiler" );
			}
		}
		if ( symbol == sNot && next && next->symbol == sNot ) {
			Report( fileIndex, token->line, RULE_R35, node, "`!!` needs a look: sometimes human, often steering" );
		}
	}
}

/*
===============================================================================

NAMES

===============================================================================
*/

/* True for an address-like name: letters and underscores, then 6 to 8 hex digits
   that include a decimal digit (`sub_401000`, `r007710`, but not `defaced`). */
static int IsAddressLike( const char *name ) {
	int length = (int)strlen( name );
	int split;

	for ( split = 0; split <= length - 6; split++ ) {
		int i, digits = 0, ok = 1;

		if ( split > 0 && !( isalpha( (unsigned char)name[split - 1] ) || name[split - 1] == '_' ) ) {
			break;		/* the prefix may hold letters and underscores only */
		}
		if ( length - split > 8 ) {
			continue;
		}
		for ( i = split; i < length; i++ ) {
			if ( !isxdigit( (unsigned char)name[i] ) ) {
				ok = 0;
			}
			if ( isdigit( (unsigned char)name[i] ) ) {
				digits = 1;
			}
		}
		if ( ok && digits ) {
			return 1;
		}
	}
	return 0;
}

/* True for a disassembler, numbered or project placeholder name (R7). */
static int IsPlaceholder( const char *name ) {
	int i;

	for ( i = 0; placeholderPrefixes[i]; i++ ) {
		if ( !strncmp( name, placeholderPrefixes[i], strlen( placeholderPrefixes[i] ) ) ) {
			return 1;
		}
	}
	for ( i = 0; numberedGenerics[i]; i++ ) {
		size_t size = strlen( numberedGenerics[i] );

		if ( !strncmp( name, numberedGenerics[i], size ) && name[size] ) {
			const char *p = name + size;

			while ( isdigit( (unsigned char)*p ) ) {
				p++;
			}
			if ( !*p ) {
				return 1;
			}
		}
	}
	return IsAddressLike( name );
}

/* Lower-cases a name into a bounded buffer. */
static void LowerName( const char *name, char *out, size_t size ) {
	size_t i;

	for ( i = 0; name[i] && i + 1 < size; i++ ) {
		out[i] = (char)tolower( (unsigned char)name[i] );
	}
	out[i] = 0;
}

/* True for a padding member name: pad, _pad, pad3, padding_1c (R17). */
static int IsPaddingName( const char *name ) {
	char lower[64];
	const char *p = lower;

	LowerName( name, lower, sizeof( lower ) );
	while ( *p == '_' ) {
		p++;
	}
	if ( strncmp( p, "pad", 3 ) ) {
		return 0;
	}
	p += 3;
	if ( !strncmp( p, "ding", 4 ) ) {
		p += 4;
	}
	while ( isxdigit( (unsigned char)*p ) || *p == '_' || *p == 'x' ) {
		p++;
	}
	return !*p;
}

/* True for a filler member that names no offset: gap, unknown, before_level (R27). */
static int IsFillerName( const char *name ) {
	char lower[64];
	int i;

	LowerName( name, lower, sizeof( lower ) );
	for ( i = 0; fillerWords[i]; i++ ) {
		size_t size = strlen( fillerWords[i] );

		if ( !strncmp( lower, fillerWords[i], size )
			&& ( !lower[size] || lower[size] == '_' || isdigit( (unsigned char)lower[size] ) ) ) {
			return 1;
		}
	}
	return 0;
}

/* Reports a declared name that is a placeholder. */
static void CheckName( int fileIndex, int line, int node, const char *what, const char *name ) {
	if ( IsPlaceholder( name ) ) {
		Report( fileIndex, line, RULE_R7, node, Format( "placeholder %s name `%s`: open naming work", what, name ) );
	}
}

/*
===============================================================================

DECLARATION PARSER

===============================================================================
*/

#define TYPE_GLOBAL 1
#define TYPE_NAMESPACED 2
static unsigned char *typeNameSeen;
static int typeNameCapacity;

static void MarkTypeName( int symbol, int inNamespace ) {
	typeNameSeen = Grow( typeNameSeen, &typeNameCapacity, numSymbols + 1, 1 );
	typeNameSeen[symbol] |= inNamespace ? TYPE_NAMESPACED : TYPE_GLOBAL;
}

static int IsTypeName( int symbol ) {
	return symbol < typeNameCapacity && typeNameSeen[symbol];
}

/* True for a keyword that can begin or continue a type. */
static int IsTypeKeyword( const token_t *token ) {
	static const char *const words[] = {
		"int", "char", "short", "long", "float", "double", "void", "unsigned", "signed", "const", "volatile",
		"static", "register", "struct", "union", "enum", "class", "bool", "wchar_t", "__int64", "size_t",
		"DWORD", "WORD", "BYTE", "BOOL", "UINT", "INT", "FLOAT", "UBOOL", "QWORD", "SQWORD", "TCHAR", NULL
	};

	return token->kind == T_ID && ( InList( Text( token ), words ) || IsTypeName( token->symbol ) );
}

/* True when the token can end the type in front of a declared name. */
static int EndsType( const token_t *token ) {
	return token->symbol == sStar || token->symbol == sAmp || token->symbol == sGreater
		|| ( IsTypeKeyword( token ) && token->symbol != sStatic && token->symbol != sRegister );
}

/* Adds the spelling of [begin, end) to a hash, skipping one symbol (the declared name). */
static unsigned HashMore( unsigned hash, const token_t *tokens, int begin, int end, int skipSymbol ) {
	int i;

	for ( i = begin; i < end; i++ ) {
		const char *p;

		if ( tokens[i].symbol == skipSymbol || tokens[i].symbol == sExtern ) {
			continue;
		}
		for ( p = Text( &tokens[i] ); *p; p++ ) {
			hash = ( hash ^ (unsigned char)*p ) * 16777619u;
		}
		hash = ( hash ^ ' ' ) * 16777619u;
	}
	return hash;
}

/* Hashes the spelling of [begin, end), skipping one symbol (the declared name). */
static unsigned HashTokens( const token_t *tokens, int begin, int end, int skipSymbol ) {
	return HashMore( 2166136261u, tokens, begin, end, skipSymbol );
}

/* True for a token that spells a variable's declaration but is not part of its type:
   `static`, and the keyword of "class FMalloc *GMalloc", which declares the same type
   as "FMalloc *GMalloc". */
static int IsTypeNoise( const token_t *tokens, int i, int end ) {
	int symbol = tokens[i].symbol;

	return symbol == sStatic || ( ( symbol == sStruct || symbol == sClass || symbol == sUnion || symbol == sEnum )
		&& i + 1 < end && tokens[i + 1].kind == T_ID );
}

/* Hashes the spelling of a type or of a variable's type, leaving out the tokens under the
   build conditional `absent`. */
static unsigned DeclarationHash( const node_t *node, const token_t *tokens, int absent ) {
	unsigned hash = 2166136261u;
	int i;

	for ( i = node->hashBegin; i < node->hashEnd; i++ ) {
		if ( ( i >= node->skipBegin && i < node->skipEnd ) || ( absent && tokens[i].condition == absent ) ) {
			continue;
		}
		if ( node->kind == N_GLOBAL && ( i == node->nameToken || IsTypeNoise( tokens, i, node->hashEnd ) ) ) {
			continue;
		}
		hash = HashMore( hash, tokens, i, i + 1, 0 );
	}
	return hash ^ node->fragmentHash;
}

/* Counts the code tokens in [begin, end) that spell `symbol`. */
static int CountUses( const token_t *tokens, int begin, int end, int symbol ) {
	int i, count = 0;

	for ( i = begin; i < end; i++ ) {
		if ( tokens[i].symbol == symbol ) {
			count++;
		}
	}
	return count;
}

/* True when text under "#if 0" between two lines names `symbol`. */
static int UsedInDeadText( const file_t *file, int symbol, int first, int last ) {
	int i;

	for ( i = 0; i < file->numDeadNames; i++ ) {
		if ( file->deadNames[i].symbol == symbol && file->deadNames[i].line >= first && file->deadNames[i].line <= last ) {
			return 1;
		}
	}
	return 0;
}

/* True when a macro's replacement list names a variable `symbol`: not its own parameter of
   that name, and not a member ("(p)->symbol"). */
static int MacroNames( const macro_t *macro, const token_t *body, int symbol ) {
	int i;

	for ( i = 0; i < macro->numParams; i++ ) {
		if ( macro->params[i] == symbol ) {
			return 0;
		}
	}
	for ( i = macro->begin; i < macro->end; i++ ) {
		if ( body[i].symbol == symbol && ( i == macro->begin
			|| ( body[i - 1].symbol != sArrow && strcmp( Text( &body[i - 1] ), "." ) ) ) ) {
			return 1;
		}
	}
	return 0;
}

/* True when a macro named in [begin, end) uses `symbol` in its replacement list, itself
   or through another macro. */
static int UsedByMacro( int fileIndex, const token_t *tokens, int begin, int end, int symbol, int depth ) {
	int i;

	for ( i = begin; i < end; i++ ) {
		macro_t *macro;
		int macroFile, node, isMacro = 0;

		if ( tokens[i].kind != T_ID ) {
			continue;
		}
		for ( node = symbolFirstNode[tokens[i].symbol]; node >= 0; node = nodes[node].nextSameName ) {
			isMacro |= nodes[node].kind == N_MACRO;
		}
		if ( !isMacro || !FindMacro( tokens[i].symbol, fileIndex, &macro, &macroFile ) ) {
			continue;
		}
		if ( MacroNames( macro, files[macroFile].macroTokens, symbol )
			|| ( depth < 8 && UsedByMacro( fileIndex, files[macroFile].macroTokens, macro->begin, macro->end,
				symbol, depth + 1 ) ) ) {
			return 1;
		}
	}
	return 0;
}

/* Finds the locals a function body declares: reports `volatile` locals and locals
   the body never mentions again (R17). Only plain declarations are recognised. */
static void ScanLocals( int fileIndex, const token_t *tokens, const int *mates, int begin, int end, int node ) {
	const file_t *file = &files[fileIndex];
	int i = begin;

	while ( i < end ) {
		int start = i;
		int sawType = 0;
		int j = i;

		/* statements begin after "{", "}" and ";" */
		if ( !( i == begin || tokens[i - 1].symbol == sLBrace || tokens[i - 1].symbol == sRBrace
			|| tokens[i - 1].symbol == sSemi ) ) {
			i++;
			continue;
		}
		if ( tokens[i].symbol == sStruct || tokens[i].symbol == sClass || tokens[i].symbol == sUnion ) {
			while ( j < end && ( tokens[j].kind == T_ID || tokens[j].symbol == sColon || tokens[j].symbol == sScope ) ) {
				j++;
			}
			if ( j < end && tokens[j].symbol == sLBrace && mates[j] > 0 ) {
				/* the members of a local type are not locals */
				ScanMembers( fileIndex, tokens, mates, j + 1, mates[j], node, 1 );
				i = mates[j] + 1;
				continue;
			}
			j = i;
		}
		while ( j < end && IsTypeKeyword( &tokens[j] ) ) {
			int symbol = tokens[j].symbol;

			if ( ( symbol == sStruct || symbol == sUnion || symbol == sEnum || symbol == sClass )
				&& j + 1 < end && tokens[j + 1].kind == T_ID ) {
				j++;		/* the tag */
			}
			sawType = 1;
			j++;
			/* a type name followed by another name ends the type: "Foo bar" */
			if ( j < end && tokens[j].kind == T_ID && IsTypeName( tokens[j - 1].symbol )
				&& !IsTypeKeyword( &tokens[j] ) ) {
				break;
			}
		}
		if ( !sawType ) {
			i++;
			continue;
		}
		/* declarators: [*] name [dimensions] [= initializer] , ... ; */
		for ( ;; ) {
			int name;

			while ( j < end && ( tokens[j].symbol == sStar || tokens[j].symbol == sConst
				|| tokens[j].symbol == sVolatile || tokens[j].symbol == sAmp ) ) {
				j++;
			}
			if ( j >= end || tokens[j].kind != T_ID || IsTypeKeyword( &tokens[j] ) ) {
				break;
			}
			name = j++;
			while ( j < end && tokens[j].symbol == sLBracket && mates[j] > 0 ) {
				j = mates[j] + 1;
			}
			if ( j < end && tokens[j].symbol == sAssign ) {
				while ( j < end && tokens[j].symbol != sSemi && tokens[j].symbol != sComma ) {
					j = ( tokens[j].symbol == sLParen || tokens[j].symbol == sLBrace || tokens[j].symbol == sLBracket )
						&& mates[j] > 0 ? mates[j] + 1 : j + 1;
				}
			}
			if ( j >= end || ( tokens[j].symbol != sSemi && tokens[j].symbol != sComma ) ) {
				break;		/* not a declaration after all: a call, a cast, an expression */
			}
			if ( CountUses( tokens, begin, end, tokens[name].symbol ) == 1
				&& !UsedInDeadText( file, tokens[name].symbol, tokens[name].line, tokens[end].line )
				&& !UsedByMacro( fileIndex, tokens, begin, end, tokens[name].symbol, 0 )
				&& !( file->lineFlags[tokens[name].line] & LF_QUIRK ) ) {
				Report( fileIndex, tokens[name].line, RULE_R17, node,
					Format( "local `%s` is declared and never used", Text( &tokens[name] ) ) );
			}
			CheckName( fileIndex, tokens[name].line, node, "local", Text( &tokens[name] ) );
			if ( tokens[j].symbol == sSemi ) {
				break;
			}
			j++;
		}
		i = j > start ? j : start + 1;
	}
}

/* Tests the name and the qualifiers of one data member. */
static void CheckMember( int fileIndex, const token_t *tokens, int name, int isVolatile, int node ) {
	const file_t *file = &files[fileIndex];
	const char *text = Text( &tokens[name] );
	int line = tokens[name].line;

	if ( IsPaddingName( text ) && !( file->lineFlags[line] & LF_SDK_NOTE ) ) {
		Report( fileIndex, line, RULE_R17, node, Format( "padding member `%s`", text ) );
	} else if ( IsFillerName( text ) ) {
		Report( fileIndex, line, RULE_R27, node,
			Format( "filler member `%s` names no offset: use `unk_<offset>` for an untouched range", text ) );
	} else {
		CheckName( fileIndex, line, node, "member", text );
	}
	if ( isVolatile && !( ( file->lineFlags[line] | file->lineFlags[line - 1] ) & LF_VOLATILE_NOTE ) ) {
		Report( fileIndex, line, RULE_R17, node,
			Format( "`volatile` member `%s` without a `// volatile: <evidence>` note", text ) );
	}
}

/* Tests the members of a struct, class or union body in [begin, end). The body of a type
   local to a function (isLocal) is checked as code with the function it sits in. */
static void ScanMembers( int fileIndex, const token_t *tokens, const int *mates, int begin, int end, int node,
	int isLocal ) {
	int condition = tokens[nodes[node].begin].condition;
	int i = begin;

	while ( i < end ) {
		int start = i;
		int name = -1, paren = -1, isVirtual = 0, isVolatile = 0, angle = 0;

		if ( condition && tokens[i].condition == -condition ) {
			i++;		/* the other branch's spelling of this type's head */
			continue;
		}

		/* one member runs to its ";"; an inline method body is checked as code */
		while ( i < end && tokens[i].symbol != sSemi ) {
			int symbol = tokens[i].symbol;

			if ( symbol == sLBrace && mates[i] > 0 ) {
				if ( paren >= 0 ) {
					if ( !isLocal ) {
						ScanCode( fileIndex, tokens, mates, i + 1, mates[i], node, 0 );
					}
					ScanLocals( fileIndex, tokens, mates, i + 1, mates[i], node );
					i = mates[i] + 1;
					if ( i < end && tokens[i].symbol != sSemi ) {
						i--;		/* a method body ends the member without a ";" */
					}
					break;
				}
				ScanMembers( fileIndex, tokens, mates, i + 1, mates[i], node, isLocal );		/* nested type */
				i = mates[i] + 1;
				continue;
			}
			if ( symbol == sLParen && mates[i] > 0 ) {
				if ( paren < 0 ) {
					paren = i;
				}
				i = mates[i] + 1;
				continue;
			}
			if ( symbol == sColon && i == start + 1 ) {
				start = i + 1;		/* "public:" */
			}
			if ( symbol == sVirtual ) {
				isVirtual = 1;
			}
			if ( symbol == sVolatile ) {
				isVolatile = !isLocal;
			}
			if ( tokens[i].kind == T_ID && paren < 0 && ( i + 1 >= end || tokens[i + 1].symbol != sScope ) ) {
				name = i;
			}
			if ( symbol == sLBracket && mates[i] > 0 ) {
				i = mates[i] + 1;
				continue;
			}
			if ( symbol == sComma && paren < 0 && name >= 0 && !angle && !IsTypeKeyword( &tokens[name] ) ) {
				CheckMember( fileIndex, tokens, name, isVolatile, node );	/* "BYTE A[4], B;" */
				name = -1;
			}
			if ( paren < 0 && ( symbol == sLess || symbol == sGreater ) ) {
				angle += symbol == sLess ? 1 : -1;
			}
			if ( symbol == sColon && name >= 0 && i > start + 1 ) {
				while ( i < end && tokens[i].symbol != sSemi && tokens[i].symbol != sComma ) {
					i++;		/* a bitfield width */
				}
				continue;
			}
			i++;
		}
		if ( name >= 0 && !IsTypeKeyword( &tokens[name] ) ) {
			const char *text = Text( &tokens[name] );
			int line = tokens[name].line;

			if ( paren >= 0 && tokens[paren + 1].symbol != sStar && paren + 2 < end
				&& tokens[paren + 2].symbol != sStar ) {
				/* a method: only its name is tested */
				if ( isVirtual ) {
					char lower[64];

					LowerName( text, lower, sizeof( lower ) );
					if ( IsPaddingName( text ) || !strncmp( lower, "dummy", 5 ) ) {
						Report( fileIndex, line, RULE_R13, node, Format( "padding virtual `%s`", text ) );
					}
				}
				CheckName( fileIndex, line, node, "method", text );
			} else if ( paren < 0 ) {
				CheckMember( fileIndex, tokens, name, isVolatile, node );
			}
		}
		/* "void (*Name)( INT )", "void (__stdcall *Name)( INT )" */
		if ( paren >= 0 && mates[paren] >= paren + 3 && tokens[mates[paren] - 1].kind == T_ID
			&& tokens[mates[paren] - 2].symbol == sStar && mates[paren] <= paren + 4
			&& mates[paren] + 1 < end && tokens[mates[paren] + 1].symbol == sLParen ) {
			CheckMember( fileIndex, tokens, mates[paren] - 1, isVolatile, node );
		}
		i++;
	}
}

/* True when a comment ends just above `line`, or earlier on the same line. */
static int HasHeaderComment( const file_t *file, int line ) {
	return ( file->lineFlags[line] | file->lineFlags[line > 1 ? line - 1 : line]
		| file->lineFlags[line > 2 ? line - 2 : line] ) & LF_COMMENT;
}

/* The "<" that opens the template argument list closing at `close`, or -1. */
static int TemplateArgsOpen( const token_t *tokens, int begin, int close ) {
	int depth = 0;
	int i;

	for ( i = close; i >= begin; i-- ) {
		if ( tokens[i].symbol == sGreater ) {
			depth++;
		} else if ( tokens[i].symbol == sShiftRight ) {
			depth += 2;
		} else if ( tokens[i].symbol == sLess && --depth <= 0 ) {
			return i;
		} else if ( tokens[i].symbol == sSemi || tokens[i].symbol == sLBrace || tokens[i].symbol == sRBrace ) {
			return -1;
		}
	}
	return -1;
}

/* Steps back over one "Class::" or "Class<T>::" qualifier that ends before `first`.
   Returns the index of the class name, or -1 when none is there. */
static int QualifierBefore( const token_t *tokens, int begin, int first ) {
	int name = first - 2;

	if ( name < begin || tokens[first - 1].symbol != sScope ) {
		return -1;
	}
	if ( tokens[name].symbol == sGreater || tokens[name].symbol == sShiftRight ) {
		name = TemplateArgsOpen( tokens, begin, name ) - 1;
	}
	return name >= begin && tokens[name].kind == T_ID ? name : -1;
}

/* Finds the name of the function whose parameter list opens at `paren`; joins the
   "Class::" qualifiers and a destructor's "~". Template arguments are left out:
   TArray<T>::Empty is TArray::Empty. An operator keeps its spelling, and every
   conversion function is "operator conversion". Returns a symbol, or 0. */
static int FunctionName( const token_t *tokens, int begin, int paren ) {
	char name[512];
	const char *text;
	int qualifiers[8];
	int numQualifiers = 0;
	int last = paren - 1;
	int first, i;

	if ( last - 2 >= begin && tokens[last].symbol == sLParen ) {
		last -= 2;		/* a macro around the parameters: "Name OF((int))" */
	}
	for ( i = last; i >= begin && tokens[i].symbol != sOperator; i-- ) {
	}
	if ( i >= begin ) {
		first = i;
	} else {
		if ( last >= begin && ( tokens[last].symbol == sGreater || tokens[last].symbol == sShiftRight ) ) {
			last = TemplateArgsOpen( tokens, begin, last ) - 1;		/* Name<int>( */
		}
		if ( last < begin || tokens[last].kind != T_ID ) {
			return 0;
		}
		first = last;
		if ( first - 1 >= begin && tokens[first - 1].symbol == sTilde ) {
			first--;
		}
	}
	for ( i = QualifierBefore( tokens, begin, first ); i >= 0 && numQualifiers < 8;
		i = QualifierBefore( tokens, begin, i ) ) {
		qualifiers[numQualifiers++] = i;
	}
	name[0] = 0;
	for ( i = numQualifiers - 1; i >= 0; i-- ) {
		text = Text( &tokens[qualifiers[i]] );
		if ( strlen( name ) + strlen( text ) + 3 >= sizeof( name ) ) {
			return 0;
		}
		strcat( name, text );
		strcat( name, "::" );
	}
	if ( tokens[first].symbol == sOperator && first + 1 < paren && tokens[first + 1].kind == T_ID
		&& strcmp( Text( &tokens[first + 1] ), "new" ) && strcmp( Text( &tokens[first + 1] ), "delete" ) ) {
		if ( strlen( name ) + 20 >= sizeof( name ) ) {
			return 0;
		}
		strcat( name, "operator conversion" );
		return InternString( name );
	}
	for ( i = first; i <= last; i++ ) {
		text = Text( &tokens[i] );
		if ( strlen( name ) + strlen( text ) + 2 >= sizeof( name ) ) {
			return 0;
		}
		if ( i > first && tokens[i].kind == T_ID && tokens[i - 1].symbol == sOperator ) {
			strcat( name, " " );
		}
		strcat( name, text );
	}
	return InternString( name );
}

/* True when the "(" at `i` belongs to a macro between "class" and the class's name. */
static int IsTagAttribute( const token_t *tokens, const int *mates, int begin, int i, int end ) {
	return i - 2 >= begin && mates[i] > 0 && mates[i] + 1 < end && tokens[mates[i] + 1].kind == T_ID
		&& ( tokens[i - 2].symbol == sClass || tokens[i - 2].symbol == sStruct || tokens[i - 2].symbol == sUnion );
}

/* True when the "(" at `i` opens a macro around the parameter list of the name before it:
   "int inflate OF((z_streamp strm));". */
static int IsMacroAroundParameters( const token_t *tokens, const int *mates, int begin, int i, int end ) {
	int node;

	if ( i - 3 < begin || i + 1 >= end || tokens[i + 1].symbol != sLParen || mates[i] < 0
		|| mates[i + 1] != mates[i] - 1 || tokens[i - 1].kind != T_ID || tokens[i - 2].kind != T_ID ) {
		return 0;
	}
	for ( node = symbolFirstNode[tokens[i - 1].symbol]; node >= 0; node = nodes[node].nextSameName ) {
		if ( nodes[node].kind == N_MACRO ) {
			return 1;
		}
	}
	return 0;
}

/* Finds the parameter list of a declarator in [begin, end): the first "(" that
   follows a plain name, a name with template arguments or an operator. Returns its
   index, or -1. */
static int DeclaratorParen( const token_t *tokens, const int *mates, int begin, int end ) {
	int i;

	for ( i = begin; i < end; i++ ) {
		if ( tokens[i].symbol == sOperator ) {
			/* operator()( INT i ): the first pair is the operator's own spelling */
			i++;
			if ( i + 1 < end && tokens[i].symbol == sLParen && tokens[i + 1].symbol == sRParen ) {
				i += 2;
			}
			while ( i < end && tokens[i].symbol != sLParen ) {
				i++;
			}
			return i < end ? i : -1;
		}
		if ( tokens[i].symbol == sLParen ) {
			int previous = i > begin ? i - 1 : i;
			/* "(*name)(", "(__stdcall *name)(": a pointer to function, not a parameter list */
			int isPointer = mates[i] > 0 && mates[i] + 1 < end && tokens[mates[i] + 1].symbol == sLParen;

			if ( IsMacroAroundParameters( tokens, mates, begin, i, end ) ) {
				return i + 1;
			}
			/* a constructor or destructor is named after its class: Class::Class(, ~Class(;
			   a function may share its name with a type of another file: void Where( */
			if ( tokens[previous].kind == T_ID && tokens[previous].symbol != sDeclspec
				&& tokens[previous].symbol != sAttribute && !IsTagAttribute( tokens, mates, begin, i, end )
				&& ( !IsTypeKeyword( &tokens[previous] ) || ( previous > begin
					&& ( tokens[previous - 1].symbol == sScope || tokens[previous - 1].symbol == sTilde
						|| ( !isPointer && IsTypeName( tokens[previous].symbol ) && EndsType( &tokens[previous - 1] ) ) ) ) ) ) {
				return i;
			}
			if ( !isPointer && ( tokens[previous].symbol == sGreater || tokens[previous].symbol == sShiftRight ) ) {
				int open = TemplateArgsOpen( tokens, begin, previous );

				/* Name<int>( is a function; std::allocator<int> ( is a type */
				if ( open - 1 > begin && tokens[open - 1].kind == T_ID && !IsTypeKeyword( &tokens[open - 1] )
					&& EndsType( &tokens[open - 2] ) ) {
					return i;
				}
			}
			if ( mates[i] < 0 ) {
				return -1;
			}
			i = mates[i];
		} else if ( tokens[i].symbol == sAssign ) {
			return -1;
		}
	}
	return -1;
}

/* Reports a `__fastcall` function whose second parameter is never read: the shape
   of a C++ member function written in C, with a dummy standing in for EDX (R12). */
static void CheckDummyEdx( int fileIndex, const token_t *tokens, const int *mates, int begin, int paren,
	int bodyBegin, int bodyEnd, int node ) {
	int i, comma = -1, second = -1;

	for ( i = begin; i < paren; i++ ) {
		if ( tokens[i].symbol == sFastcall ) {
			break;
		}
	}
	if ( i == paren ) {
		return;
	}
	for ( i = paren + 1; i < mates[paren]; i++ ) {
		if ( tokens[i].symbol == sLParen && mates[i] > 0 ) {
			i = mates[i];
		} else if ( tokens[i].symbol == sComma ) {
			if ( comma >= 0 ) {
				break;
			}
			comma = i;
		} else if ( comma >= 0 && tokens[i].kind == T_ID ) {
			second = i;
		}
	}
	if ( second >= 0 && !IsTypeKeyword( &tokens[second] )
		&& CountUses( tokens, bodyBegin, bodyEnd, tokens[second].symbol ) == 0 ) {
		Report( fileIndex, tokens[second].line, RULE_R12, node,
			Format( "`__fastcall` with unused second parameter `%s`: a member function written as a free function",
				Text( &tokens[second] ) ) );
	}
}

/* Skips what may stand between "class" and the name it defines: attributes, and a macro that
   stands for one ("class ENGINE_API UObject {", "struct ALIGN(16) FPlane {"). */
static int SkipToTag( const token_t *tokens, const int *mates, int i, int end ) {
	for ( ;; ) {
		i = SkipAttributes( tokens, mates, i, end );
		if ( i + 1 < end && tokens[i].kind == T_ID && tokens[i + 1].kind == T_ID ) {
			i++;
		} else if ( i + 1 < end && tokens[i].kind == T_ID && tokens[i + 1].symbol == sLParen && mates[i + 1] > 0
			&& mates[i + 1] + 1 < end && tokens[mates[i + 1] + 1].kind == T_ID ) {
			i = mates[i + 1] + 1;
		} else {
			return i;
		}
	}
}

/* Skips "__declspec( ... )" and "__attribute__( ... )" at `i`. */
static int SkipAttributes( const token_t *tokens, const int *mates, int i, int end ) {
	while ( i + 1 < end && ( tokens[i].symbol == sDeclspec || tokens[i].symbol == sAttribute )
		&& tokens[i + 1].symbol == sLParen && mates[i + 1] > 0 ) {
		i = mates[i + 1] + 1;
	}
	return i;
}

/* Counts the parameters between `paren` and its mate; "..." is not one. */
static int CountParams( const token_t *tokens, const int *mates, int paren ) {
	int count = 0, depth = 0, empty = 1;
	int i;

	if ( mates[paren] == paren + 2 && tokens[paren + 1].symbol == sVoid ) {
		return 0;
	}
	for ( i = paren + 1; i < mates[paren]; i++ ) {
		int symbol = tokens[i].symbol;

		if ( symbol == sComma && depth <= 0 ) {
			count += !empty;
			empty = 1;
			continue;
		}
		depth += symbol == sLess;
		depth -= symbol == sGreater ? 1 : symbol == sShiftRight ? 2 : 0;
		if ( strcmp( Text( &tokens[i] ), "..." ) ) {
			empty = 0;
		}
		if ( symbol == sLParen && mates[i] > 0 ) {
			i = mates[i];
		}
	}
	return count + !empty;
}

/* Adds a function node for a definition and runs the code checks on its body. */
static void AddFunction( int fileIndex, int begin, int paren, int bodyOpen ) {
	file_t *file = &files[fileIndex];
	const token_t *tokens = file->tokens;
	int name = FunctionName( tokens, begin, paren );
	int flags = 0;
	int node, i;

	if ( !name ) {
		return;
	}
	for ( i = begin; i < paren; i++ ) {
		int symbol = tokens[i].symbol;

		if ( symbol == sStatic ) {
			flags |= NF_STATIC;
		} else if ( symbol == sInline || symbol == sInline2 || symbol == sForceInline ) {
			flags |= NF_INLINE;
		}
	}
	node = AddNode( N_FUNCTION, name, fileIndex, tokens[begin].line, begin, file->mates[bodyOpen] + 1, flags );
	nodes[node].numParams = file->mates[paren] > 0 ? CountParams( tokens, file->mates, paren ) : -1;
	ScanCode( fileIndex, tokens, file->mates, begin, file->mates[bodyOpen] + 1, node, 0 );
	ScanLocals( fileIndex, tokens, file->mates, bodyOpen + 1, file->mates[bodyOpen], node );
	CheckDummyEdx( fileIndex, tokens, file->mates, begin, paren, bodyOpen + 1, file->mates[bodyOpen], node );
	CheckName( fileIndex, tokens[begin].line, node, "function", symbolText[name] );
	if ( !HasHeaderComment( file, tokens[begin].line ) ) {
		Report( fileIndex, tokens[begin].line, RULE_R33, node,
			Format( "function `%s` has no header comment", symbolText[name] ) );
	}
}

/* Adds a type node for every name a typedef declares. The declared name is the last
   one of its declarator outside brackets, or the one behind the star in "(*name)",
   "(__stdcall *name)" and "(Class::*name)". Array bounds and parameters name nothing. */
static void AddTypedef( int fileIndex, int begin, int end ) {
	file_t *file = &files[fileIndex];
	const token_t *tokens = file->tokens;
	int name = -1, depth = 0;
	int first = begin;		/* where the current declarator starts */
	int base = -1;			/* the end of the type the declarators share */
	int i, node;

	for ( i = begin; i <= end; i++ ) {
		int symbol = i < end ? tokens[i].symbol : sComma;

		if ( i == end || ( symbol == sComma && depth <= 0 ) ) {
			if ( name >= 0 && tokens[name].symbol != sTypedef ) {
				node = AddNode( N_TYPE, tokens[name].symbol, fileIndex, tokens[name].line, begin, end, 0 );
				nodes[node].keyword = sTypedef;
				/* "typedef int BOOL, INT;" declares INT as "typedef int INT;" does */
				nodes[node].hashBegin = begin;
				nodes[node].hashEnd = i;
				if ( first != begin ) {
					nodes[node].skipBegin = base;
					nodes[node].skipEnd = first;
				}
				nodes[node].bodyHash = DeclarationHash( &nodes[node], tokens, 0 );
				MarkTypeName( tokens[name].symbol, file->scope );
			}
			if ( base < 0 ) {
				base = name;
				while ( base > begin && ( tokens[base - 1].symbol == sStar || tokens[base - 1].symbol == sConst ) ) {
					base--;
				}
			}
			first = i + 1;
			name = -1;
		} else if ( symbol == sLess ) {
			depth++;
		} else if ( symbol == sGreater ) {
			depth--;
		} else if ( symbol == sShiftRight ) {
			depth -= 2;
		} else if ( symbol == sLBracket && file->mates[i] > 0 ) {
			i = file->mates[i];
		} else if ( symbol == sLParen && file->mates[i] > 0 ) {
			int k = i + 1;
			int after = file->mates[i] + 1;		/* the parameters, or a macro around them: "(*name) OF((int))" */

			while ( k < file->mates[i] && ( tokens[k].kind == T_ID || tokens[k].symbol == sScope ) ) {
				k++;
			}
			after += after + 1 < end && tokens[after].kind == T_ID && tokens[after + 1].symbol == sLParen;
			if ( k < file->mates[i] && tokens[k].symbol == sStar && i > begin && tokens[i - 1].symbol != sDeclspec
				&& after < end && ( tokens[after].symbol == sLParen || tokens[after].symbol == sLBracket ) ) {
				for ( ; k < file->mates[i]; k++ ) {
					if ( tokens[k].kind == T_ID && tokens[k].symbol != sConst ) {
						name = k;
						break;
					}
				}
				i = file->mates[after] > 0 ? file->mates[after] : after;
			} else {
				i = file->mates[i];
			}
		} else if ( i < end && tokens[i].kind == T_ID && symbol != sConst && symbol != sVolatile ) {
			name = i;
		}
	}
}

/* Adds a node for every variable declared in [begin, end). `body` is the "{" of a type
   defined by the same declaration, or -1. */
static void AddVariables( int fileIndex, int begin, int body, int end, int isExtern, int isStatic ) {
	file_t *file = &files[fileIndex];
	const token_t *tokens = file->tokens;
	int i = body >= 0 ? file->mates[body] + 1 : begin;
	int base = -1;			/* the end of the type the declarators share */
	int node;

	while ( i < end ) {
		int first = i;
		int name = -1;
		int declEnd, symbol, t;

		/* each declarator's name is the last name before "=", "[", "," or the end */
		while ( i < end && tokens[i].symbol != sComma && tokens[i].symbol != sAssign ) {
			if ( tokens[i].symbol == sLParen && i > begin && tokens[i - 1].symbol != sDeclspec && file->mates[i] > 0 ) {
				int k = i + 1;

				/* (*name)(...), (__cdecl *name)(...), (Class::*name)(...) */
				while ( k < file->mates[i] && ( tokens[k].kind == T_ID || tokens[k].symbol == sScope ) ) {
					k++;
				}
				if ( k + 1 < end && tokens[k].symbol == sStar ) {
					while ( k < file->mates[i] && ( tokens[k].symbol == sStar || tokens[k].symbol == sConst
						|| tokens[k].symbol == sVolatile ) ) {
						k++;
					}
					if ( tokens[k].kind == T_ID ) {
						name = k;
					}
					i = file->mates[i] + 1;
					while ( i < end && tokens[i].symbol != sComma && tokens[i].symbol != sAssign ) {
						i = tokens[i].symbol == sLParen && file->mates[i] > 0 ? file->mates[i] + 1 : i + 1;
					}
					break;
				}
			}
			if ( ( tokens[i].symbol == sLParen || tokens[i].symbol == sLBracket ) && file->mates[i] > 0 ) {
				i = file->mates[i] + 1;
				continue;
			}
			if ( tokens[i].symbol == sLess && i > begin && tokens[i - 1].kind == T_ID ) {
				int depth = 0;		/* the arguments of a template: TMap<A, B> name */

				for ( ; i < end; i++ ) {
					if ( tokens[i].symbol == sLess ) {
						depth++;
					} else if ( tokens[i].symbol == sGreater ) {
						depth--;
					} else if ( tokens[i].symbol == sShiftRight ) {
						depth -= 2;
					}
					if ( depth <= 0 ) {
						break;
					}
				}
			} else if ( tokens[i].kind == T_ID ) {
				name = i;
			}
			i++;
		}
		declEnd = i;
		while ( i < end && tokens[i].symbol != sComma ) {
			i = ( tokens[i].symbol == sLParen || tokens[i].symbol == sLBrace || tokens[i].symbol == sLBracket )
				&& file->mates[i] > 0 ? file->mates[i] + 1 : i + 1;
		}
		i++;
		if ( name < 0 || ( IsTypeKeyword( &tokens[name] ) && !IsTypeName( tokens[name].symbol ) )
			|| ( IsTypeName( tokens[name].symbol ) && ( name == begin || !EndsType( &tokens[name - 1] ) ) ) ) {
			continue;
		}
		symbol = tokens[name].symbol;
		if ( QualifierBefore( tokens, begin, name ) >= 0 ) {
			symbol = FunctionName( tokens, begin, name + 1 );	/* a static member: UObject::GObjObjects */
			if ( !symbol ) {
				continue;
			}
		}
		node = AddNode( N_GLOBAL, symbol, fileIndex, tokens[name].line, begin, end,
			( isExtern ? NF_EXTERN : 0 ) | ( isStatic ? NF_STATIC : 0 ) );
		nodes[node].hashBegin = begin;
		nodes[node].hashEnd = declEnd;
		nodes[node].nameToken = name;
		for ( t = begin; t + 1 < name && body < 0 && !nodes[node].typeKeyword; t++ ) {
			if ( tokens[t + 1].kind == T_ID ) {
				nodes[node].typeKeyword = tokens[t].symbol == sClass ? 1
					: tokens[t].symbol == sStruct || tokens[t].symbol == sUnion ? 2 : 0;
			}
		}
		if ( base < 0 ) {
			base = name;
			while ( base > begin && ( tokens[base - 1].symbol == sStar || tokens[base - 1].symbol == sConst
				|| tokens[base - 1].symbol == sLParen || tokens[base - 1].symbol == sAmp ) ) {
				base--;
			}
		} else {
			nodes[node].skipBegin = base;
			nodes[node].skipEnd = first;
		}
		nodes[node].bodyHash = DeclarationHash( &nodes[node], tokens, 0 );
		CheckName( fileIndex, tokens[name].line, node, "global", Text( &tokens[name] ) );
		/* with an initialiser it is the definition: a const has external linkage only so */
		if ( isExtern && !file->isHeader && !( declEnd < end && tokens[declEnd].symbol == sAssign ) ) {
			Report( fileIndex, tokens[name].line, RULE_R2, node,
				Format( "`extern` of global `%s` in a source file: declare it once, in a header", Text( &tokens[name] ) ) );
		}
		for ( declEnd = begin; declEnd < end; declEnd++ ) {
			if ( tokens[declEnd].symbol == sVolatile
				&& !( ( file->lineFlags[tokens[name].line] | file->lineFlags[tokens[name].line - 1] ) & LF_VOLATILE_NOTE ) ) {
				Report( fileIndex, tokens[name].line, RULE_R17, node,
					Format( "`volatile` global `%s` without a `// volatile: <evidence>` note", Text( &tokens[name] ) ) );
				break;
			}
		}
	}
}

/* True for a macro that spells the start of an extern declaration: "#define API extern". */
static int IsExternMacro( int fileIndex, const token_t *token ) {
	macro_t *macro;
	int macroFile, node;

	for ( node = symbolFirstNode[token->symbol]; node >= 0 && nodes[node].kind != N_MACRO; node = nodes[node].nextSameName ) {
	}
	return token->kind == T_ID && node >= 0 && FindMacro( token->symbol, fileIndex, &macro, &macroFile )
		&& macro->numParams < 0 && macro->begin < macro->end
		&& files[macroFile].macroTokens[macro->begin].symbol == sExtern;
}

/* Adds the nodes of one file-scope declaration in [begin, end) that ends in ";". */
static void AddDeclaration( int fileIndex, int begin, int end ) {
	file_t *file = &files[fileIndex];
	const token_t *tokens = file->tokens;
	int isExtern = 0, isTypedef = 0, isStatic = 0;
	int paren, i, node;

	if ( begin >= end ) {
		return;
	}
	for ( i = begin; i < end; i++ ) {
		if ( tokens[i].symbol == sExtern || IsExternMacro( fileIndex, &tokens[i] ) ) {
			isExtern = 1;
		} else if ( tokens[i].symbol == sTypedef ) {
			isTypedef = 1;
		} else if ( tokens[i].symbol == sStatic ) {
			isStatic = 1;
		}
	}
	if ( isExtern && begin + 1 < end && tokens[begin + 1].kind == T_STR ) {
		begin += 2;		/* extern "C" declaration */
	}
	if ( isTypedef ) {
		AddTypedef( fileIndex, begin, end );
		return;
	}
	/* "using namespace N" and "extern template class T<int>" declare no name of their own */
	if ( tokens[begin].symbol == sUsing || ( isExtern && begin + 1 < end && tokens[begin + 1].symbol == sTemplate ) ) {
		return;
	}
	if ( ( tokens[begin].symbol == sStruct || tokens[begin].symbol == sClass || tokens[begin].symbol == sUnion )
		&& SkipAttributes( tokens, file->mates, begin + 1, end ) == end - 1 && tokens[end - 1].kind == T_ID ) {
		node = AddNode( N_FORWARD, tokens[end - 1].symbol, fileIndex, tokens[begin].line, begin, end, 0 );
		nodes[node].keyword = tokens[begin].symbol;
		MarkTypeName( tokens[end - 1].symbol, file->scope );
		return;
	}
	paren = DeclaratorParen( tokens, file->mates, begin, end );
	if ( paren >= 0 ) {
		int name = FunctionName( tokens, begin, paren );

		if ( name ) {
			node = AddNode( N_PROTOTYPE, name, fileIndex, tokens[begin].line, begin, end,
				( isExtern ? NF_EXTERN : 0 ) | ( isStatic ? NF_STATIC : 0 ) );
			nodes[node].bodyHash = HashTokens( tokens, begin, end, 0 );
		}
		return;
	}
	AddVariables( fileIndex, begin, -1, end, isExtern, isStatic );
}

/* Adds a type node for "struct name { ... }" whose body opens at `open`. */
static void AddType( int fileIndex, int begin, int open, int end ) {
	file_t *file = &files[fileIndex];
	const token_t *tokens = file->tokens;
	int keyword = 0, name = 0, i, node;
	int close = file->mates[open];
	int qualifier = 0;
	unsigned specialHash = 0;

	for ( i = begin; i < open; i++ ) {
		int symbol = tokens[i].symbol;

		if ( symbol == sStruct || symbol == sClass || symbol == sUnion || symbol == sEnum ) {
			keyword = symbol;
			i = SkipToTag( tokens, file->mates, i + 1, open ) - 1;
			if ( i + 1 < open && tokens[i + 1].kind == T_ID ) {
				int last = i + 1;

				while ( last + 2 < open && tokens[last + 1].symbol == sScope && tokens[last + 2].kind == T_ID ) {
					last += 2;
				}
				if ( last > i + 1 ) {
					qualifier = i + 1;
				}
				name = tokens[last].symbol;
				if ( last + 1 < open && tokens[last + 1].symbol == sLess ) {
					/* template <> class TArray<BYTE>: a type of its own, not another TArray */
					int depth = 0, to = last + 1;

					for ( ; to < open; to++ ) {
						depth += tokens[to].symbol == sLess;
						depth -= tokens[to].symbol == sGreater ? 1 : tokens[to].symbol == sShiftRight ? 2 : 0;
						if ( depth <= 0 ) {
							break;
						}
					}
					specialHash = HashTokens( tokens, last + 1, to + 1, 0 );
				}
			}
			break;
		}
	}
	if ( tokens[begin].symbol != sTypedef && close + 1 < end ) {
		/* struct tag { } name; also declares the variable */
		int isStatic = 0;

		for ( i = begin; i < open; i++ ) {
			isStatic |= tokens[i].symbol == sStatic;
		}
		AddVariables( fileIndex, begin, open, end, 0, isStatic );
	}
	if ( !name && tokens[begin].symbol == sTypedef ) {
		/* an anonymous body takes the name declared after it: typedef struct { } name_t; */
		for ( i = close + 1; i < end; i++ ) {
			if ( tokens[i].kind == T_ID ) {
				name = tokens[i].symbol;
			}
		}
	}
	if ( !name ) {
		return;
	}
	node = AddNode( N_TYPE, name, fileIndex, tokens[begin].line, begin, end, 0 );
	nodes[node].qualifier = qualifier;
	nodes[node].keyword = keyword;
	nodes[node].specialHash = specialHash;
	nodes[node].hashBegin = open;
	nodes[node].hashEnd = close + 1;
	/* members spelled in a file of their own are part of the body */
	for ( i = 0; i < file->numIncludes; i++ ) {
		if ( file->includeAt[i] > open && file->includeAt[i] <= close ) {
			nodes[node].fragmentHash = ( nodes[node].fragmentHash ^ (unsigned)( file->includeAt[i] - open ) ) * 16777619u;
			nodes[node].fragmentHash = ( nodes[node].fragmentHash ^ (unsigned)file->includes[i] ) * 16777619u;
		}
	}
	nodes[node].bodyHash = DeclarationHash( &nodes[node], tokens, 0 );
	MarkTypeName( name, file->scope || qualifier );
	CheckName( fileIndex, tokens[begin].line, node, "type", symbolText[name] );
	if ( keyword != sEnum ) {
		ScanMembers( fileIndex, tokens, file->mates, open + 1, close, node, 0 );
	}
	/* typedef struct tag { } name_t; also declares name_t */
	if ( tokens[begin].symbol == sTypedef ) {
		for ( i = close + 1; i < end; i++ ) {
			if ( tokens[i].kind == T_ID && tokens[i].symbol != name ) {
				int alias = AddNode( N_TYPE, tokens[i].symbol, fileIndex, tokens[i].line, begin, end, 0 );

				nodes[alias].keyword = sTypedef;
				nodes[alias].bodyHash = nodes[node].bodyHash;
				nodes[alias].hashBegin = nodes[node].hashBegin;
				nodes[alias].hashEnd = nodes[node].hashEnd;
				nodes[alias].fragmentHash = nodes[node].fragmentHash;
				MarkTypeName( tokens[i].symbol, file->scope );
			}
		}
	}
}

/* True when a function-like macro expands to whole declarations, so that its
   invocation at file scope needs no ";". A macro that ends in another macro's
   invocation is as complete as that one. */
static int MacroEndsDeclaration( const macro_t *macro, int macroFile, int fromFile, int depth ) {
	const token_t *body = files[macroFile].macroTokens;
	const int *mates = files[macroFile].macroMates;
	int last = macro->end - 1;
	macro_t *inner;
	int innerFile;

	if ( last < macro->begin || body[last].symbol == sSemi || body[last].symbol == sRBrace ) {
		return 1;
	}
	if ( body[last].symbol != sRParen || mates[last] <= macro->begin || depth > 8 ) {
		return 0;
	}
	last = mates[last] - 1;
	return body[last].kind == T_ID && FindMacro( body[last].symbol, fromFile, &inner, &innerFile )
		&& inner->numParams >= 0 && MacroEndsDeclaration( inner, innerFile, fromFile, depth + 1 );
}

/* An old-style definition puts the parameter types between ")" and "{":
   int f( a, b ) int a; char *b; {. Returns the "{" when the declaration that ends at
   `semi` is the start of one, or -1. */
static int OldStyleBody( const token_t *tokens, const int *mates, int begin, int semi, int count ) {
	int paren = DeclaratorParen( tokens, mates, begin, semi );
	int i;

	if ( paren < 0 || mates[paren] < 0 || mates[paren] + 1 >= semi || tokens[mates[paren] + 1].kind != T_ID
		|| tokens[mates[paren] + 1].symbol == sConst || tokens[begin].symbol == sTypedef ) {
		return -1;
	}
	for ( i = paren + 1; i < mates[paren]; i++ ) {
		/* only the bare parameter names, separated by commas */
		if ( ( i - paren ) % 2 ? tokens[i].kind != T_ID : tokens[i].symbol != sComma ) {
			return -1;
		}
	}
	if ( i == paren + 1 ) {
		return -1;
	}
	for ( i = semi; i < count && tokens[i].symbol != sLBrace; i++ ) {
		if ( tokens[i].symbol == sSemi && i + 1 < count && tokens[i + 1].kind != T_ID && tokens[i + 1].symbol != sLBrace ) {
			return -1;
		}
	}
	return i < count && mates[i] > 0 && tokens[i - 1].symbol == sSemi ? i : -1;
}

/* Spells the name a macro builds from body tokens [first, last]: parameters are
   replaced by their arguments and "##" joins the pieces. */
static int PastedName( const token_t *body, int first, int last, const macro_t *macro, const token_t *tokens,
	int args[16][2], int numArgs ) {
	char name[512];
	int j;

	name[0] = 0;
	for ( j = first; j <= last; j++ ) {
		int k, param = -1;

		if ( body[j].symbol == sPaste ) {
			continue;
		}
		for ( k = 0; k < macro->numParams; k++ ) {
			if ( macro->params[k] == body[j].symbol ) {
				param = k;
			}
		}
		if ( param >= 0 && param < numArgs ) {
			for ( k = args[param][0]; k < args[param][1]; k++ ) {
				if ( strlen( name ) + strlen( Text( &tokens[k] ) ) + 1 < sizeof( name ) ) {
					strcat( name, Text( &tokens[k] ) );
				}
			}
		} else if ( strlen( name ) + strlen( Text( &body[j] ) ) + 1 < sizeof( name ) ) {
			strcat( name, Text( &body[j] ) );
		}
	}
	return name[0] ? InternString( name ) : 0;
}

/* Hashes a macro body range as it expands for one invocation. */
static unsigned HashExpansion( const token_t *body, int first, int last, const macro_t *macro, const token_t *tokens,
	int args[16][2], int numArgs ) {
	unsigned hash = 2166136261u;
	int j;

	for ( j = first; j <= last; j++ ) {
		int piece = PastedName( body, j, j, macro, tokens, args, numArgs );
		const char *p;

		for ( p = piece ? symbolText[piece] : ""; *p; p++ ) {
			hash = ( hash ^ (unsigned char)*p ) * 16777619u;
		}
		hash = ( hash ^ ' ' ) * 16777619u;
	}
	return hash;
}

/* Adds what one file-scope macro invocation defines: every "name(...) {" function
   and every "struct name {" type in the macro's replacement list, with the
   arguments pasted into the names. Each node also refers to every pasted name. */
static void AddGenerated( int fileIndex, int begin, int end, const macro_t *macro, int macroFile ) {
	file_t *file = &files[fileIndex];
	const token_t *tokens = file->tokens;
	const token_t *body = files[macroFile].macroTokens;
	const int *bodyMates = files[macroFile].macroMates;
	int args[16][2];
	int created[64];
	int numArgs = 0, numCreated = 0;
	int i, j, depth = 0;

	/* split the invocation's arguments at top-level commas */
	args[0][0] = begin + 2;
	for ( i = begin + 2; i < end - 1 && numArgs < 15; i++ ) {
		if ( ( tokens[i].symbol == sLParen || tokens[i].symbol == sLBracket ) && file->mates[i] > 0 ) {
			i = file->mates[i];
		} else if ( tokens[i].symbol == sComma ) {
			args[numArgs][1] = i;
			args[++numArgs][0] = i + 1;
		}
	}
	args[numArgs++][1] = end - 1;

	for ( i = macro->begin; i < macro->end; i++ ) {
		int symbol = body[i].symbol;

		if ( symbol == sLBrace ) {
			depth++;
		} else if ( symbol == sRBrace ) {
			depth--;
		} else if ( depth == 0 && ( symbol == sStruct || symbol == sClass || symbol == sUnion )
			&& i + 1 < macro->end && body[i + 1].kind == T_ID ) {
			int last = i + 1;

			while ( last + 2 < macro->end && body[last + 1].symbol == sPaste ) {
				last += 2;
			}
			if ( last + 1 < macro->end && body[last + 1].symbol == sLBrace && bodyMates[last + 1] > 0 ) {
				int name = PastedName( body, i + 1, last, macro, tokens, args, numArgs );

				if ( name && numCreated < 64 ) {
					j = AddNode( N_TYPE, name, fileIndex, tokens[begin].line, begin, end, NF_GENERATED );
					nodes[j].keyword = symbol;
					nodes[j].bodyHash = HashExpansion( body, last + 1, bodyMates[last + 1], macro, tokens, args, numArgs );
					MarkTypeName( name, file->scope );
					created[numCreated++] = j;
				}
				i = bodyMates[last + 1];
			}
		} else if ( depth == 0 && symbol == sLParen && bodyMates[i] > 0 && bodyMates[i] + 1 < macro->end
			&& body[bodyMates[i] + 1].symbol == sLBrace && i > macro->begin && body[i - 1].kind == T_ID ) {
			int first = i - 1;
			int name;

			while ( first - 2 >= macro->begin && body[first - 1].symbol == sPaste ) {
				first -= 2;
			}
			name = PastedName( body, first, i - 1, macro, tokens, args, numArgs );
			if ( name && numCreated < 64 ) {
				j = AddNode( N_FUNCTION, name, fileIndex, tokens[begin].line, begin, end, NF_GENERATED );
				nodes[j].numParams = -1;
				CheckName( fileIndex, tokens[begin].line, j, "function", symbolText[name] );
				created[numCreated++] = j;
			}
			i = bodyMates[i];
		}
	}
	/* a pasted name such as package_##Package never appears as a token of its own */
	for ( i = macro->begin; i + 2 < macro->end; i++ ) {
		int last = i;
		int name;

		if ( body[i].kind != T_ID || body[i + 1].symbol != sPaste ) {
			continue;
		}
		while ( last + 2 < macro->end && body[last + 1].symbol == sPaste ) {
			last += 2;
		}
		name = PastedName( body, i, last, macro, tokens, args, numArgs );
		for ( j = 0; name && j < numCreated; j++ ) {
			AddRef( created[j], name );
		}
		i = last;
	}
}

/* Finds the files that are only ever included inside braces: a class whose members sit
   in a file of their own, or shared statements of a function body. Nothing in such a
   file is a file-scope declaration. */
static void FindFragments( int firstFile ) {
	unsigned char *atFileScope = Alloc( (size_t)numFiles + 1 );
	int i, j;

	for ( i = firstFile; i < numFiles; i++ ) {
		const file_t *file = &files[i];
		const token_t *tokens = file->tokens;

		for ( j = 0; j < file->numIncludes; j++ ) {
			int k = file->includeAt[j] - 1;
			int kind = 0;

			while ( k >= 0 && !kind ) {
				if ( tokens[k].symbol == sRBrace && file->mates[k] >= 0 ) {
					k = file->mates[k];		/* a closed block */
				} else if ( tokens[k].symbol == sLBrace ) {
					int head = k - 1;
					int isType = 0, isScope = 0, hasParen = 0;

					while ( head >= 0 && tokens[head].symbol != sSemi && tokens[head].symbol != sLBrace
						&& tokens[head].symbol != sRBrace ) {
						isType |= tokens[head].symbol == sStruct || tokens[head].symbol == sClass
							|| tokens[head].symbol == sUnion;
						isScope |= tokens[head].symbol == sNamespace || tokens[head].symbol == sExtern;
						hasParen |= tokens[head].symbol == sLParen;
						head--;
					}
					if ( isType && !hasParen ) {
						kind = 1;
					} else if ( !isScope ) {
						kind = 2;
					}
				}
				k--;
			}
			if ( kind ) {
				files[file->includes[j]].fragment = kind;
			} else {
				atFileScope[file->includes[j]] = 1;
			}
		}
	}
	for ( i = firstFile; i < numFiles; i++ ) {
		if ( atFileScope[i] ) {
			files[i].fragment = 0;
		}
	}
	free( atFileScope );
}

/* Checks a fragment as the members or statements it holds. */
static void ParseFragment( int fileIndex ) {
	file_t *file = &files[fileIndex];
	int node = AddNode( N_FRAGMENT, InternString( file->path ), fileIndex, 1, 0, file->numTokens, 0 );

	if ( file->fragment == 1 ) {
		ScanMembers( fileIndex, file->tokens, file->mates, 0, file->numTokens, node, 0 );
	} else {
		ScanCode( fileIndex, file->tokens, file->mates, 0, file->numTokens, node, 0 );
	}
}

/* A type or function refers to the fragments included between its braces. */
static void LinkFragments( int firstNode ) {
	int i, j;

	for ( i = firstNode; i < numNodes; i++ ) {
		const file_t *file = &files[nodes[i].file];

		if ( nodes[i].flags & ( NF_IN_MACRO | NF_GENERATED ) ) {
			continue;
		}
		for ( j = 0; j < file->numIncludes; j++ ) {
			if ( files[file->includes[j]].fragment && file->includeAt[j] > nodes[i].begin
				&& file->includeAt[j] < nodes[i].end ) {
				AddRef( i, InternString( files[file->includes[j]].path ) );
			}
		}
	}
}

static void ParseScope( int fileIndex, int i, int count, int scope );

/* Adds the declaration in [begin, count) whose first "{" is at `j`: a namespace, a
   function, a type or an initialised variable. Returns the token behind it. */
static int AddBraced( int fileIndex, int begin, int j, int count, int scope ) {
	file_t *file = &files[fileIndex];
	const token_t *tokens = file->tokens;
	int paren = DeclaratorParen( tokens, file->mates, begin, j );
	int hasAssign = 0, hasTag = 0;
	int end, k;

	for ( k = begin; k < j; k++ ) {
		int symbol = tokens[k].symbol;

		if ( symbol == sAssign ) {
			hasAssign = 1;
		} else if ( symbol == sStruct || symbol == sClass || symbol == sUnion || symbol == sEnum ) {
			hasTag = 1;
		}
	}
	if ( tokens[begin].symbol == sNamespace ) {
		int child = scope;

		if ( begin + 1 == j ) {
			child = EnterNamespace( scope, 0 );
		} else {
			for ( k = begin + 1; k < j; k++ ) {
				if ( tokens[k].kind == T_ID ) {
					child = EnterNamespace( child, tokens[k].symbol );
				}
			}
		}
		ParseScope( fileIndex, j + 1, file->mates[j], child );
		return file->mates[j] + 1;
	}
	if ( tokens[begin].symbol == sExtern && j == begin + 2 && tokens[begin + 1].kind == T_STR ) {
		ParseScope( fileIndex, j + 1, file->mates[j], scope );
		return file->mates[j] + 1;
	}
	if ( paren >= 0 ) {
		/* DeclaratorParen stops at a "=", so one seen later is a default argument */
		AddFunction( fileIndex, begin, paren, j );
		return file->mates[j] + 1;
	}
	end = file->mates[j] + 1;
	if ( hasTag && !hasAssign ) {
		while ( end < count && tokens[end].symbol != sSemi ) {
			end++;
		}
		AddType( fileIndex, begin, j, end );
		return end + 1;
	}
	/* an initialised global: skip the braces, then declare it */
	while ( end < count && tokens[end].symbol != sSemi ) {
		end = tokens[end].symbol == sLBrace && file->mates[end] > 0 ? file->mates[end] + 1 : end + 1;
	}
	AddDeclaration( fileIndex, begin, end < count ? end : count );
	return end + 1;
}

/* Adds the declarations in a file, a namespace block or an extern "C" block. */
static void ParseScope( int fileIndex, int i, int count, int scope ) {
	file_t *file = &files[fileIndex];
	const token_t *tokens = file->tokens;
	int outerScope = file->scope;

	file->scope = scope;
	while ( i < count ) {
		int begin = i;
		int j = i;
		macro_t *macro;
		int macroFile;

		if ( tokens[i].symbol == sRBrace || tokens[i].symbol == sSemi ) {
			i++;
			continue;
		}
		/* An explicit template instantiation is a declaration, but it does not
		   declare the identifiers used as non-type template arguments. */
		if ( tokens[i].symbol == sTemplate && i + 1 < count && tokens[i + 1].symbol != sLess ) {
			for ( j = i + 1; j < count && tokens[j].symbol != sSemi; j++ ) {
				if ( ( tokens[j].symbol == sLParen || tokens[j].symbol == sLBracket ) && file->mates[j] > 0 ) {
					j = file->mates[j];
				}
			}
			if ( j < count ) {
				i = j + 1;
				continue;
			}
		}
		/* a template header is not part of the declaration it introduces: in
		   "template<class T> class TArray", the class is TArray, not T */
		if ( tokens[i].symbol == sTemplate && i + 1 < count && tokens[i + 1].symbol == sLess ) {
			int depth = 0;

			for ( i++; i < count; i++ ) {
				if ( tokens[i].symbol == sLess ) {
					depth++;
				} else if ( tokens[i].symbol == sGreater ) {
					depth--;
				} else if ( !strcmp( Text( &tokens[i] ), ">>" ) ) {
					depth -= 2;
				}
				if ( depth <= 0 ) {
					i++;
					break;
				}
			}
			continue;
		}
		/* a macro invocation that defines functions needs no ";" */
		if ( tokens[i].kind == T_ID && i + 1 < count && tokens[i + 1].symbol == sLParen && file->mates[i + 1] > 0
			&& FindMacro( tokens[i].symbol, fileIndex, &macro, &macroFile ) && macro->numParams >= 0 ) {
			int close = file->mates[i + 1];
			int k, defines = 0;

			for ( k = macro->begin; k < macro->end; k++ ) {
				if ( files[macroFile].macroTokens[k].symbol == sLBrace ) {
					defines = 1;
				}
			}
			if ( defines ) {
				AddGenerated( fileIndex, i, close + 1, macro, macroFile );
				i = close + 1;
				if ( i < count && tokens[i].symbol == sSemi ) {
					i++;
				}
				continue;
			}
			if ( MacroEndsDeclaration( macro, macroFile, fileIndex, 0 ) ) {
				i = close + 1;
				continue;
			}
		}
		while ( j < count && tokens[j].symbol != sSemi && tokens[j].symbol != sLBrace ) {
			j = ( tokens[j].symbol == sLParen || tokens[j].symbol == sLBracket ) && file->mates[j] > 0
				? file->mates[j] + 1 : j + 1;
		}
		if ( j >= count ) {
			break;
		}
		if ( tokens[j].symbol == sSemi ) {
			int body = OldStyleBody( tokens, file->mates, begin, j, count );

			if ( body >= 0 ) {
				AddFunction( fileIndex, begin, DeclaratorParen( tokens, file->mates, begin, j ), body );
				i = file->mates[body] + 1;
				continue;
			}
			AddDeclaration( fileIndex, begin, j );
			i = j + 1;
			continue;
		}
		if ( file->mates[j] < 0 ) {
			break;		/* unbalanced: stop rather than guess */
		}
		if ( j - 2 > begin && tokens[j].symbol == sLBrace && tokens[j - 1].kind == T_STR && tokens[j - 2].symbol == sExtern ) {
			begin = j - 2;		/* text no build compiles may stand before extern "C" { */
		}
		i = AddBraced( fileIndex, begin, j, count, scope );
		/* "#ifdef V", "class A {", "#else", "struct A {", "#endif": the second head has the same body */
		for ( ; file->alternates[j]; j = file->alternates[j] ) {
			int k, second = file->alternates[j];

			for ( k = 0; k < file->numBranches && file->branches[k].token <= file->alternates[j]; k++ ) {
				if ( file->branches[k].kind == BRANCH_ELSE ) {
					second = file->branches[k].token;
				}
			}
			AddBraced( fileIndex, second, file->alternates[j], count, scope );
		}
	}
	file->scope = outerScope;
}

/* The qualifier of an out-of-line definition may be declared in a header
   parsed after the source. Resolve it once all named namespaces are known. */
static void ResolveTypeScopes( int firstNode ) {
	int i;

	for ( i = firstNode; i < numNodes; i++ ) {
		node_t *node = &nodes[i];
		const token_t *tokens = files[node->file].tokens;
		int name = node->qualifier, scope;

		if ( !name ) {
			continue;
		}
		while ( name + 2 < node->end && tokens[name + 1].symbol == sScope ) {
			name += 2;
		}
		scope = QualifiedNamespace( tokens, node->qualifier, name, node->scope );
		if ( scope < 0 ) {
			/* A qualified nested class has its own enclosing name as well. */
			int part;

			scope = node->scope;
			for ( part = node->qualifier; part < name; part += 2 ) {
				scope = EnterNamespace( scope, tokens[part].symbol );
			}
		}
		node->scope = scope;
	}
}

/* Adds a node for each macro and runs the code checks on its replacement list. */
static void ParseMacros( int fileIndex ) {
	file_t *file = &files[fileIndex];
	int i, j;

	for ( i = 0; i < file->numMacros; i++ ) {
		macro_t *macro = &file->macros[i];

		macro->node = AddNode( N_MACRO, macro->name, fileIndex, macro->line, macro->begin, macro->end, NF_IN_MACRO );
		ScanCode( fileIndex, file->macroTokens, file->macroMates, macro->begin, macro->end, macro->node, 1 );
		for ( j = macro->begin; j + 1 < macro->end; j++ ) {
			int symbol = file->macroTokens[j].symbol;
			int open = j + 1;

			if ( symbol != sStruct && symbol != sClass && symbol != sUnion ) {
				continue;
			}
			while ( open < macro->end && ( file->macroTokens[open].kind == T_ID || file->macroTokens[open].symbol == sPaste ) ) {
				open++;
			}
			if ( open < macro->end && file->macroTokens[open].symbol == sLBrace && file->macroMates[open] > 0 ) {
				ScanMembers( fileIndex, file->macroTokens, file->macroMates, open + 1, file->macroMates[open],
					macro->node, 0 );
				j = file->macroMates[open];
			}
		}
		CheckName( fileIndex, macro->line, macro->node, "macro", symbolText[macro->name] );
	}
}

/* Computes which files each file sees through its includes. */
static void ComputeReach( int firstFile ) {
	int i, changed;

	for ( i = firstFile; i < numFiles; i++ ) {
		files[i].reach = Alloc( (size_t)numFiles );
		files[i].reach[i] = 1;
	}
	do {
		changed = 0;
		for ( i = firstFile; i < numFiles; i++ ) {
			int j, k;

			for ( j = 0; j < files[i].numIncludes; j++ ) {
				const unsigned char *other = files[files[i].includes[j]].reach;

				for ( k = firstFile; k < numFiles; k++ ) {
					if ( other[k] && !files[i].reach[k] ) {
						files[i].reach[k] = 1;
						changed = 1;
					}
				}
			}
		}
	} while ( changed );
}

/* Finds a macro by name among the files `fromFile` includes so far. */
static int FindMacro( int name, int fromFile, macro_t **macro, int *macroFile ) {
	int stack[64];
	unsigned char *seen = Alloc( (size_t)numFiles + 1 );
	int depth = 0, found = 0;

	*macro = NULL;
	*macroFile = fromFile;
	stack[depth++] = fromFile;
	seen[fromFile] = 1;
	while ( depth && !found ) {
		int fileIndex = stack[--depth];
		file_t *file = &files[fileIndex];
		int i;

		for ( i = 0; i < file->numMacros; i++ ) {
			if ( file->macros[i].name == name ) {
				*macro = &file->macros[i];
				*macroFile = fileIndex;
				found = 1;
			}
		}
		for ( i = 0; i < file->numIncludes && depth < 64; i++ ) {
			if ( !seen[file->includes[i]] ) {
				seen[file->includes[i]] = 1;
				stack[depth++] = file->includes[i];
			}
		}
	}
	free( seen );
	return found;
}

/*
===============================================================================

CROSS-FILE CHECKS

===============================================================================
*/

/* True for a macro the compiler defines itself, so that no source has to. */
static int CompilerDefines( int macro, int isCpp ) {
	return macro == sMscVer || macro == sWin32 || macro == sIx86 || ( isCpp && macro == sCplusplus );
}

/* The executables that compile a file with `macro` defined, or without it. */
static unsigned TargetsWithMacro( int fileIndex, int macro, int defined ) {
	static int lastFile = -1, lastMacro;
	static unsigned masks[2];
	int i, node;

	if ( fileIndex != lastFile || macro != lastMacro ) {
		masks[0] = masks[1] = 0;
		for ( i = currentEditionFirstFile; i < numFiles; i++ ) {
			int isDefined;

			if ( files[i].isHeader || files[i].fragment || !files[i].reach[fileIndex] ) {
				continue;
			}
			isDefined = CompilerDefines( macro, EndsWith( files[i].path, ".cpp" ) );
			for ( node = symbolFirstNode[macro]; node >= 0; node = nodes[node].nextSameName ) {
				isDefined |= nodes[node].kind == N_MACRO && nodes[node].file >= currentEditionFirstFile
					&& files[i].reach[nodes[node].file];
			}
			masks[isDefined] |= files[i].targets;
		}
		lastFile = fileIndex;
		lastMacro = macro;
	}
	return masks[defined];
}

/* Works out which spelling of each declaration each executable compiles. A shared header
   declares both programs' variant of a class; they are not each other's conflict. */
static void ResolveVariants( int firstNode ) {
	int i, j, defined;

	for ( i = firstNode; i < numNodes; i++ ) {
		node_t *node = &nodes[i];
		const file_t *file = &files[node->file];
		const token_t *tokens = file->tokens;

		node->variantHash[0] = node->variantHash[1] = node->bodyHash;
		node->variantTargets[0] = file->targets;
		if ( ( node->flags & ( NF_IN_MACRO | NF_GENERATED ) ) || node->end <= node->begin
			|| ( node->kind != N_TYPE && node->kind != N_FORWARD && node->kind != N_GLOBAL ) ) {
			continue;
		}
		for ( j = node->begin; j < node->end && !node->conditional; j++ ) {
			node->conditional = tokens[j].condition < 0 ? -tokens[j].condition : tokens[j].condition;
		}
		if ( !node->conditional ) {
			continue;
		}
		for ( defined = 0; defined < 2; defined++ ) {
			int absent = defined ? -node->conditional : node->conditional;

			node->variantHash[defined] = DeclarationHash( node, tokens, absent );
			node->variantTargets[defined] = tokens[node->begin].condition == absent ? 0
				: TargetsWithMacro( node->file, node->conditional, defined ) & file->targets;
		}
	}
}

/* The executables that compile both declarations; with `differing`, only those where the
   two spell the declaration differently. */
static unsigned CommonTargets( const node_t *a, const node_t *b, int differing ) {
	unsigned common = 0;
	int i, j;

	for ( i = 0; i < 2; i++ ) {
		for ( j = 0; j < 2; j++ ) {
			if ( !differing || a->variantHash[i] != b->variantHash[j] ) {
				common |= a->variantTargets[i] & b->variantTargets[j];
			}
		}
	}
	return common;
}

/* True when two declarations of one name can only be two variables: a `static` one and
   one in an unnamed namespace belong to their own translation unit, and a name in one
   namespace is not the same name in another. */
static int AreSeparateGlobals( const node_t *a, const node_t *b ) {
	return ( ( a->flags | b->flags ) & NF_STATIC ) || a->scope != b->scope
		|| ( a->scope && namespaces[a->scope].internal );
}

/* Unnamed namespaces are shared only in a translation unit that includes both files. */
static unsigned SharedDeclarationTargets( const node_t *a, const node_t *b ) {
	unsigned shared = CommonTargets( a, b, 0 );
	int i;

	if ( shared && a->kind != N_GLOBAL && a->scope && namespaces[a->scope].internal ) {
		unsigned owners = 0;

		for ( i = currentEditionFirstFile; i < numFiles; i++ ) {
			if ( !files[i].isHeader && files[i].reach[a->file] && files[i].reach[b->file] ) {
				owners |= files[i].targets;
			}
		}
		shared &= owners;
	}
	return shared;
}

/* R1: one type name, several files, different bodies; struct/class keyword mismatch.
   R2: one global declared with different types. */
static void CheckDuplicates( int firstNode ) {
	int symbol;

	for ( symbol = 1; symbol < numSymbols; symbol++ ) {
		int node, other;

		for ( node = symbolFirstNode[symbol]; node >= 0; node = nodes[node].nextSameName ) {
			int definitions = 0, distinct = 0, conflict = -1;
			unsigned shared = 0, own = nodes[node].matchMask;
			const char *name;

			if ( node < firstNode ) {
				continue;
			}
			for ( other = symbolFirstNode[symbol]; other >= 0; other = nodes[other].nextSameName ) {
				unsigned common;

				if ( other < firstNode || other == node
					|| ( nodes[other].file == nodes[node].file && nodes[other].kind == nodes[node].kind )
					|| nodes[other].scope != nodes[node].scope ) {
					continue;
				}
				/* two executables are two programs: a declaration conflicts only with
				   one that some unit of the same executable can also see */
				common = SharedDeclarationTargets( &nodes[node], &nodes[other] );
				if ( !common ) {
					continue;
				}
				if ( nodes[node].kind == N_TYPE && nodes[other].kind == N_TYPE ) {
					if ( nodes[node].specialHash != nodes[other].specialHash ) {
						continue;
					}
					definitions++;
					common &= CommonTargets( &nodes[node], &nodes[other], 1 );
					if ( common ) {
						distinct++;
						conflict = other;
						shared |= common;
					}
				} else if ( nodes[node].kind == N_FORWARD && nodes[other].kind == N_TYPE
					&& nodes[other].keyword != sTypedef && nodes[other].keyword != sEnum
					&& ( nodes[node].keyword == sClass ) != ( nodes[other].keyword == sClass ) ) {
					conflict = other;
					distinct = -1;
					shared |= common;
				} else if ( nodes[node].kind == N_GLOBAL && nodes[other].kind == N_GLOBAL ) {
					if ( AreSeparateGlobals( &nodes[node], &nodes[other] ) ) {
						continue;
					}
					/* two stated keywords must agree as well: the compiler decorates
					   "class T *name" and "struct T *name" differently */
					if ( !nodes[node].typeKeyword || !nodes[other].typeKeyword
						|| nodes[node].typeKeyword == nodes[other].typeKeyword ) {
						common &= CommonTargets( &nodes[node], &nodes[other], 1 );
					}
					if ( common ) {
						distinct++;
						conflict = other;
						shared |= common;
					}
				}
			}
			if ( conflict < 0 ) {
				continue;
			}
			name = nodes[node].scope
				? Format( "%s::%s", namespaces[nodes[node].scope].qualified, symbolText[symbol] )
				: symbolText[symbol];
			/* the finding holds only in the executables where both declarations are compiled */
			if ( nodes[node].kind == N_GLOBAL ) {
				nodes[node].r2Targets |= shared;
			} else {
				nodes[node].r1Targets |= shared;
			}
			if ( nodes[node].kind == N_TYPE ) {
				Report( nodes[node].file, nodes[node].line, RULE_R1, node,
					Format( "type `%s` has %d other definitions, %d with a different body (one in %s)",
						name, definitions, distinct, files[nodes[conflict].file].path ) );
			} else if ( nodes[node].kind == N_FORWARD ) {
				Report( nodes[node].file, nodes[node].line, RULE_R1, node,
					Format( "`%s %s` is declared with the other keyword in %s", symbolText[nodes[node].keyword],
						name, files[nodes[conflict].file].path ) );
			} else {
				Report( nodes[node].file, nodes[node].line, RULE_R2, node,
					Format( "global `%s` is declared with a different type in %s", name,
						files[nodes[conflict].file].path ) );
			}
			nodes[node].matchMask = own;
		}
	}
}

/* R25: a prototype written in a source file for a function defined elsewhere. */
static void CheckLocalPrototypes( int firstNode ) {
	int node;

	for ( node = firstNode; node < numNodes; node++ ) {
		int other, definedHere = 0;

		if ( nodes[node].kind != N_PROTOTYPE || files[nodes[node].file].isHeader || ( nodes[node].flags & NF_STATIC ) ) {
			continue;
		}
		for ( other = symbolFirstNode[nodes[node].name]; other >= 0; other = nodes[other].nextSameName ) {
			if ( nodes[other].kind == N_FUNCTION && nodes[other].file == nodes[node].file ) {
				definedHere = 1;
			}
		}
		if ( !definedHere ) {
			Report( nodes[node].file, nodes[node].line, RULE_R25, node,
				Format( "prototype of `%s` in a source file: it belongs in a header", symbolText[nodes[node].name] ) );
		}
	}
}

/*
===============================================================================

JSON

A small reader for the unit manifests.

===============================================================================
*/

typedef enum { J_NULL, J_BOOL, J_NUMBER, J_STRING, J_ARRAY, J_OBJECT } jsonKind_t;

typedef struct json_s {
	int kind;				/* jsonKind_t */
	char *string;			/* J_STRING, and the key of an object member */
	char *key;
	double number;
	struct json_s *child;	/* first element or member */
	struct json_s *next;
} json_t;

static const char *jsonAt;

static void JsonSkipSpace( void ) {
	while ( *jsonAt == ' ' || *jsonAt == '\t' || *jsonAt == '\n' || *jsonAt == '\r' ) {
		jsonAt++;
	}
}

/* Reads a string; escapes other than \" and \\ are kept as written. */
static char *JsonString( void ) {
	const char *start = ++jsonAt;
	char *out, *o;

	while ( *jsonAt && *jsonAt != '"' ) {
		jsonAt += *jsonAt == '\\' && jsonAt[1] ? 2 : 1;
	}
	out = o = Alloc( (size_t)( jsonAt - start ) + 1 );
	while ( start < jsonAt ) {
		if ( *start == '\\' && ( start[1] == '"' || start[1] == '\\' || start[1] == '/' ) ) {
			start++;
		}
		*o++ = *start++;
	}
	if ( *jsonAt == '"' ) {
		jsonAt++;
	}
	return out;
}

static json_t *JsonValue( void ) {
	json_t *value = Alloc( sizeof( *value ) );
	json_t **tail = &value->child;

	JsonSkipSpace();
	if ( *jsonAt == '{' || *jsonAt == '[' ) {
		char close = *jsonAt == '{' ? '}' : ']';

		value->kind = *jsonAt == '{' ? J_OBJECT : J_ARRAY;
		jsonAt++;
		JsonSkipSpace();
		while ( *jsonAt && *jsonAt != close ) {
			char *key = NULL;
			json_t *item;

			if ( value->kind == J_OBJECT ) {
				if ( *jsonAt != '"' ) {
					Fatal( "malformed JSON object" );
				}
				key = JsonString();
				JsonSkipSpace();
				if ( *jsonAt == ':' ) {
					jsonAt++;
				}
			}
			item = JsonValue();
			item->key = key;
			*tail = item;
			tail = &item->next;
			JsonSkipSpace();
			if ( *jsonAt == ',' ) {
				jsonAt++;
			}
			JsonSkipSpace();
		}
		if ( *jsonAt ) {
			jsonAt++;
		}
	} else if ( *jsonAt == '"' ) {
		value->kind = J_STRING;
		value->string = JsonString();
	} else if ( !strncmp( jsonAt, "true", 4 ) || !strncmp( jsonAt, "false", 5 ) ) {
		value->kind = J_BOOL;
		value->number = *jsonAt == 't';
		jsonAt += *jsonAt == 't' ? 4 : 5;
	} else if ( !strncmp( jsonAt, "null", 4 ) ) {
		jsonAt += 4;
	} else {
		char *end;

		value->kind = J_NUMBER;
		value->number = strtod( jsonAt, &end );
		if ( end == jsonAt ) {
			Fatal( "malformed JSON value" );
		}
		jsonAt = end;
	}
	return value;
}

static json_t *JsonParseFile( const char *path ) {
	int length;
	char *text = ReadFile( path, &length );

	if ( !text ) {
		Fatal( "cannot read %s", path );
	}
	jsonAt = text;
	return JsonValue();
}

static json_t *JsonMember( const json_t *object, const char *key ) {
	json_t *member;

	for ( member = object && object->kind == J_OBJECT ? object->child : NULL; member; member = member->next ) {
		if ( !strcmp( member->key, key ) ) {
			return member;
		}
	}
	return NULL;
}

/*
===============================================================================

UNITS

===============================================================================
*/

typedef struct {
	char id[96];
	int numFunctions, numBytes;				/* units with a byte receipt */
	int verifiedFunctions, verifiedBytes;	/* ... and reviewed compiler evidence */
	int ruleFunctions, ruleBytes;			/* verified, and every [match] rule passes */
	int candidateRuleFunctions, candidateRuleBytes;
	int pendingFunctions[NUM_MATCH_RULES], pendingBytes[NUM_MATCH_RULES];
	int byFunction, byClass, byFile;		/* how each unit's source was found */
	int sharedFunctions, sharedUnits, sharedBytes;	/* one source function, several addresses */
	int helperFunctions, helperBytes;		/* units whose source reaches an original assembly helper */
} targetTotals_t;

/* A unit whose source reaches an original assembly helper (R18): counted, and listed. */
typedef struct {
	int target;
	const char *unit;
	const char *helpers;	/* "src/file.h:Name", more than one separated by a space */
	int bytes, isPending;
} helperUse_t;

/* A source function that several units of one target are rebuilt from. */
typedef struct {
	int key;				/* symbol: the source path, a space, the rebuilt symbol */
	int target;
	int units, bytes;
} sharedSource_t;

static targetTotals_t *targets;
static int numTargets, targetCapacity;
static sharedSource_t *sharedSources;
static int numSharedSources, sharedSourceCapacity;
static helperUse_t *helperUses;
static int numHelperUses, helperUseCapacity;
static int *helpersReached;		/* nodes: the listed helpers the closure being collected came to */
static int numHelpersReached, helpersReachedCapacity;
static int closureStamp;
static FILE *unitsOut;
static const char *explainUnit;

/* Counts a unit against the source function it is rebuilt from (R34). Retail keeps
   one function per address, so a source function matched at several addresses
   stands for several original functions. */
static void CountSharedSource( targetTotals_t *totals, const char *source, const char *symbol, int bytes ) {
	int key = InternString( Format( "%s %s", source, symbol ) );
	int target = (int)( totals - targets );
	int i;

	for ( i = numSharedSources - 1; i >= 0; i-- ) {
		if ( sharedSources[i].key == key && sharedSources[i].target == target ) {
			break;
		}
	}
	if ( i < 0 ) {
		sharedSources = Grow( sharedSources, &sharedSourceCapacity, numSharedSources + 1, sizeof( *sharedSources ) );
		i = numSharedSources++;
		sharedSources[i].key = key;
		sharedSources[i].target = target;
	}
	sharedSources[i].units++;
	sharedSources[i].bytes += bytes;
	if ( sharedSources[i].units == 2 ) {
		totals->sharedFunctions++;
		totals->sharedUnits += 2;
		totals->sharedBytes += sharedSources[i].bytes;
	} else if ( sharedSources[i].units > 2 ) {
		totals->sharedUnits++;
		totals->sharedBytes += bytes;
	}
}

/* A decorated name while it is read. */
typedef struct {
	const char *at;
	char keys[10][256];			/* the names a digit refers back to, as the symbol spells them */
	char names[10][128];		/* ... and as the source does */
	int numNames;
	int types[32];				/* the types its arguments and parameters name, qualified */
	int numTypes;
	int depth;
} mangled_t;

static int ReadQualified( mangled_t *m, char *out, size_t size );
static int SkipType( mangled_t *m );

/* Takes one character; a symbol that ends too early gives 0 again and again. */
static char NextChar( mangled_t *m ) {
	return *m->at ? *m->at++ : 0;
}

/* Skips a number: 0 to 9 for 1 to 10, or hexadecimal digits A to P up to "@". */
static int SkipNumber( mangled_t *m ) {
	if ( *m->at == '?' ) {
		NextChar( m );
	}
	if ( isdigit( (unsigned char)*m->at ) ) {
		NextChar( m );
		return 1;
	}
	while ( *m->at >= 'A' && *m->at <= 'P' ) {
		NextChar( m );
	}
	return NextChar( m ) == '@';
}

/* Skips a calling convention, a return type and a parameter list. Returns the number
   of parameters, or -1. */
static int SkipFunction( mangled_t *m ) {
	int count = 0;

	if ( !*m->at ) {
		return -1;
	}
	NextChar( m );
	if ( *m->at == '@' ) {
		NextChar( m );		/* a constructor or a destructor returns nothing */
	} else if ( !SkipType( m ) ) {
		return -1;
	}
	if ( *m->at == 'X' ) {
		NextChar( m );
	} else {
		while ( *m->at != '@' && *m->at != 'Z' ) {
			if ( !SkipType( m ) ) {
				return -1;
			}
			count++;
		}
		NextChar( m );
	}
	if ( *m->at == 'Z' ) {
		NextChar( m );
	}
	return count;
}

/* Reads the name of a type and keeps it: what a template is built for shows in its
   arguments, and with a compiler that leaves those out of the symbol, in its parameters. */
static int ReadType( mangled_t *m ) {
	char name[512];

	if ( !ReadQualified( m, name, sizeof( name ) ) ) {
		return 0;
	}
	if ( m->numTypes < 32 ) {
		m->types[m->numTypes++] = InternString( name );
	}
	return 1;
}

/* Skips one encoded type. Returns 0 on a form this reader does not know. */
static int SkipType( mangled_t *m ) {
	char c = *m->at;
	int count;

	if ( !c || m->depth > 32 ) {
		return 0;
	}
	NextChar( m );
	if ( isdigit( (unsigned char)c ) || ( c >= 'C' && c <= 'O' && c != 'L' ) || c == 'X' ) {
		return 1;
	}
	switch ( c ) {
	case '_':
		return NextChar( m ) != 0;
	case '?':		/* a class returned by value, with its const bits */
		NextChar( m );
		return SkipType( m );
	case 'W':		/* an enum, with its size */
		NextChar( m );
		return ReadType( m );
	case 'T':
	case 'U':
	case 'V':
		return ReadType( m );
	case 'Y':
		count = isdigit( (unsigned char)*m->at ) ? *m->at - '0' + 1 : 0;
		if ( !count || !SkipNumber( m ) ) {
			return 0;
		}
		while ( count-- ) {
			if ( !SkipNumber( m ) ) {
				return 0;
			}
		}
		return SkipType( m );
	case 'A':
	case 'B':
	case 'P':
	case 'Q':
	case 'R':
	case 'S':
		c = NextChar( m );
		if ( c == '6' ) {
			return SkipFunction( m ) >= 0;
		}
		if ( c == '8' ) {
			if ( !ReadType( m ) || !*m->at ) {
				return 0;
			}
			NextChar( m );
			return SkipFunction( m ) >= 0;
		}
		if ( c >= 'Q' && c <= 'T' && !ReadType( m ) ) {
			return 0;
		}
		return ( ( c >= 'A' && c <= 'D' ) || ( c >= 'Q' && c <= 'T' ) ) && SkipType( m );
	}
	return 0;
}

/* Enters a name into the table digits refer to. */
static void KeepName( mangled_t *m, const char *key, size_t length, const char *name ) {
	int i;

	if ( m->numNames == 10 || length >= sizeof( m->keys[0] ) ) {
		return;
	}
	for ( i = 0; i < m->numNames; i++ ) {
		if ( strlen( m->keys[i] ) == length && !memcmp( m->keys[i], key, length ) ) {
			return;
		}
	}
	memcpy( m->keys[m->numNames], key, length );
	m->keys[m->numNames][length] = 0;
	strcpy( m->names[m->numNames++], name );
}

/* Reads one part of a qualified name into `part`, without template arguments. */
static int ReadPart( mangled_t *m, char *part, size_t size ) {
	const char *start = m->at;
	const char *end;

	if ( isdigit( (unsigned char)*start ) ) {
		NextChar( m );
		if ( *start - '0' >= m->numNames ) {
			return 0;
		}
		strcpy( part, m->names[*start - '0'] );
		return 1;
	}
	if ( start[0] == '?' && start[1] == '$' ) {
		mangled_t *inner = Alloc( sizeof( *inner ) );		/* the arguments count their own names */
		int ok;

		inner->at = start + 2;
		inner->depth = m->depth + 1;
		inner->numTypes = m->numTypes;
		memcpy( inner->types, m->types, sizeof( m->types ) );
		if ( *inner->at == '@' ) {
			inner->at++;		/* "name@?$@args@@": a compiler's other spelling of "?$name@args@" */
			part[0] = 0;
			ok = 1;
		} else {
			ok = m->depth < 16 && ReadPart( inner, part, size );
		}
		while ( ok && *inner->at != '@' ) {
			if ( inner->at[0] == '$' && inner->at[1] == '0' ) {
				inner->at += 2;
				ok = SkipNumber( inner );
			} else if ( inner->at[0] == '$' && inner->at[1] == '1' && inner->at[2] == '?' ) {
				char object[512];		/* the address of a variable: its name, "3", its type and const bits */

				inner->at += 3;
				ok = ReadQualified( inner, object, sizeof( object ) ) && NextChar( inner ) == '3'
					&& SkipType( inner ) && NextChar( inner );
			} else {
				ok = SkipType( inner );
			}
		}
		if ( ok ) {
			m->at = inner->at + 1;
			m->numTypes = inner->numTypes;
			memcpy( m->types, inner->types, sizeof( m->types ) );
			KeepName( m, start, (size_t)( m->at - start ), part );
		}
		free( inner );
		return ok;
	}
	end = strchr( start, '@' );
	if ( !end || end == start || (size_t)( end - start ) >= size || ( *start == '?' && start[1] != 'A' ) ) {
		return 0;
	}
	memcpy( part, start, (size_t)( end - start ) );
	part[end - start] = 0;
	m->at = end + 1;
	KeepName( m, start, (size_t)( end - start ), part );
	return 1;
}

/* Reads "Inner@Outer@@" as "Outer::Inner". */
static int ReadQualified( mangled_t *m, char *out, size_t size ) {
	char part[128], joined[512];

	out[0] = 0;
	while ( *m->at != '@' ) {
		if ( !*m->at || !ReadPart( m, part, sizeof( part ) ) || strlen( part ) + strlen( out ) + 3 >= size
			|| strlen( part ) + strlen( out ) + 3 >= sizeof( joined ) ) {
			return 0;
		}
		if ( !part[0] ) {
			continue;
		}
		strcpy( joined, part );
		if ( out[0] ) {
			strcat( joined, "::" );
			strcat( joined, out );
		}
		strcpy( out, joined );
	}
	NextChar( m );
	return 1;
}

/* What a decorated symbol says about its function. */
typedef struct {
	char name[1024];			/* the name the source spells, as FunctionName builds it */
	int isC;					/* a C name: extern "C" leaves out the namespace */
	int numParams;				/* -1 when the symbol does not say */
	int types[32];				/* the types its template arguments and parameters name */
	int numTypes;
} sourceName_t;

/* Reads a decorated C++ symbol: ?name@Class@@..., ??1Class@@..., ??4Class@@...,
   ?name@?$Class@Args@@... */
static int CppSourceName( const char *symbol, sourceName_t *source ) {
	static const char *const operators[] = {
		"2new", "3delete", "4=", "5>>", "6<<", "7!", "8==", "9!=", "A[]", "B conversion", "C->", "D*", "E++",
		"F--", "G-", "H+", "I&", "J->*", "K/", "L%", "M<", "N<=", "O>", "P>=", "Q,", "R()", "S~", "T^", "U|",
		"V&&", "W||", "X*=", "Y+=", "Z-=", NULL
	};
	static const char *const underscored[] = {
		"0/=", "1%=", "2>>=", "3<<=", "4&=", "5|=", "6^=", "Unew[]", "Vdelete[]", NULL
	};
	mangled_t *m = Alloc( sizeof( *m ) );
	char part[128] = "", scope[384];
	const char *last;
	int structor = 0, i;

	m->at = symbol + 1;
	if ( m->at[0] == '?' && m->at[1] != '$' ) {
		const char *const *table = operators;

		NextChar( m );
		if ( *m->at == '_' ) {
			table = underscored;
			NextChar( m );
		}
		if ( table == operators && ( *m->at == '0' || *m->at == '1' ) ) {
			structor = *m->at;
		} else if ( table == underscored && strchr( "GED", *m->at ) && *m->at ) {
			structor = '1';		/* a deleting destructor belongs with the destructor */
		} else if ( table == underscored && *m->at == 'F' ) {
			structor = '0';		/* the closure that calls the constructor with its default arguments */
		} else {
			for ( i = 0; table[i] && table[i][0] != *m->at; i++ ) {
			}
			if ( !table[i] || !*m->at ) {
				free( m );
				return 0;
			}
			snprintf( part, sizeof( part ), "operator%s%s", isalpha( (unsigned char)table[i][1] ) ? " " : "", table[i] + 1 );
		}
		NextChar( m );
	} else if ( !ReadPart( m, part, sizeof( part ) ) ) {
		free( m );
		return 0;
	}
	if ( !ReadQualified( m, scope, sizeof( scope ) ) || ( structor && !scope[0] ) ) {
		free( m );
		return 0;
	}
	if ( structor ) {
		last = scope;
		for ( i = 0; scope[i]; i++ ) {
			if ( scope[i] == ':' ) {
				last = scope + i + 1;
			}
		}
		snprintf( part, sizeof( part ), "%s%.120s", structor == '1' ? "~" : "", last );
	}
	snprintf( source->name, sizeof( source->name ), "%s%s%s", scope, scope[0] ? "::" : "", part );
	/* the access letter, then for a non-static member the const bits of `this` */
	if ( *m->at == 'Y' || ( *m->at && strchr( "CDKLST", *m->at ) ) ) {
		NextChar( m );
		source->numParams = SkipFunction( m );
	} else if ( *m->at && strchr( "ABEFIJMNQRUV", *m->at ) ) {
		NextChar( m );
		NextChar( m );
		source->numParams = SkipFunction( m );
	}
	source->numTypes = m->numTypes;
	memcpy( source->types, m->types, sizeof( m->types ) );
	if ( structor && strncmp( symbol, "??0", 3 ) ) {
		source->numParams = -1;
	}
	free( m );
	return 1;
}

/* Reduces a decorated x86 symbol to the name the source spells: _name, _name@8, @name@8
   and the C++ forms. */
static int SourceName( const char *symbol, sourceName_t *source ) {
	const char *p = symbol;
	char *at;

	memset( source, 0, sizeof( *source ) );
	source->numParams = -1;
	if ( !strncmp( p, "__ehhandler$", 12 ) ) {
		p += 12;
	}
	if ( *p == '?' ) {
		return CppSourceName( p, source );
	}
	source->isC = 1;
	if ( *p == '_' || *p == '@' ) {
		p++;
	}
	if ( strlen( p ) >= sizeof( source->name ) ) {
		return 0;
	}
	strcpy( source->name, p );
	at = strrchr( source->name, '@' );
	if ( at && at[1] && strspn( at + 1, "0123456789" ) == strlen( at + 1 ) ) {
		*at = 0;
	}
	return source->name[0] != 0;
}

/* True when a unit that sees the `visible` files compiles a token or node under
   this build conditional: the macro is defined in a file the unit includes, or not. */
static int Compiled( int condition, const unsigned char *visible ) {
	int symbol = condition < 0 ? -condition : condition;
	int defined, isCpp = 0;
	int node, i;

	if ( !condition ) {
		return 1;
	}
	for ( i = currentEditionFirstFile; symbol == sCplusplus && i < numFiles && !isCpp; i++ ) {
		isCpp = visible[i] && EndsWith( files[i].path, ".cpp" );
	}
	defined = CompilerDefines( symbol, isCpp );
	for ( node = symbolFirstNode[symbol]; node >= 0; node = nodes[node].nextSameName ) {
		if ( nodes[node].kind == N_MACRO && visible[nodes[node].file] ) {
			defined = 1;
		}
	}
	return defined == ( condition > 0 );
}

/* The build conditional a node's declaration sits in. */
static int NodeCondition( const node_t *node ) {
	const file_t *file = &files[node->file];

	if ( node->end <= node->begin ) {
		return 0;
	}
	return ( ( node->flags & NF_IN_MACRO ) ? file->macroTokens : file->tokens )[node->begin].condition;
}

/* Resolve a type spelled in more than one scope. Unqualified lookup starts with
   the enclosing namespace. Only project namespaces can resolve a prefix; uses
   through a dependent type or an unmodelled using-declaration stay conservative. */
static int TypeReferenceScope( const token_t *tokens, int begin, int pos, int scope,
	const unsigned char *visible ) {
	int first = pos;
	int other;

	if ( pos > begin && tokens[pos - 1].symbol == sScope ) {
		static const char *const keywords[] = {
			"class", "struct", "union", "enum", "typename", "const", "volatile", "typedef",
			"extern", "static", "inline", "return", "new", "delete", "public", "protected", "private", NULL
		};

		while ( first >= begin + 2 && tokens[first - 1].symbol == sScope && tokens[first - 2].kind == T_ID
			&& !InList( Text( &tokens[first - 2] ), keywords ) ) {
			first -= 2;
		}
		if ( first > begin && tokens[first - 1].symbol == sScope ) {
			first--;
		}
		return QualifiedNamespace( tokens, first, pos, scope );
	}
	do {
		for ( other = symbolFirstNode[tokens[pos].symbol]; other >= 0; other = nodes[other].nextSameName ) {
			const node_t *type = &nodes[other];

			if ( ( type->kind == N_TYPE || type->kind == N_FORWARD ) && type->scope == scope
				&& visible[type->file] && Compiled( NodeCondition( type ), visible ) ) {
				return scope;
			}
		}
		scope = scope ? namespaces[scope].parent : -1;
	} while ( scope >= 0 );
	return -1;
}

/* True when the name at `pos` cannot be a type or a global variable: it names a member
   ("Actor->Level", "FBox::Min") or is being declared ("AActor *Level", "INT Level").
   In a function's body "( Flags & Mask )" is an expression, whatever else Flags names. */
static int NamesMember( const token_t *tokens, int begin, int end, int pos, int inBody ) {
	static const char *const keywords[] = {
		"return", "else", "case", "goto", "throw", "new", "delete", "sizeof", "typedef", "extern", "static",
		"inline", "__inline", "__forceinline", "const", "volatile", "register", "virtual", "friend", "struct", "class",
		"union", "enum", "typename", "using", "namespace", "operator", "public", "private", "protected", "mutable",
		"explicit", "do", "__cdecl", "__stdcall", "__fastcall", "__thiscall", "template", "unsigned", "signed", "and", "or",
		"not", NULL
	};
	int before = pos - 1;
	int next = pos + 1 < end ? tokens[pos + 1].symbol : 0;
	int start;

	if ( pos == begin || next == sScope ) {
		return 0;
	}
	if ( tokens[before].symbol == sArrow || !strcmp( Text( &tokens[before] ), "." ) ) {
		return 1;
	}
	/* a declared name stands behind its type and in front of one of these */
	if ( next != sSemi && next != sComma && next != sAssign && next != sRParen && next != sLBracket && next != sColon ) {
		return 0;
	}
	if ( tokens[before].kind == T_ID ) {
		return !InList( Text( &tokens[before] ), keywords );
	}
	while ( before > begin && ( tokens[before].symbol == sStar || tokens[before].symbol == sAmp ) ) {
		before--;
	}
	/* "T *Name": behind a statement's start or in a parameter list, and only when T is a type */
	if ( before == pos - 1 || before <= begin || tokens[before].kind != T_ID || !IsTypeName( tokens[before].symbol ) ) {
		return 0;
	}
	start = tokens[before - 1].symbol;
	return start == sSemi || start == sLBrace || start == sRBrace || start == sColon || start == sConst
		|| start == sStruct || start == sClass || ( !inBody && ( start == sLParen || start == sComma ) );
}

/* A member defined outside its class ("inline void FArray::Remove(...)", or a static
   member's variable) is a node of its own, listed under the class and under its name. */
typedef struct {
	int node;
	int owner, member;		/* symbols; member is the class's own for constructors and operators */
	int nextOfOwner, nextOfMember;
} member_t;

static member_t *members;
static int numMembers, memberCapacity;
static int *ownerFirst, *memberFirst;		/* by symbol, one past the index into `members` */
static int *ownerStamp, *mentionStamp;		/* the closure that reached the class, or the name */
static int *namedStamp;						/* the closure whose text names a type or a function so */
static int numMemberSymbols;

/* Lists the members defined outside their class. */
static void IndexMembers( int firstNode ) {
	int i;

	numMembers = 0;
	for ( i = firstNode; i < numNodes; i++ ) {
		const char *name = symbolText[nodes[i].name];
		const char *last = NULL, *p;
		char owner[512];

		if ( nodes[i].kind != N_FUNCTION && nodes[i].kind != N_GLOBAL ) {
			continue;
		}
		for ( p = strstr( name, "::" ); p; p = strstr( p + 2, "::" ) ) {
			last = p;
		}
		if ( !last || (size_t)( last - name ) >= sizeof( owner ) ) {
			continue;
		}
		memcpy( owner, name, (size_t)( last - name ) );
		owner[last - name] = 0;
		p = strstr( owner, "::" );
		if ( p ) {
			owner[p - owner] = 0;		/* a nested class is part of the class around it */
		}
		members = Grow( members, &memberCapacity, numMembers + 1, sizeof( member_t ) );
		members[numMembers].node = i;
		members[numMembers].owner = InternString( owner );
		members[numMembers].member = last[2] == '~' || !strncmp( last + 2, "operator", 8 )
			? members[numMembers].owner : InternString( last + 2 );
		numMembers++;
	}
	free( ownerFirst );
	free( memberFirst );
	free( ownerStamp );
	free( mentionStamp );
	free( namedStamp );
	numMemberSymbols = numSymbols;
	ownerFirst = Alloc( sizeof( int ) * (size_t)numSymbols );
	memberFirst = Alloc( sizeof( int ) * (size_t)numSymbols );
	ownerStamp = Alloc( sizeof( int ) * (size_t)numSymbols );
	mentionStamp = Alloc( sizeof( int ) * (size_t)numSymbols );
	namedStamp = Alloc( sizeof( int ) * (size_t)numSymbols );
	for ( i = 0; i < numMembers; i++ ) {
		members[i].nextOfOwner = ownerFirst[members[i].owner];
		ownerFirst[members[i].owner] = i + 1;
		members[i].nextOfMember = memberFirst[members[i].member];
		memberFirst[members[i].member] = i + 1;
	}
}

/* True when the class named at `pos` in a function body is constructed there. */
static int MakesObject( const token_t *tokens, const node_t *node, int pos ) {
	int next = pos + 1;

	if ( node->kind != N_FUNCTION || next >= node->end ) {
		return 0;
	}
	if ( tokens[next].symbol == sLess ) {
		int depth = 0;

		for ( ; next < node->end; next++ ) {
			depth += tokens[next].symbol == sLess;
			depth -= tokens[next].symbol == sGreater ? 1 : tokens[next].symbol == sShiftRight ? 2 : 0;
			if ( depth <= 0 ) {
				break;
			}
		}
		next++;
	}
	return next < node->end && ( tokens[next].kind == T_ID || tokens[next].symbol == sLParen );
}

/* True when the name at `pos` can be a use of a member: in a function's body or a macro's
   text, not in the declarations of a class or as the name of the function itself. */
static int UsesMember( const file_t *file, const token_t *tokens, const node_t *node, int pos, int isRoot ) {
	int i;

	if ( pos < node->begin || node->kind == N_MACRO ) {
		return 1;
	}
	if ( node->kind != N_FUNCTION && !( node->kind == N_TYPE && isRoot ) ) {
		return 0;
	}
	if ( node->flags & NF_IN_MACRO ) {
		return 1;
	}
	for ( i = node->begin; i < pos; i++ ) {
		if ( tokens[i].symbol != sLBrace || file->mates[i] < pos ) {
			if ( tokens[i].symbol == sLBrace && file->mates[i] > 0 ) {
				i = file->mates[i];
			}
			continue;
		}
		if ( node->kind == N_FUNCTION || i > node->hashBegin ) {
			return 1;		/* inside the body, or inside a method's body in a class */
		}
	}
	/* constructor initialisers stand between the parameters and the body */
	return node->kind == N_FUNCTION && pos > node->begin && pos + 1 < node->end
		&& ( tokens[pos - 1].symbol == sColon || tokens[pos - 1].symbol == sComma ) && tokens[pos + 1].symbol == sLParen;
}

/* Adds a node to the closure when it is compiled into this function: an out-of-class
   member that is inline, static or defined in a header, as for any other helper. */
static void PushMember( int node, const unsigned char *visible, int **stack, int *capacity, int *depth ) {
	if ( nodes[node].stamp == closureStamp || !visible[nodes[node].file]
		|| !Compiled( NodeCondition( &nodes[node] ), visible )
		|| ( nodes[node].kind == N_FUNCTION && !( nodes[node].flags & ( NF_STATIC | NF_INLINE ) )
			&& !files[nodes[node].file].isHeader ) ) {
		return;
	}
	nodes[node].stamp = closureStamp;
	*stack = Grow( *stack, capacity, *depth + 1, sizeof( int ) );
	( *stack )[( *depth )++] = node;
}

/* The executables a row's evidence sites name, as target bits. A site is "program:address", and
   the program is a target's id or the last word of it ("versus" for "steam-252084-versus"). */
static unsigned SiteTargets( const char *sites, json_t *const *configs, int numConfigs, const char *path, int row ) {
	unsigned mask = 0;

	while ( *sites ) {
		int length = (int)strcspn( sites, " " );
		const char *colon = memchr( sites, ':', (size_t)length );
		int word = colon ? (int)( colon - sites ) : 0;
		int i, known = 0;

		if ( length ) {
			if ( !word || word + 1 == length ) {
				Fatal( "%s:%d: evidence site `%.*s` is not `program:address`", path, row, length, sites );
			}
			for ( i = 0; i < numConfigs; i++ ) {
				const json_t *id = JsonMember( configs[i], "id" );
				int rest = id && id->kind == J_STRING ? (int)strlen( id->string ) - word : -1;

				if ( rest >= 0 && !memcmp( id->string + rest, sites, (size_t)word ) && ( !rest || id->string[rest - 1] == '-' ) ) {
					mask |= 1u << ( i & 31 );
					known = 1;
				}
			}
			if ( !known ) {
				Fatal( "%s:%d: evidence site `%.*s` names no program of this edition", path, row, length, sites );
			}
		}
		sites += length;
		sites += *sites == ' ';
	}
	return mask;
}

/* Reads the edition's list of original assembly helpers and marks their functions. A row is a
   file, a helper's name, the proof and the evidence sites, separated by tabs. It holds only for
   the executables its sites name, and only for one inline function of that file whose assembly
   is an `__asm` block. */
static void MarkAsmHelpers( const char *editionDir, int firstNode, json_t *const *configs, int numConfigs ) {
	char *path = Format( "%s/%s", editionDir, ASM_HELPER_LIST );
	int length = 0, row = 0;
	char *line = ReadFile( path, &length );

	while ( line && *line ) {
		char *next = strchr( line, '\n' );
		char *fields[4];
		int numFields = 0, fileIndex, node, found = -1, sameName = 0;
		unsigned targetMask;
		char *at = line;

		if ( next ) {
			*next++ = 0;
		}
		line = next;
		row++;
		if ( strchr( at, '\r' ) ) {
			*strchr( at, '\r' ) = 0;
		}
		if ( !*at || *at == '#' ) {
			continue;
		}
		while ( at && numFields < 4 ) {
			fields[numFields++] = at;
			at = strchr( at, '\t' );
			if ( at ) {
				*at++ = 0;
			}
		}
		if ( at || numFields < 4 || !*fields[0] || !*fields[1] || !*fields[2] || !*fields[3] ) {
			Fatal( "%s:%d: a row needs a file, a helper, a proof and its evidence sites", path, row );
		}
		targetMask = SiteTargets( fields[3], configs, numConfigs, path, row );
		fileIndex = FindFile( fields[0] );
		for ( node = firstNode; fileIndex >= 0 && node < numNodes; node++ ) {
			if ( nodes[node].kind != N_FUNCTION || nodes[node].file != fileIndex
				|| strcmp( symbolText[nodes[node].name], fields[1] ) ) {
				continue;
			}
			sameName++;
			if ( ( nodes[node].flags & NF_INLINE ) && !( nodes[node].flags & ( NF_IN_MACRO | NF_GENERATED ) )
				&& nodes[node].asmBlocks && !nodes[node].asmOther ) {
				found = node;
			}
		}
		if ( found < 0 ) {
			fprintf( stderr, "rules: %s:%d: %s has no inline function `%s` with an __asm block; the row allows nothing\n",
				path, row, fields[0], fields[1] );
		} else if ( sameName > 1 ) {
			/* the proof is for one body, and a name alone does not say which */
			fprintf( stderr, "rules: %s:%d: %s has %d functions `%s`; the row allows nothing\n",
				path, row, fields[0], sameName, fields[1] );
		} else {
			nodes[found].asmHelperTargets |= targetMask;
		}
	}
}

/* What the body of a unit's function holds, for R18. */
enum {
	BODY_UNSEEN,			/* a macro or the compiler writes it */
	BODY_EMPTY,				/* no statement that does anything */
	BODY_OBJECTS,			/* the same, but it declares locals, whose classes may do something */
	BODY_PASSES,			/* nothing but assembly, or a call of an original assembly helper */
	BODY_OWN_CODE
};

/* What the judgement of one unit's body needs to know. */
typedef struct {
	const unsigned char *visible;	/* the files compiled with the function */
	unsigned targetBit;
	int depth;						/* functions followed so far */
} bodyView_t;

static int FunctionBody( int index, bodyView_t view );
static int MethodBody( int index, const char *name, bodyView_t view );

/* True when a function or method called `name` is an original assembly helper, or only passes
   its arguments on to one. Methods are sought in the classes the unit's closure reached. */
static int CallsAsmHelper( int name, bodyView_t view ) {
	int node;

	if ( ++view.depth > 8 ) {
		return 0;
	}
	for ( node = symbolFirstNode[name]; node >= 0; node = nodes[node].nextSameName ) {
		if ( nodes[node].kind == N_FUNCTION && view.visible[nodes[node].file]
			&& ( ( nodes[node].asmHelperTargets & view.targetBit ) || FunctionBody( node, view ) == BODY_PASSES ) ) {
			return 1;
		}
	}
	for ( node = 0; node < numNodes; node++ ) {
		const char *text = symbolText[nodes[node].name];
		const char *last = NULL, *p;

		if ( nodes[node].stamp != closureStamp || !view.visible[nodes[node].file] ) {
			continue;
		}
		if ( nodes[node].kind == N_TYPE && MethodBody( node, symbolText[name], view ) == BODY_PASSES ) {
			return 1;
		}
		for ( p = nodes[node].kind == N_FUNCTION ? strstr( text, "::" ) : NULL; p; p = strstr( p + 2, "::" ) ) {
			last = p + 2;
		}
		if ( last && !strcmp( last, symbolText[name] ) && FunctionBody( node, view ) == BODY_PASSES ) {
			return 1;
		}
	}
	return 0;
}

/* True when the text of the macro `name` calls an original assembly helper. */
static int MacroCallsAsmHelper( int name, bodyView_t view ) {
	int node, i;

	if ( ++view.depth > 8 ) {
		return 0;
	}
	for ( node = symbolFirstNode[name]; node >= 0; node = nodes[node].nextSameName ) {
		const token_t *tokens = files[nodes[node].file].macroTokens;

		if ( nodes[node].kind != N_MACRO || !view.visible[nodes[node].file] ) {
			continue;
		}
		for ( i = nodes[node].begin; i < nodes[node].end; i++ ) {
			if ( tokens[i].kind == T_ID && tokens[i].symbol != name && ( MacroCallsAsmHelper( tokens[i].symbol, view )
				|| ( i + 1 < nodes[node].end && tokens[i + 1].symbol == sLParen && CallsAsmHelper( tokens[i].symbol, view ) ) ) ) {
				return 1;
			}
		}
	}
	return 0;
}

/* True for a name that a `(` turns into a cast or a constructor, not into a call. */
static int IsTypeWord( const token_t *token ) {
	return IsTypeKeyword( token ) || token->symbol == sConst;
}

/* True when the `=` at `pos` sets a local of the body that opens at `open`. */
static int SetsLocal( const token_t *tokens, int open, int pos ) {
	int start = pos, i;

	while ( start > open + 1 && tokens[start - 1].symbol != sSemi && tokens[start - 1].symbol != sLBrace
		&& tokens[start - 1].symbol != sRBrace ) {
		start--;
	}
	if ( pos - start > 1 ) {
		/* "Type Name =", "Type *Name =" and "Type One, Two =", but not "*Name =" or "Object.Name =" */
		for ( i = start; i < pos; i++ ) {
			if ( tokens[i].kind != T_ID && tokens[i].symbol != sStar && tokens[i].symbol != sAmp && tokens[i].symbol != sScope
				&& tokens[i].symbol != sComma && tokens[i].symbol != sLess && tokens[i].symbol != sGreater ) {
				return 0;
			}
		}
		return tokens[start].kind == T_ID;
	}
	for ( i = open + 2; pos > start && i < start; i++ ) {
		if ( tokens[i].symbol == tokens[start].symbol && ( tokens[i - 1].kind == T_ID || tokens[i - 1].symbol == sStar )
			&& tokens[i - 1].symbol != sReturn ) {
			return 1;
		}
	}
	return 0;
}

/* Judges a body between its braces. Assembly, a call of an original assembly helper (also behind
   a macro, a cast or parentheses), declarations, copies into locals and the return of a name are
   not code of its own: a function with nothing else is the helper under another name, and stays
   verbatim (R18). */
static int BodyKind( const token_t *tokens, const int *mates, int open, bodyView_t view ) {
	static const char *const statements[] = {
		"if", "else", "for", "while", "do", "switch", "goto", "new", "delete", "throw", "try", "catch", NULL
	};
	int close = mates[open];
	int kind = BODY_EMPTY;
	int angles = 0;
	int i;

	for ( i = open + 1; i < close; i++ ) {
		const token_t *token = &tokens[i], *before = &tokens[i - 1];
		int hasParen = tokens[i + 1].symbol == sLParen && mates[i + 1] > i;
		const char *text = Text( token );

		if ( token->kind == T_ID && InList( text, asmTokens ) ) {
			kind = BODY_PASSES;
			if ( tokens[i + 1].symbol == sLBrace && mates[i + 1] > i ) {
				i = mates[i + 1];
			} else {
				while ( i + 1 < close && tokens[i + 1].line == token->line && tokens[i + 1].symbol != sSemi
					&& tokens[i + 1].symbol != sRBrace ) {
					i++;
				}
			}
		} else if ( token->kind == T_ID && token->symbol != sReturn ) {
			if ( InList( text, statements ) ) {
				return BODY_OWN_CODE;
			}
			if ( MacroCallsAsmHelper( token->symbol, view ) || ( hasParen && CallsAsmHelper( token->symbol, view ) ) ) {
				kind = BODY_PASSES;
				i = hasParen ? mates[i + 1] : i;
			} else if ( hasParen && !strcmp( text, "sizeof" ) ) {
				i = mates[i + 1];
			} else if ( hasParen && !IsTypeWord( token ) ) {
				return BODY_OWN_CODE;		/* another call */
			} else if ( kind == BODY_EMPTY && IsTypeWord( token ) ) {
				kind = BODY_OBJECTS;
			}
		} else if ( token->symbol == sAssign ) {
			if ( !SetsLocal( tokens, open, i ) ) {
				return BODY_OWN_CODE;
			}
		} else if ( token->symbol == sStar || token->symbol == sAmp ) {
			/* a declarator or an address, not a product: "Type *Name", "(Type *)", "&Name" */
			int statement = i - 2 >= open && ( tokens[i - 2].symbol == sSemi || tokens[i - 2].symbol == sLBrace
				|| tokens[i - 2].symbol == sRBrace );

			if ( ( before->kind == T_ID && before->symbol != sReturn && !IsTypeWord( before ) && !statement )
				|| before->kind == T_NUM || before->symbol == sRBracket ) {
				return BODY_OWN_CODE;
			}
		} else if ( token->symbol == sLess ) {
			if ( before->kind != T_ID || !IsTypeWord( before ) ) {
				return BODY_OWN_CODE;
			}
			angles++;
		} else if ( token->symbol == sGreater ) {
			if ( angles-- <= 0 ) {
				return BODY_OWN_CODE;
			}
		} else if ( token->kind == T_PUNCT && token->symbol != sSemi && token->symbol != sComma && token->symbol != sScope
			&& token->symbol != sLBrace && token->symbol != sRBrace && token->symbol != sLParen && token->symbol != sRParen
			&& token->symbol != sLBracket && token->symbol != sRBracket && token->symbol != sArrow && strcmp( text, "." ) ) {
			return BODY_OWN_CODE;			/* an operator */
		}
	}
	return kind;
}

/* Finds the body behind a parameter list and judges it. Constructor initialisers are code. */
static int BodyBehind( const token_t *tokens, const int *mates, int paren, int end, bodyView_t view ) {
	int i;

	for ( i = mates[paren] + 1; i < end && tokens[i].symbol != sSemi; i++ ) {
		if ( tokens[i].symbol == sColon ) {
			return BODY_OWN_CODE;
		}
		if ( tokens[i].symbol == sLBrace ) {
			return mates[i] > i ? BodyKind( tokens, mates, i, view ) : BODY_UNSEEN;
		}
	}
	return BODY_UNSEEN;
}

/* The same for a function of the source. */
static int FunctionBody( int index, bodyView_t view ) {
	const node_t *node = &nodes[index];
	const file_t *file = &files[node->file];
	int i;

	if ( node->kind != N_FUNCTION || ( node->flags & ( NF_IN_MACRO | NF_GENERATED ) ) ) {
		return BODY_UNSEEN;
	}
	i = DeclaratorParen( file->tokens, file->mates, node->begin, node->end );
	return i >= 0 && file->mates[i] > i ? BodyBehind( file->tokens, file->mates, i, node->end, view ) : BODY_UNSEEN;
}

/* The same for a method defined inside its class. Of several with one name, one that only
   passes on decides, for the symbol does not say here which of them the unit is. */
static int MethodBody( int index, const char *name, bodyView_t view ) {
	const node_t *node = &nodes[index];
	const file_t *file = &files[node->file];
	const token_t *tokens = file->tokens;
	const char *last = name;
	int kind = BODY_UNSEEN, isDestructor;
	int i;

	if ( node->kind != N_TYPE || ( node->flags & NF_IN_MACRO ) ) {
		return BODY_UNSEEN;
	}
	while ( strstr( last, "::" ) ) {
		last = strstr( last, "::" ) + 2;
	}
	isDestructor = *last == '~';
	last += isDestructor;
	for ( i = node->begin; i < node->end && tokens[i].symbol != sLBrace; i++ ) {
	}
	for ( i++; i + 1 < node->end; i++ ) {
		if ( tokens[i].kind == T_ID && tokens[i + 1].symbol == sLParen && file->mates[i + 1] > i
			&& !strcmp( Text( &tokens[i] ), last ) && ( tokens[i - 1].symbol == sTilde ) == isDestructor ) {
			int body = BodyBehind( tokens, file->mates, i + 1, node->end, view );

			if ( body == BODY_PASSES ) {
				return BODY_PASSES;
			}
			kind = body > kind ? body : kind;
		}
		if ( tokens[i].symbol == sLBrace && file->mates[i] > i ) {
			i = file->mates[i];
		}
	}
	return kind;
}

/* True for the name of a constructor or destructor: "Class::Class", "Class::~Class". */
static int IsStructor( const char *name ) {
	const char *member = NULL, *owner = name, *p;

	for ( p = strstr( name, "::" ); p; p = strstr( p + 2, "::" ) ) {
		owner = member ? member : name;
		member = p + 2;
	}
	return member && ( *member == '~' || ( strlen( member ) == (size_t)( member - 2 - owner )
		&& !strncmp( owner, member, strlen( member ) ) ) );
}

/* True when an object is all that a function without code of its own can hold, and its
   constructor or destructor only passes on to an original assembly helper: one of the classes
   the closure reached has such a member, and none has a constructor or destructor with code. */
static int ObjectsAreAsmHelper( bodyView_t view ) {
	int node, passes = 0;

	for ( node = 0; node < numNodes; node++ ) {
		const char *name = symbolText[nodes[node].name];
		int body[2] = { BODY_UNSEEN, BODY_UNSEEN };

		if ( nodes[node].stamp != closureStamp ) {
			continue;
		}
		if ( nodes[node].kind == N_TYPE ) {
			body[0] = MethodBody( node, name, view );
			body[1] = MethodBody( node, Format( "~%s", name ), view );
		} else if ( nodes[node].kind == N_FUNCTION && IsStructor( name ) ) {
			body[0] = FunctionBody( node, view );
		}
		if ( body[0] == BODY_OWN_CODE || body[1] == BODY_OWN_CODE ) {
			return 0;
		}
		passes |= body[0] == BODY_PASSES || body[1] == BODY_PASSES;
	}
	return passes;
}

/* Collects the [match] rules a node breaks, with those of everything it names. The assembly of
   an original helper is no finding where `allowHelpers` is set: see MayUseAsmHelpers. */
static unsigned Closure( int start, const unsigned char *visible, int explain, unsigned targetBit, int allowHelpers ) {
	int *stack = NULL;
	int capacity = 0, depth = 0;
	unsigned mask = 0;

	stack = Grow( stack, &capacity, 1, sizeof( int ) );
	stack[depth++] = start;
	nodes[start].stamp = closureStamp;
	while ( depth ) {
		const node_t *node = &nodes[--depth >= 0 ? stack[depth] : 0];
		const file_t *file = &files[node->file];
		const token_t *tokens = ( node->flags & NF_IN_MACRO ) ? file->macroTokens : file->tokens;
		int bodyEnd = -1;
		int i;

		unsigned own = node->matchMask | ( ( node->r1Targets & targetBit ) ? 1u << RULE_R1 : 0 )
			| ( ( node->r2Targets & targetBit ) ? 1u << RULE_R2 : 0 );

		if ( allowHelpers && ( node->asmHelperTargets & targetBit ) ) {
			own &= ~( 1u << RULE_R18 );
			helpersReached = Grow( helpersReached, &helpersReachedCapacity, numHelpersReached + 1, sizeof( int ) );
			helpersReached[numHelpersReached++] = (int)( node - nodes );
		}
		mask |= own;
		if ( explain && own ) {
			for ( i = 0; i < numFindings; i++ ) {
				if ( findings[i].node == (int)( node - nodes ) && findings[i].rule < NUM_MATCH_RULES
					&& ( own & ( 1u << findings[i].rule ) ) ) {
					printf( "  %s:%d: %s [match] %s\n", files[findings[i].file].path, findings[i].line,
						ruleNames[findings[i].rule], findings[i].message );
				}
			}
		}
		if ( node->kind == N_TYPE && node->keyword != sTypedef && ownerStamp[node->name] != closureStamp ) {
			ownerStamp[node->name] = closureStamp;
			for ( i = ownerFirst[node->name]; i; i = members[i - 1].nextOfOwner ) {
				if ( mentionStamp[members[i - 1].member] == closureStamp ) {
					PushMember( members[i - 1].node, visible, &stack, &capacity, &depth );
				}
			}
		}
		for ( i = node->begin - node->numRefs; i < node->end; i++ ) {
			int other, symbol, typeScope = -1, isMember = 0;

			/* a function's own body, or that of a method inside a class */
			if ( i > node->begin && i > bodyEnd && tokens[i].symbol == sLBrace && !( node->flags & NF_IN_MACRO )
				&& file->mates[i] > 0 && ( node->kind == N_FUNCTION || tokens[i - 1].symbol == sRParen
					|| ( tokens[i - 1].symbol == sConst && tokens[i - 2].symbol == sRParen ) ) ) {
				bodyEnd = file->mates[i];
			}

			/* the macro that chose this text is part of what it says */
			if ( i >= node->begin && tokens[i].condition && Compiled( tokens[i].condition, visible )
				&& ( i == node->begin || tokens[i].condition != tokens[i - 1].condition ) ) {
				int macro = tokens[i].condition < 0 ? -tokens[i].condition : tokens[i].condition;

				for ( other = symbolFirstNode[macro]; other >= 0; other = nodes[other].nextSameName ) {
					if ( nodes[other].kind == N_MACRO ) {
						PushMember( other, visible, &stack, &capacity, &depth );
					}
				}
			}
			/* the pasted names first, then the node's own tokens */
			if ( i < node->begin ) {
				symbol = node->refs[i - ( node->begin - node->numRefs )];
			} else if ( tokens[i].kind == T_ID && Compiled( tokens[i].condition, visible ) ) {
				symbol = tokens[i].symbol;
				isMember = node->kind != N_MACRO && symbolFirstNode[symbol] >= 0
					&& NamesMember( tokens, node->begin, node->end, i, i < bodyEnd );
				if ( symbol < typeNameCapacity && ( typeNameSeen[symbol] & TYPE_NAMESPACED ) ) {
					typeScope = TypeReferenceScope( tokens, node->begin, i, node->scope, visible );
				}
			} else {
				continue;
			}
			if ( symbol < numMemberSymbols && !isMember ) {
				namedStamp[symbol] = closureStamp;		/* for the switches: see NamesSwitchedFunction */
			}
			/* Naming a member uses it. Naming the class itself uses its constructors and
			   operators only where an object is made: "FString Text", "FString( Text )". */
			if ( symbol < numMemberSymbols && mentionStamp[symbol] != closureStamp && memberFirst[symbol]
				&& UsesMember( file, tokens, node, i, node == &nodes[start] )
				&& ( !ownerFirst[symbol] || i < node->begin || MakesObject( tokens, node, i ) ) ) {
				mentionStamp[symbol] = closureStamp;
				for ( other = memberFirst[symbol]; other; other = members[other - 1].nextOfMember ) {
					if ( ownerStamp[members[other - 1].owner] == closureStamp ) {
						PushMember( members[other - 1].node, visible, &stack, &capacity, &depth );
					}
				}
			}
			for ( other = symbolFirstNode[symbol]; other >= 0; other = nodes[other].nextSameName ) {
				const node_t *candidate = &nodes[other];

				if ( candidate->stamp == closureStamp || !visible[candidate->file]
					|| !Compiled( NodeCondition( candidate ), visible ) ) {
					continue;
				}
				if ( isMember && ( candidate->kind == N_TYPE || candidate->kind == N_FORWARD
					|| candidate->kind == N_GLOBAL ) ) {
					continue;
				}
				if ( typeScope >= 0 && ( candidate->kind == N_TYPE || candidate->kind == N_FORWARD )
					&& candidate->scope != typeScope ) {
					continue;
				}
				/* another unit's function is that unit's business; a helper compiled into
				   this one (static, inline, or defined in a header) is part of this source */
				if ( candidate->kind == N_FUNCTION && !( candidate->flags & ( NF_STATIC | NF_INLINE ) )
					&& !files[candidate->file].isHeader ) {
					continue;
				}
				nodes[other].stamp = closureStamp;
				stack = Grow( stack, &capacity, depth + 1, sizeof( int ) );
				stack[depth++] = other;
			}
		}
	}
	free( stack );
	return mask;
}

/* Finds the nodes a unit is rebuilt from: its function, or the class a method is defined
   in, and the types a template is instantiated for. Overloads the symbol's parameter
   count cannot tell apart are all charged. Returns how many there are. */
static int FindSource( const sourceName_t *source, const json_t *inputs, const unsigned char *visible,
	int *roots, int maxRoots, const char **how ) {
	char text[1024];
	const char *rest = source->name;
	int first = inputs->child && inputs->child->kind == J_STRING ? FindFile( inputs->child->string ) : -1;
	int scope = 0, numRoots = 0;
	int node, i;

	while ( scope >= 0 && rest ) {
		int symbol = InternString( rest );
		int best = 0;

		/* the unit's own source file before the files linked with it, then the parameter count */
		for ( node = symbolFirstNode[symbol]; node >= 0; node = nodes[node].nextSameName ) {
			int rank = 1;

			if ( nodes[node].kind != N_FUNCTION || ( nodes[node].scope != scope && !source->isC ) || !visible[nodes[node].file]
				|| !Compiled( NodeCondition( &nodes[node] ), visible ) ) {
				continue;
			}
			rank += nodes[node].file == first ? 4 : 0;
			rank += source->numParams < 0 || nodes[node].numParams < 0 || nodes[node].numParams == source->numParams ? 2 : 0;
			if ( rank > best ) {
				best = rank;
				numRoots = 0;
			}
			if ( rank == best && numRoots < maxRoots ) {
				roots[numRoots++] = node;
			}
		}
		if ( numRoots ) {
			*how = "function";
			break;
		}
		/* a method defined inside its class is charged to the class */
		strcpy( text, rest );
		if ( strstr( text, "::" ) ) {
			*strstr( text, "::" ) = 0;
			for ( node = symbolFirstNode[InternString( text )]; node >= 0; node = nodes[node].nextSameName ) {
				if ( nodes[node].kind == N_TYPE && nodes[node].keyword != sTypedef && nodes[node].scope == scope
					&& visible[nodes[node].file] && Compiled( NodeCondition( &nodes[node] ), visible ) ) {
					int rank = nodes[node].file == first ? 2 : 1;

					if ( rank > best ) {
						best = rank;
						numRoots = 0;
					}
					if ( rank == best && numRoots < maxRoots ) {
						roots[numRoots++] = node;
					}
				}
			}
		}
		if ( numRoots ) {
			*how = "class";
			break;
		}
		/* X::name may be the function `name` of the namespace X */
		rest = strstr( rest, "::" ) ? strstr( rest, "::" ) + 2 : NULL;
		scope = rest ? FindNamespace( scope, InternString( text ) ) : -1;
	}
	for ( i = 0; numRoots && i < source->numTypes; i++ ) {
		/* the first part that is not a namespace is the type, or the class around it */
		for ( rest = symbolText[source->types[i]], scope = 0; rest && scope >= 0; ) {
			int symbol, next;

			strcpy( text, rest );
			if ( strstr( text, "::" ) ) {
				*strstr( text, "::" ) = 0;
			}
			symbol = InternString( text );
			next = -1;
			for ( node = symbolFirstNode[symbol]; node >= 0; node = nodes[node].nextSameName ) {
				if ( ( nodes[node].kind == N_TYPE || nodes[node].kind == N_FORWARD ) && nodes[node].scope == scope
					&& visible[nodes[node].file] && Compiled( NodeCondition( &nodes[node] ), visible ) && numRoots < maxRoots ) {
					roots[numRoots++] = node;
				}
			}
			next = FindNamespace( scope, symbol );
			rest = strstr( rest, "::" ) ? strstr( rest, "::" ) + 2 : NULL;
			scope = next;
		}
	}
	return numRoots;
}

/* Marks the files compiled together with `fileIndex`: what the unit's sources that include
   it (or are it) include. A name in one source file never means a declaration that only
   another source file of the unit sees. */
static unsigned char *TranslationUnit( const json_t *inputs, int fileIndex, const unsigned char *visible,
	unsigned char *seen ) {
	const json_t *input;
	int i, any = 0;

	if ( !seen ) {
		seen = Alloc( (size_t)numFiles + 1 );
	}
	memset( seen, 0, (size_t)numFiles );
	for ( input = inputs->child; input; input = input->next ) {
		int source = input->kind == J_STRING ? FindFile( input->string ) : -1;

		if ( source < 0 || files[source].isHeader || !files[source].reach[fileIndex] ) {
			continue;
		}
		any = 1;
		for ( i = currentEditionFirstFile; i < numFiles; i++ ) {
			seen[i] |= files[source].reach[i];
		}
	}
	if ( !any ) {
		memcpy( seen, visible, (size_t)numFiles );
	}
	return seen;
}

/* R18 allows an original helper inside an otherwise-C function. The unit's own function must be
   known, must not be the helper, and must hold more than the helper. Call it behind a closure
   that allowed the helpers: it looks at what that closure reached. */
static int MayUseAsmHelpers( const int *roots, int numRoots, int isMethod, const char *name, const json_t *inputs,
	const unsigned char *visible, unsigned targetBit ) {
	unsigned char *seen = NULL;
	int i, allowed = numRoots > 0;

	for ( i = 0; allowed && i < numRoots; i++ ) {
		if ( nodes[roots[i]].kind == N_FUNCTION || ( !i && isMethod ) ) {
			bodyView_t view;
			int body;

			seen = TranslationUnit( inputs, nodes[roots[i]].file, visible, seen );
			view.visible = seen;
			view.targetBit = targetBit;
			view.depth = 0;
			body = !i && isMethod ? MethodBody( roots[i], name, view ) : FunctionBody( roots[i], view );
			if ( body == BODY_EMPTY && IsStructor( !i && isMethod ? name : symbolText[nodes[roots[i]].name] ) ) {
				body = BODY_OBJECTS;		/* the bases and members of the class */
			}
			allowed = !( nodes[roots[i]].asmHelperTargets & targetBit ) && ( body == BODY_OWN_CODE || body == BODY_EMPTY
				|| ( body == BODY_OBJECTS && !ObjectsAreAsmHelper( view ) ) );
		}
	}
	free( seen );
	return allowed;
}

/* Collects the rules a unit's roots break into `mask`, each root in its own translation unit. */
static unsigned char *CloseRoots( const int *roots, int numRoots, const json_t *inputs, const unsigned char *visible,
	unsigned char *seen, int explain, unsigned targetBit, int allowHelpers, unsigned *mask ) {
	int i;

	for ( i = 0; i < numRoots; i++ ) {
		if ( nodes[roots[i]].kind == N_FUNCTION || !i ) {
			seen = TranslationUnit( inputs, nodes[roots[i]].file, visible, seen );
		}
		if ( nodes[roots[i]].stamp != closureStamp && seen[nodes[roots[i]].file] ) {
			*mask |= Closure( roots[i], seen, explain, targetBit, allowHelpers );
		}
	}
	return seen;
}

/* Lists a unit under the original assembly helpers its closure came to. */
static void CountHelperUse( targetTotals_t *totals, const char *unit, int bytes, int isPending, int explain ) {
	helperUse_t *use;
	const char *names = "";
	int i;

	if ( !numHelpersReached ) {
		return;
	}
	for ( i = 0; i < numHelpersReached; i++ ) {
		const node_t *helper = &nodes[helpersReached[i]];

		names = Format( "%s%s%s:%s", names, i ? " " : "", files[helper->file].path, symbolText[helper->name] );
	}
	helperUses = Grow( helperUses, &helperUseCapacity, numHelperUses + 1, sizeof( *helperUses ) );
	use = &helperUses[numHelperUses++];
	use->target = (int)( totals - targets );
	use->unit = unit;
	use->helpers = names;
	use->bytes = bytes;
	use->isPending = isPending;
	totals->helperFunctions++;
	totals->helperBytes += bytes;
	if ( explain ) {
		printf( "  reaches an original assembly helper: %s\n", names );
	}
}

/*
===============================================================================

SWITCHES

R17: a macro that one source sets, and that a header it includes tests, can take the inline
body of a function away from that source alone, or give it one. The compiler then calls the
function there and expands it elsewhere: a called and an expanded twin under one name. What
counts is the effect on function bodies. No list says which macros are switches, and only the
program selector is excused.

===============================================================================
*/

/* What the text of a macro can do to a function that uses it. */
#define TEXT_INLINING	0x01	/* says whether calls are expanded: `inline`, `noinline` */
#define TEXT_BODY		0x02	/* holds a function body */
#define TEXT_STATEMENT	0x04	/* holds statements */

static int IsInliningWord( int symbol ) {
	return symbol == sInline || symbol == sInline2 || symbol == sForceInline || symbol == sNoInline;
}

static void AddSymbol( int **list, int *count, int *capacity, int symbol ) {
	int i;

	for ( i = 0; i < *count; i++ ) {
		if ( ( *list )[i] == symbol ) {
			return;
		}
	}
	*list = Grow( *list, capacity, *count + 1, sizeof( int ) );
	( *list )[( *count )++] = symbol;
}

/* True when `symbol` names a class, not an alias of one. */
static int IsClassName( int symbol ) {
	int node;

	for ( node = symbolFirstNode[symbol]; node >= 0; node = nodes[node].nextSameName ) {
		if ( nodes[node].kind == N_FORWARD || ( nodes[node].kind == N_TYPE && nodes[node].keyword != sTypedef ) ) {
			return 1;
		}
	}
	return 0;
}

/* The "(" of a function's parameter list in [begin, end), or -1. */
static int ParameterList( const token_t *tokens, const int *mates, int begin, int end ) {
	int i;

	for ( i = begin; i < end && tokens[i].symbol != sAssign; i++ ) {
		if ( tokens[i].symbol == sOperator ) {
			i += i + 2 < end && tokens[i + 1].symbol == sLParen && tokens[i + 2].symbol == sRParen ? 3 : 1;
			while ( i < end && tokens[i].symbol != sLParen ) {
				i++;
			}
			return i < end ? i : -1;
		}
		if ( tokens[i].symbol == sLParen ) {
			if ( i > begin && ( tokens[i - 1].symbol == sGreater || ( tokens[i - 1].kind == T_ID
				&& tokens[i - 1].symbol != sDeclspec && tokens[i - 1].symbol != sAttribute ) ) ) {
				return i;
			}
			if ( mates[i] < 0 ) {
				return -1;
			}
			i = mates[i];
		}
	}
	return -1;
}

/* Lists the function declared in [begin, end), whose body opens at `open` when it has one. `outer`
   is the class around it, `tag` the innermost one; `before` is the declaration in front, for a body
   that an #if cut off from its head. */
static void AddDeclared( int fileIndex, int begin, int end, int open, int outer, int tag, int before ) {
	file_t *file = &files[fileIndex];
	const token_t *tokens = file->tokens;
	int head = open >= 0 ? open : end;
	int isSpecialised = 0;
	int paren, name, first, i;
	declared_t *function;

	if ( begin == open && before >= 0 ) {
		begin = file->declared[before].begin;
		head = file->declared[before].end;
	}
	while ( begin + 1 < head && tokens[begin].symbol == sTemplate && tokens[begin + 1].symbol == sLess ) {
		int depth = 0;

		isSpecialised = begin + 2 < head && tokens[begin + 2].symbol == sGreater;
		for ( begin++; begin < head; begin++ ) {
			depth += tokens[begin].symbol == sLess;
			depth -= tokens[begin].symbol == sGreater ? 1 : tokens[begin].symbol == sShiftRight ? 2 : 0;
			if ( depth <= 0 ) {
				begin++;
				break;
			}
		}
	}
	paren = ParameterList( tokens, file->mates, begin, head );
	if ( paren < 0 && open < 0 ) {
		return;		/* a variable or a type */
	}
	file->declared = Grow( file->declared, &file->declaredCapacity, file->numDeclared + 1, sizeof( declared_t ) );
	function = &file->declared[file->numDeclared++];
	function->begin = begin;
	function->end = end;
	function->bodyOpen = open;
	function->bodyClose = open >= 0 ? end - 1 : -1;
	function->isWritten = isSpecialised;
	name = paren >= 0 ? FunctionName( tokens, begin, paren ) : 0;
	function->name = !name ? "a function" : tag ? Format( "%s::%s", symbolText[tag], symbolText[name] ) : symbolText[name];
	if ( name && tag ) {
		const char *text = symbolText[name];

		function->isWritten |= !strcmp( text, "operator=" ) || !strcmp( text[0] == '~' ? text + 1 : text, symbolText[tag] );
	}
	if ( outer ) {
		AddSymbol( &function->owners, &function->numOwners, &function->ownerCapacity, outer );
		return;
	}
	if ( !name || file->fragment ) {
		return;			/* the members of a file included inside a class: the class is elsewhere */
	}
	for ( first = paren - 1; first > begin && tokens[first].symbol != sOperator; first-- ) {
	}
	if ( tokens[first].symbol != sOperator ) {
		first = paren - 1;
		if ( tokens[first].symbol == sGreater ) {
			first = TemplateArgsOpen( tokens, begin, first ) - 1;
		}
		if ( first < begin ) {
			return;
		}
		first -= first > begin && tokens[first - 1].symbol == sTilde;
	}
	for ( i = QualifierBefore( tokens, begin, first ); i >= 0; i = QualifierBefore( tokens, begin, i ) ) {
		AddSymbol( &function->owners, &function->numOwners, &function->ownerCapacity, tokens[i].symbol );
	}
	if ( function->numOwners ) {
		return;
	}
	if ( tokens[first].symbol != sOperator ) {
		AddSymbol( &function->owners, &function->numOwners, &function->ownerCapacity, tokens[first].symbol );
		return;
	}
	/* "A + B" does not name its operator: the classes of its operands stand for it */
	for ( i = paren + 1; i < file->mates[paren]; i++ ) {
		if ( tokens[i].kind == T_ID && IsClassName( tokens[i].symbol ) ) {
			AddSymbol( &function->owners, &function->numOwners, &function->ownerCapacity, tokens[i].symbol );
		}
	}
}

/* Lists the functions declared in [i, end): a file, a namespace or a class. */
static void ListDeclarations( int fileIndex, int i, int end, int outer, int tag ) {
	const file_t *file = &files[fileIndex];
	const token_t *tokens = file->tokens;
	const int *mates = file->mates;
	int begin = i;
	int before = -1;

	for ( ; i < end; i++ ) {
		int symbol = tokens[i].symbol;
		int close, j, type = 0, isInitialiser = 0;

		if ( ( symbol == sLParen || symbol == sLBracket ) && mates[i] > 0 ) {
			i = mates[i];
			continue;
		}
		if ( symbol == sColon && i > begin && ( tokens[i - 1].symbol == sPublic || tokens[i - 1].symbol == sPrivate
			|| tokens[i - 1].symbol == sProtected ) ) {
			begin = i + 1;
			continue;
		}
		if ( symbol == sSemi ) {
			int count = file->numDeclared;

			AddDeclared( fileIndex, begin, i, -1, outer, tag, -1 );
			before = file->numDeclared > count ? count : -1;
		}
		if ( symbol == sSemi || symbol == sRBrace ) {
			begin = i + 1;
			continue;
		}
		if ( symbol != sLBrace ) {
			continue;
		}
		close = mates[i] > 0 && mates[i] < end ? mates[i] : end;
		if ( begin < i && ( tokens[begin].symbol == sNamespace || ( tokens[i - 1].kind == T_STR && i - 2 >= begin
			&& tokens[i - 2].symbol == sExtern ) ) ) {
			ListDeclarations( fileIndex, i + 1, close, outer, tag );
			begin = close + 1;
			i = close;
			continue;
		}
		for ( j = begin; j < i && !type; j++ ) {
			if ( tokens[j].symbol == sLParen && mates[j] > 0 ) {
				j = mates[j];		/* "f( const struct S *p ) {" */
			} else if ( tokens[j].symbol == sTemplate && j + 1 < i && tokens[j + 1].symbol == sLess ) {
				int depth = 0;

				for ( j++; j < i; j++ ) {
					depth += tokens[j].symbol == sLess;
					depth -= tokens[j].symbol == sGreater ? 1 : tokens[j].symbol == sShiftRight ? 2 : 0;
					if ( depth <= 0 ) {
						break;
					}
				}
			} else if ( tokens[j].symbol == sStruct || tokens[j].symbol == sClass || tokens[j].symbol == sUnion ) {
				type = j + 1;
			}
			isInitialiser |= tokens[j].symbol == sAssign || tokens[j].symbol == sEnum;
		}
		if ( type ) {
			j = SkipToTag( tokens, mates, type, i );
			if ( ParameterList( tokens, mates, j, i ) < 0 ) {
				int name = j < i && tokens[j].kind == T_ID ? tokens[j].symbol
					: close + 1 < file->numTokens && tokens[close + 1].kind == T_ID ? tokens[close + 1].symbol : 0;

				if ( !isInitialiser ) {
					ListDeclarations( fileIndex, i + 1, close, outer ? outer : name, name ? name : tag );
				}
				begin = close + 1;
				i = close;
				continue;
			}
		}
		if ( begin == i || ParameterList( tokens, mates, begin, i ) >= 0 || tokens[i - 1].symbol == sRParen ) {
			AddDeclared( fileIndex, begin, close + 1, i, outer, tag, before );
			begin = close + 1;
		}
		i = close;
	}
	if ( begin < end ) {
		AddDeclared( fileIndex, begin, end, -1, outer, tag, -1 );		/* a macro stands for its body or its ";" */
	}
}

/* Lists the functions of a file once. */
static file_t *Declared( int fileIndex ) {
	file_t *file = &files[fileIndex];

	if ( !file->isDeclaredListed ) {
		file->isDeclaredListed = 1;
		if ( file->fragment == 2 && file->numTokens ) {
			/* statements of a body that opens in another file */
			file->declared = Grow( file->declared, &file->declaredCapacity, 1, sizeof( declared_t ) );
			file->declared[0].end = file->numTokens;
			file->declared[0].bodyClose = file->numTokens - 1;
			file->declared[0].name = "the function around it";
			file->numDeclared = 1;
		} else {
			ListDeclarations( fileIndex, 0, file->numTokens, 0, 0 );
		}
	}
	return file;
}

static int RegionNames( const region_t *region, int symbol ) {
	int i;

	for ( i = 0; i < region->numNames; i++ ) {
		if ( region->names[i] == symbol ) {
			return 1;
		}
	}
	return 0;
}

/* True when a file defines `symbol` around text of its own: an include guard, by any spelling. The
   common "#ifndef X", "#define X <default>", "#endif" has no text and is none. */
static int IsGuard( const file_t *file, int symbol ) {
	int i, j;

	for ( i = 0; i < file->numRegions; i++ ) {
		const region_t *region = &file->regions[i];

		if ( RegionNames( region, symbol )
			&& ( region->tokenEnd > region->tokenBegin || region->includeEnd > region->includeBegin ) ) {
			for ( j = region->macroBegin; j < region->macroEnd; j++ ) {
				if ( file->macros[j].name == symbol ) {
					return 1;
				}
			}
		}
	}
	return 0;
}

/* True when a second #include of the file adds nothing: a guard stands around all of it. */
static int IsGuarded( const file_t *file ) {
	int i, j, k;

	for ( i = 0; i < file->numRegions; i++ ) {
		const region_t *region = &file->regions[i];

		if ( region->tokenBegin || region->tokenEnd < file->numTokens || region->includeBegin
			|| region->includeEnd < file->numIncludes ) {
			continue;
		}
		for ( j = 0; j < region->numNames; j++ ) {
			for ( k = region->macroBegin; k < region->macroEnd; k++ ) {
				if ( file->macros[k].name == region->names[j] ) {
					return 1;
				}
			}
		}
	}
	return 0;
}

/* True when a file that `reach` holds, other than `except`, defines the macro. */
static int IsDefinedIn( const unsigned char *reach, int symbol, int except ) {
	int node;

	for ( node = symbolFirstNode[symbol]; node >= 0; node = nodes[node].nextSameName ) {
		if ( nodes[node].kind == N_MACRO && nodes[node].file >= currentEditionFirstFile && nodes[node].file != except
			&& reach[nodes[node].file] ) {
			return 1;
		}
	}
	return 0;
}

/* True when the #include at `index` sits in a conditional of its file. */
static int IsConditionalInclude( const file_t *file, int index ) {
	int i;

	for ( i = 0; i < file->numRegions; i++ ) {
		if ( index >= file->regions[i].includeBegin && index < file->regions[i].includeEnd ) {
			return 1;
		}
	}
	return 0;
}

/* The line on which `source` sets the macro, by #define or by #undef of a header's definition, for
   the first time it reads `header`; 0 when it does not, or only behind the #include. */
static int SetsFor( int source, int symbol, int header ) {
	const file_t *file = &files[source];
	int i, j;

	for ( i = 0; i < file->numIncludes; i++ ) {
		int line = 0, isUndef = 0;

		if ( !files[file->includes[i]].reach[header] ) {
			continue;
		}
		for ( j = 0; j < file->numMacros; j++ ) {
			if ( file->macros[j].name == symbol && file->macros[j].line < file->includeLines[i] && file->macros[j].line > line ) {
				line = file->macros[j].line;
			}
		}
		for ( j = 0; j < file->numUndefs; j++ ) {
			if ( file->undefs[j].symbol == symbol && file->undefs[j].line < file->includeLines[i] && file->undefs[j].line > line ) {
				line = file->undefs[j].line;
				isUndef = 1;
			}
		}
		for ( j = 0; isUndef && j < file->numIncludes && file->includeLines[j] < line; j++ ) {
			if ( IsDefinedIn( files[file->includes[j]].reach, symbol, -1 ) ) {
				return line;
			}
		}
		if ( line && !isUndef ) {
			return line;
		}
		if ( IsGuarded( &files[header] ) && !IsConditionalInclude( file, i ) ) {
			return 0;
		}
	}
	return 0;
}

/* What the text of a macro can do, over all definitions that `reach` holds. When a header gives a
   default and the source sets the same text, nothing changes. */
static int MacroText( const unsigned char *reach, int symbol ) {
	unsigned hash = 0;
	int node, i, text = 0, count = 0, differs = 0;

	for ( node = symbolFirstNode[symbol]; node >= 0; node = nodes[node].nextSameName ) {
		const token_t *tokens = files[nodes[node].file].macroTokens;
		unsigned own;

		if ( nodes[node].kind != N_MACRO || nodes[node].file < currentEditionFirstFile || !reach[nodes[node].file] ) {
			continue;
		}
		own = HashTokens( tokens, nodes[node].begin, nodes[node].end, 0 );
		differs |= count++ && own != hash;
		hash = own;
		for ( i = nodes[node].begin; i < nodes[node].end; i++ ) {
			if ( IsInliningWord( tokens[i].symbol ) ) {
				text |= TEXT_INLINING;
			} else if ( tokens[i].symbol == sSemi || tokens[i].symbol == sReturn ) {
				text |= TEXT_STATEMENT;
			} else if ( tokens[i].symbol == sLBrace && ( i == nodes[node].begin || tokens[i - 1].symbol == sRParen
				|| tokens[i - 1].symbol == sConst ) ) {
				text |= TEXT_BODY | TEXT_STATEMENT;
			}
		}
	}
	return count < 2 || differs ? text : 0;
}

/* The functions a switch changes, while they are collected. */
typedef struct {
	switch_t *into;
	int isGuard;			/* the macro is the include guard of the file that sets it */
	int *seen;				/* pairs: file, index into `declared` */
	int numSeen, seenCapacity;
	int *names, *texts;		/* the macro, then those that follow from it */
	int numNames, nameCapacity, textCapacity;
} collect_t;

/* The class whose text holds a code token, or 0. */
static int ClassAround( int fileIndex, int token ) {
	int node;

	for ( node = 0; node < numNodes; node++ ) {
		if ( nodes[node].file == fileIndex && nodes[node].kind == N_TYPE && !( nodes[node].flags & NF_IN_MACRO )
			&& token >= nodes[node].begin && token < nodes[node].end ) {
			return nodes[node].name;
		}
	}
	return 0;
}

/* The listed function whose text holds a code token, or -1. */
static int FunctionAround( const file_t *file, int token ) {
	int i;

	for ( i = 0; i < file->numDeclared; i++ ) {
		if ( token >= file->declared[i].begin && token < file->declared[i].end ) {
			return i;
		}
	}
	return -1;
}

/* Adds one function; `function` is -1 for one that only a macro spells, in the class `outer` or in
   none. `name` is what the finding calls it, or NULL for its own name. */
static void AddSwitched( collect_t *collect, int fileIndex, int function, int outer, int line, const char *name ) {
	switch_t *into = collect->into;
	const declared_t *declared = function >= 0 ? &files[fileIndex].declared[function] : NULL;
	int i;

	for ( i = 0; declared && i < collect->numSeen; i += 2 ) {
		if ( collect->seen[i] == fileIndex && collect->seen[i + 1] == function ) {
			return;
		}
	}
	collect->seen = Grow( collect->seen, &collect->seenCapacity, collect->numSeen + 2, sizeof( int ) );
	collect->seen[collect->numSeen++] = fileIndex;
	collect->seen[collect->numSeen++] = function;
	if ( !into->numFunctions++ ) {
		into->first = Format( "%s (%s:%d)", name ? name : declared->name, files[fileIndex].path, line );
	}
	into->isAnyUnit |= declared ? !declared->numOwners : !outer;
	if ( !declared && outer ) {
		AddSymbol( &into->owners, &into->numOwners, &into->ownerCapacity, outer );
	}
	for ( i = 0; declared && i < declared->numOwners; i++ ) {
		AddSymbol( &into->owners, &into->numOwners, &into->ownerCapacity, declared->owners[i] );
	}
}

/* Adds a macro whose text or presence follows from the switch. */
static void AddFollowing( collect_t *collect, int symbol, int text ) {
	int i;

	for ( i = 0; i < collect->numNames; i++ ) {
		if ( collect->names[i] == symbol ) {
			return;
		}
	}
	collect->names = Grow( collect->names, &collect->nameCapacity, collect->numNames + 1, sizeof( int ) );
	collect->texts = Grow( collect->texts, &collect->textCapacity, collect->numNames + 1, sizeof( int ) );
	collect->names[collect->numNames] = symbol;
	collect->texts[collect->numNames++] = text;
}

/* True when a region has no class, #define or #include. "#ifndef ARRAYS_H" around one of those asks
   whether a header was read already; around a function alone it is a switch like any other. */
static int HoldsOnlyFunctions( const file_t *file, const region_t *region ) {
	int i;

	for ( i = region->tokenBegin; i < region->tokenEnd; i++ ) {
		if ( ( file->tokens[i].symbol == sStruct || file->tokens[i].symbol == sClass ) && i + 2 < region->tokenEnd
			&& ( file->tokens[i + 2].symbol == sLBrace || file->tokens[i + 2].symbol == sColon ) ) {
			return 0;
		}
	}
	return region->macroBegin == region->macroEnd && region->includeBegin == region->includeEnd;
}

/* Adds the function whose body the macro at `token` spells: "INT Num() const NUM_BODY", or a macro
   that holds a whole function. */
static void AddMacroBody( collect_t *collect, int fileIndex, int token ) {
	const file_t *file = Declared( fileIndex );
	int function = FunctionAround( file, token );
	int isWhole = function < 0 || file->declared[function].begin == token;

	AddSwitched( collect, fileIndex, function, ClassAround( fileIndex, token ), file->tokens[token].line,
		isWhole ? Format( "the functions that %s holds", Text( &file->tokens[token] ) ) : NULL );
}

/* Adds what one #if ... #endif holds: function bodies, parts of them, inlining words, macros and
   files that hold bodies. */
static void SwitchRegion( collect_t *collect, int fileIndex, const region_t *region, int source ) {
	const file_t *file = Declared( fileIndex );
	int i, j;

	if ( collect->isGuard && !HoldsOnlyFunctions( file, region ) ) {
		return;
	}
	for ( i = 0; i < file->numDeclared; i++ ) {
		const declared_t *function = &file->declared[i];
		int isIn;

		if ( region->tokenEnd <= function->begin || region->tokenBegin >= function->end ) {
			continue;
		}
		isIn = function->bodyOpen >= 0 && region->tokenBegin <= function->bodyClose && region->tokenEnd > function->bodyOpen;
		isIn |= function->isWritten && region->tokenBegin <= function->begin;
		for ( j = function->begin; !isIn && j < ( function->bodyOpen >= 0 ? function->bodyOpen : function->end ); j++ ) {
			isIn = j >= region->tokenBegin && j < region->tokenEnd && IsInliningWord( file->tokens[j].symbol );
		}
		if ( isIn ) {
			AddSwitched( collect, fileIndex, i, 0, file->tokens[function->begin].line, NULL );
		}
	}
	for ( i = region->tokenBegin; i < region->tokenEnd; i++ ) {
		if ( file->tokens[i].kind == T_ID && ( MacroText( files[source].reach, file->tokens[i].symbol ) & TEXT_BODY ) ) {
			AddMacroBody( collect, fileIndex, i );
		}
	}
	for ( i = region->includeBegin; i < region->includeEnd; i++ ) {
		for ( j = currentEditionFirstFile; j < numFiles; j++ ) {
			int k;

			if ( j == source || j == fileIndex || !files[file->includes[i]].reach[j] ) {
				continue;
			}
			for ( k = 0; k < Declared( j )->numDeclared; k++ ) {
				if ( files[j].declared[k].bodyOpen >= 0 ) {
					AddSwitched( collect, j, k, 0, files[j].tokens[files[j].declared[k].begin].line, NULL );
				}
			}
		}
	}
	for ( i = region->macroBegin; i < region->macroEnd; i++ ) {
		AddFollowing( collect, file->macros[i].name, 0 );
	}
}

/* Adds the functions of one header that use a macro whose text says how they are compiled. */
static void SwitchUses( collect_t *collect, int fileIndex, int symbol, int text ) {
	const file_t *file = &files[fileIndex];
	int i;

	for ( i = 0; i < file->numTokens; i++ ) {
		int function;

		if ( file->tokens[i].symbol != symbol ) {
			continue;
		}
		function = FunctionAround( Declared( fileIndex ), i );
		if ( function >= 0 && file->declared[function].bodyOpen >= 0 && i > file->declared[function].bodyOpen ) {
			if ( text & TEXT_STATEMENT ) {
				AddSwitched( collect, fileIndex, function, 0, file->tokens[i].line, NULL );
			}
		} else if ( text & TEXT_BODY ) {
			AddMacroBody( collect, fileIndex, i );
		} else if ( text & TEXT_INLINING ) {
			AddSwitched( collect, fileIndex, function, ClassAround( fileIndex, i ), file->tokens[i].line,
				function < 0 ? "a function" : NULL );
		}
	}
	for ( i = 0; i < file->numMacros; i++ ) {
		if ( CountUses( file->macroTokens, file->macros[i].begin, file->macros[i].end, symbol ) ) {
			AddFollowing( collect, file->macros[i].name, text );
		}
	}
}

/* Collects the functions whose bodies change with `symbol` in the headers marked in `affected`,
   and in all others through the macros that follow from it. */
static void CollectSwitched( switch_t *into, int source, int symbol, const unsigned char *affected, int isGuard ) {
	collect_t collect;
	int i, j, k;

	memset( &collect, 0, sizeof( collect ) );
	collect.into = into;
	collect.isGuard = isGuard;
	AddFollowing( &collect, symbol, 0 );
	for ( i = 0; i < collect.numNames; i++ ) {
		int name = collect.names[i];
		int text = collect.texts[i] | MacroText( files[source].reach, name );
		int isTested = i > 0;

		for ( j = currentEditionFirstFile; j < numFiles; j++ ) {
			if ( j == source || !files[source].reach[j] || ( !i && !affected[j] ) ) {
				continue;
			}
			for ( k = 0; k < files[j].numRegions; k++ ) {
				if ( RegionNames( &files[j].regions[k], name ) ) {
					isTested = 1;
					SwitchRegion( &collect, j, &files[j].regions[k], source );
				}
			}
		}
		/* a list macro the header never tests is a way to share declarations, not a switch */
		text &= isTested ? ~0 : TEXT_INLINING;
		for ( j = currentEditionFirstFile; text && j < numFiles; j++ ) {
			if ( j != source && files[source].reach[j] && ( i || affected[j] ) ) {
				SwitchUses( &collect, j, name, text );
			}
		}
	}
	free( collect.seen );
	free( collect.names );
	free( collect.texts );
}

/* True when the macro only says which header declares a class: a header in `affected` declares it, and
   so does the file that sets the macro, or one it includes. Two declarations of one class are R1's
   business; no function is a twin. */
static int StandsIn( int definer, const unsigned char *affected, const switch_t *found ) {
	int i, node;

	for ( i = 0; i < found->numOwners; i++ ) {
		int isInAffected = 0, isInDefiner = 0;

		for ( node = symbolFirstNode[found->owners[i]]; node >= 0; node = nodes[node].nextSameName ) {
			if ( nodes[node].kind == N_TYPE && nodes[node].file >= currentEditionFirstFile ) {
				isInAffected |= affected[nodes[node].file];
				isInDefiner |= files[definer].reach[nodes[node].file] && !affected[nodes[node].file];
			}
		}
		if ( isInAffected && isInDefiner ) {
			return 1;
		}
	}
	return 0;
}

/* Records the switch when it changes a function, with its finding. Returns it, or NULL.
   `definer` is the file that sets the macro for the source, or -1. */
static switch_t *AddSwitch( int source, int symbol, int line, const unsigned char *affected, const char *setBy,
	int definer ) {
	file_t *file = &files[source];
	switch_t found;

	memset( &found, 0, sizeof( found ) );
	CollectSwitched( &found, source, symbol, affected, definer >= 0 && IsGuard( &files[definer], symbol ) );
	if ( !found.numFunctions || ( definer >= 0 && StandsIn( definer, affected, &found ) ) ) {
		return NULL;
	}
	Report( source, line, RULE_R17, -1, Format( "`%s`%s switches the body of %s%s for this source alone, as a called "
		"and an expanded twin would: drop the switch, keep one definition in the header for every source, and find the "
		"context in which the compiler calls or expands it as retail does", symbolText[symbol], setBy, found.first,
		found.numFunctions > 1 ? Format( " and of %d more", found.numFunctions - 1 ) : "" ) );
	found.symbol = symbol;
	found.finding = numFindings - 1;
	file->switches = Grow( file->switches, &file->switchCapacity, file->numSwitches + 1, sizeof( switch_t ) );
	file->switches[file->numSwitches] = found;
	return &file->switches[file->numSwitches++];
}

static int HasSwitch( const file_t *file, int symbol ) {
	int i;

	for ( i = 0; i < file->numSwitches; i++ ) {
		if ( file->switches[i].symbol == symbol ) {
			return 1;
		}
	}
	return 0;
}

/* The switches a source sets itself, for the headers it reads afterwards. */
static void CheckOwnSwitches( int source, const unsigned char *isTested, unsigned char *affected ) {
	const file_t *file = &files[source];
	int i, j;

	for ( i = 0; i < file->numMacros + file->numUndefs; i++ ) {
		int symbol = i < file->numMacros ? file->macros[i].name : file->undefs[i - file->numMacros].symbol;
		int first = 0;

		if ( symbol == sProgramSelector || HasSwitch( file, symbol )
			|| ( !isTested[symbol] && !( MacroText( file->reach, symbol ) & TEXT_INLINING ) ) ) {
			continue;
		}
		memset( affected, 0, (size_t)numFiles );
		for ( j = currentEditionFirstFile; j < numFiles; j++ ) {
			int line = j != source && file->reach[j] ? SetsFor( source, symbol, j ) : 0;

			affected[j] = line > 0;
			first = line && ( !first || line < first ) ? line : first;
		}
		if ( first ) {
			AddSwitch( source, symbol, first, affected, "", -1 );
		}
	}
}

/* True when another source of the same program reads `header` without the macro. A macro that every
   source of a program sets describes the program: it makes no twin. */
static int VariesInProgram( int header, int symbol, unsigned programs ) {
	int i;

	for ( i = currentEditionFirstFile; i < numFiles; i++ ) {
		if ( !files[i].isHeader && ( files[i].targets & programs ) && files[i].reach[header]
			&& !IsDefinedIn( files[i].reach, symbol, header ) ) {
			return 1;
		}
	}
	return 0;
}

/* The switches a source sets by including another file that defines them. */
static void CheckIncludedSwitches( int definer, const unsigned char *isTested, unsigned char *affected ) {
	const file_t *file = &files[definer];
	int source, i, j, k;

	for ( i = 0; i < file->numMacros; i++ ) {
		int symbol = file->macros[i].name;

		if ( symbol == sProgramSelector || !isTested[symbol] ) {
			continue;
		}
		for ( source = currentEditionFirstFile; source < numFiles; source++ ) {
			const file_t *user = &files[source];
			int first = -1, any = 0;

			if ( user->isHeader || source == definer || !user->targets || !user->reach[definer] || HasSwitch( user, symbol ) ) {
				continue;
			}
			for ( k = 0; k < user->numIncludes && first < 0; k++ ) {
				first = files[user->includes[k]].reach[definer] ? k : -1;
			}
			memset( affected, 0, (size_t)numFiles );
			for ( j = currentEditionFirstFile; j < numFiles; j++ ) {
				if ( j == source || j == definer || !user->reach[j] ) {
					continue;
				}
				for ( k = 0; k < files[j].numRegions && !RegionNames( &files[j].regions[k], symbol ); k++ ) {
				}
				if ( k == files[j].numRegions || !VariesInProgram( j, symbol, user->targets ) ) {
					continue;
				}
				/* the header must be read behind the definition */
				for ( k = 0; k < user->numIncludes; k++ ) {
					if ( !files[user->includes[k]].reach[j] ) {
						continue;
					}
					if ( k >= first ) {
						affected[j] = 1;
						any = 1;
						break;
					}
					if ( IsGuarded( &files[j] ) && !IsConditionalInclude( user, k ) ) {
						break;
					}
				}
			}
			if ( any ) {
				AddSwitch( source, symbol, user->includeLines[first], affected, Format( ", set in %s,", file->path ), definer );
			}
		}
	}
}

/* Finds the switches of every source that some unit compiles. */
static void CheckSwitches( int firstFile ) {
	unsigned char *isTested = Alloc( (size_t)numSymbols + 1 );		/* by symbol: some #if asks for it */
	unsigned char *affected = Alloc( (size_t)numFiles + 1 );
	int i, j, k;

	for ( i = firstFile; i < numFiles; i++ ) {
		for ( j = 0; j < files[i].numRegions; j++ ) {
			for ( k = 0; k < files[i].regions[j].numNames; k++ ) {
				isTested[files[i].regions[j].names[k]] = 1;
			}
		}
	}
	for ( i = firstFile; i < numFiles; i++ ) {
		if ( !files[i].isHeader && files[i].targets ) {
			CheckOwnSwitches( i, isTested, affected );
		}
	}
	for ( i = firstFile; i < numFiles; i++ ) {
		CheckIncludedSwitches( i, isTested, affected );
	}
	free( isTested );
	free( affected );
}

/* The compiler options of a unit in one string, for the /D options among them. */
static const char *UnitOptions( const json_t *unit ) {
	const json_t *command = JsonMember( unit, "build_command" );
	const json_t *evidence = JsonMember( unit, "recipe_evidence" );
	const json_t *flag = evidence ? JsonMember( evidence, "flags" ) : NULL;
	const char *text = command && command->kind == J_STRING ? command->string : "";

	for ( flag = flag && flag->kind == J_ARRAY ? flag->child : NULL; flag; flag = flag->next ) {
		if ( flag->kind == J_STRING && ( strstr( flag->string, "D" ) || strstr( text, "D " ) ) ) {
			text = Format( "%s %s", text, flag->string );
		}
	}
	return text;
}

/* Reads the next macro that a /D option sets; returns its symbol, or 0 at the end. */
static int NextOptionMacro( const char **at ) {
	const char *p;

	for ( p = *at; *p; p++ ) {
		const char *name;

		if ( ( *p != '/' && *p != '-' ) || p[1] != 'D' || ( p > *at && !isspace( (unsigned char)p[-1] ) && p[-1] != '"' ) ) {
			continue;
		}
		for ( name = p + 2; isspace( (unsigned char)*name ) || *name == '"' || *name == '\\'; name++ ) {
		}
		for ( p = name; isalnum( (unsigned char)*p ) || *p == '_'; p++ ) {
		}
		if ( p > name ) {
			*at = p;
			return Intern( name, (int)( p - name ) );
		}
		p = name - 1;
	}
	return 0;
}

/* True when the closure just computed names a function of the switch: its class, or the function
   itself when it has none. Constructors, operators and conversions are used without their
   name, so the class stands for every member. */
static int NamesSwitchedFunction( const switch_t *found ) {
	int i;

	for ( i = 0; i < found->numOwners; i++ ) {
		if ( found->owners[i] < numMemberSymbols && namedStamp[found->owners[i]] == closureStamp ) {
			return 1;
		}
	}
	return found->isAnyUnit;
}

static void ExplainFinding( int index ) {
	printf( "  %s:%d: %s [match] %s\n", files[findings[index].file].path, findings[index].line,
		ruleNames[findings[index].rule], findings[index].message );
}

/* The rules a unit breaks through the #defines of its source, not through what its function
   names: a #define marked as a fakematch, and a switch. Call it behind the unit's closure. */
static unsigned ChargeSwitches( const json_t *unit, const json_t *inputs, const int *roots, int numRoots, int explain ) {
	const char *options = UnitOptions( unit );
	const json_t *input;
	int sources[65], numSources = 0;
	unsigned mask = 0;
	int i, j;

	/* the unit's own source file, and the one that holds its function when that is another */
	for ( input = inputs->child; input && !numSources; input = input->next ) {
		int source = input->kind == J_STRING ? FindFile( input->string ) : -1;

		if ( source >= 0 && !files[source].isHeader ) {
			sources[numSources++] = source;
		}
	}
	for ( i = 0; i < numRoots; i++ ) {
		for ( j = 0; j < numSources && sources[j] != nodes[roots[i]].file; j++ ) {
		}
		if ( j == numSources && !files[nodes[roots[i]].file].isHeader ) {
			sources[numSources++] = nodes[roots[i]].file;
		}
	}
	for ( i = 0; i < numSources; i++ ) {
		const char *at = options;
		int symbol;

		while ( ( symbol = NextOptionMacro( &at ) ) != 0 ) {
			if ( symbol != sProgramSelector && !HasSwitch( &files[sources[i]], symbol ) ) {
				switch_t *found = AddSwitch( sources[i], symbol, 1, files[sources[i]].reach, ", set on the command line,", -1 );

				if ( found ) {
					found->isCommandLine = 1;
				}
			}
		}
		for ( j = 0; j < files[sources[i]].numMarkedDefines; j++ ) {
			int finding = files[sources[i]].markedDefines[j];

			mask |= 1u << RULE_R17;
			if ( explain && nodes[findings[finding].node].stamp != closureStamp ) {
				ExplainFinding( finding );
			}
		}
		for ( j = 0; j < files[sources[i]].numSwitches; j++ ) {
			const switch_t *found = &files[sources[i]].switches[j];
			int isSet = !found->isCommandLine;

			for ( at = options; !isSet && ( symbol = NextOptionMacro( &at ) ) != 0; ) {
				isSet = symbol == found->symbol;
			}
			if ( isSet && NamesSwitchedFunction( found ) ) {
				mask |= 1u << RULE_R17;
				if ( explain ) {
					ExplainFinding( found->finding );
				}
			}
		}
	}
	return mask;
}

/* Judges one unit: finds its function in its inputs and totals its rule status. */
static void JudgeUnit( targetTotals_t *totals, const json_t *unit, unsigned targetBit ) {
	const json_t *id = JsonMember( unit, "id" );
	const json_t *size = JsonMember( unit, "size" );
	const json_t *inputs = JsonMember( unit, "inputs" );
	const json_t *symbol = JsonMember( unit, "rebuilt_symbol" );
	const json_t *input;
	unsigned char *visible;
	unsigned mask = 0;
	sourceName_t source;
	const char *how = "file";
	int bytes, verified, i, node;
	int roots[64], numRoots = 0;
	unsigned char *seen = NULL;		/* the files compiled together with the function */
	int explain, allowHelpers;

	if ( !id || !size || !inputs || !JsonMember( unit, "match" ) ) {
		return;
	}
	bytes = (int)size->number;
	verified = JsonMember( unit, "recipe_evidence" ) != NULL;
	explain = explainUnit && !strcmp( explainUnit, id->string );
	visible = Alloc( (size_t)numFiles + 1 );
	for ( input = inputs->child; input; input = input->next ) {
		int fileIndex = input->kind == J_STRING ? FindFile( input->string ) : -1;

		if ( fileIndex < 0 ) {
			continue;		/* an evidence note, not a source */
		}
		for ( i = currentEditionFirstFile; i < numFiles; i++ ) {
			visible[i] |= files[fileIndex].reach[i];
		}
	}
	closureStamp++;
	if ( symbol && symbol->kind == J_STRING && SourceName( symbol->string, &source ) ) {
		numRoots = FindSource( &source, inputs, visible, roots, 64, &how );
	}
	if ( explain ) {
		printf( "%s: %s, %d bytes, source found by %s\n", id->string, verified ? "verified" : "candidate", bytes, how );
	}
	/* a first closure finds the helpers; where R18 does not allow them, the second one counts */
	numHelpersReached = 0;
	seen = CloseRoots( roots, numRoots, inputs, visible, seen, 0, targetBit, 1, &mask );
	allowHelpers = !numHelpersReached || MayUseAsmHelpers( roots, numRoots, !strcmp( how, "class" ), source.name, inputs,
		visible, targetBit );
	if ( explain || !allowHelpers ) {
		numHelpersReached = 0;
		mask = 0;
		closureStamp++;
		seen = CloseRoots( roots, numRoots, inputs, visible, seen, explain, targetBit, allowHelpers, &mask );
	}
	if ( !numRoots ) {
		/* the function was not found by name: charge everything its source files hold */
		for ( input = inputs->child; input; input = input->next ) {
			int fileIndex = input->kind == J_STRING ? FindFile( input->string ) : -1;

			if ( fileIndex < 0 || files[fileIndex].isHeader ) {
				continue;
			}
			for ( node = 0; node < numNodes; node++ ) {
				if ( nodes[node].file == fileIndex && nodes[node].stamp != closureStamp ) {
					mask |= Closure( node, visible, explain, targetBit, 0 );
				}
			}
		}
	}
	mask |= ChargeSwitches( unit, inputs, roots, numRoots, explain );
	free( visible );
	free( seen );

	if ( symbol && symbol->kind == J_STRING && inputs->child && inputs->child->kind == J_STRING ) {
		CountSharedSource( totals, inputs->child->string, symbol->string, bytes );
	}
	totals->numFunctions++;
	totals->numBytes += bytes;
	totals->byFunction += !strcmp( how, "function" );
	totals->byClass += !strcmp( how, "class" );
	totals->byFile += !strcmp( how, "file" );
	if ( verified ) {
		totals->verifiedFunctions++;
		totals->verifiedBytes += bytes;
	}
	if ( !mask ) {
		if ( verified ) {
			totals->ruleFunctions++;
			totals->ruleBytes += bytes;
		} else {
			totals->candidateRuleFunctions++;
			totals->candidateRuleBytes += bytes;
		}
	}
	for ( i = 0; i < NUM_MATCH_RULES; i++ ) {
		if ( mask & ( 1u << i ) ) {
			totals->pendingFunctions[i]++;
			totals->pendingBytes[i] += bytes;
		}
	}
	CountHelperUse( totals, id->string, bytes, mask != 0, explain );
	if ( explain ) {
		printf( "  status: %s\n", mask ? "MATCH-PENDING" : "matched under the rules" );
	}
	if ( unitsOut ) {
		fprintf( unitsOut, "%s\t%s\t%d\t%s\t%s\t%s\t", totals->id, id->string, bytes, verified ? "verified" : "candidate",
			mask ? "MATCH-PENDING" : "matched", how );
		for ( i = 0; i < NUM_MATCH_RULES; i++ ) {
			if ( mask & ( 1u << i ) ) {
				fprintf( unitsOut, "%s ", ruleNames[i] );
			}
		}
		fprintf( unitsOut, "\t%s\n", numHelpersReached ? helperUses[numHelperUses - 1].helpers : "" );
	}
}

/* Loads every source a list of units names. */
static void LoadUnitSources( const char *editionDir, const json_t *units ) {
	const json_t *unit, *input;

	for ( unit = units && units->kind == J_ARRAY ? units->child : NULL; unit; unit = unit->next ) {
		const json_t *inputs = JsonMember( unit, "inputs" );

		for ( input = inputs ? inputs->child : NULL; input; input = input->next ) {
			if ( input->kind == J_STRING && ( EndsWith( input->string, ".c" ) || EndsWith( input->string, ".cpp" )
				|| EndsWith( input->string, ".h" ) || EndsWith( input->string, ".hpp" ) ) ) {
				LoadFile( editionDir, input->string );
			}
		}
	}
}

/*
===============================================================================

EDITIONS AND REPORTS

===============================================================================
*/

static int CompareStrings( const void *a, const void *b ) {
	return strcmp( *(char *const *)a, *(char *const *)b );
}

/* Lists the *.json files of a directory, sorted. */
static int ListJson( const char *directory, char ***names ) {
	char **list = NULL;
	int count = 0, capacity = 0;
#if defined(_MSC_VER)
	struct _finddata_t entry;
	char *pattern = Format( "%s/*.json", directory );
	intptr_t handle = _findfirst( pattern, &entry );

	if ( handle != -1 ) {
		do {
			list = Grow( list, &capacity, count + 1, sizeof( char * ) );
			list[count++] = CopyString( entry.name, (int)strlen( entry.name ) );
		} while ( _findnext( handle, &entry ) == 0 );
		_findclose( handle );
	}
#else
	DIR *dir = opendir( directory );
	struct dirent *entry;

	while ( dir && ( entry = readdir( dir ) ) != NULL ) {
		if ( EndsWith( entry->d_name, ".json" ) ) {
			list = Grow( list, &capacity, count + 1, sizeof( char * ) );
			list[count++] = CopyString( entry->d_name, (int)strlen( entry->d_name ) );
		}
	}
	if ( dir ) {
		closedir( dir );
	}
#endif
	if ( count ) {
		qsort( list, (size_t)count, sizeof( char * ), CompareStrings );
	}
	*names = list;
	return count;
}

/* Records which executable compiles each file: every input of its units, and
   everything those inputs include. */
static void MarkTargetFiles( const json_t *units, unsigned bit ) {
	const json_t *unit, *input;
	int i;

	for ( unit = units && units->kind == J_ARRAY ? units->child : NULL; unit; unit = unit->next ) {
		const json_t *inputs = JsonMember( unit, "inputs" );

		for ( input = inputs ? inputs->child : NULL; input; input = input->next ) {
			int fileIndex = input->kind == J_STRING ? FindFile( input->string ) : -1;

			if ( fileIndex < 0 || ( files[fileIndex].targets & bit ) ) {
				continue;
			}
			for ( i = currentEditionFirstFile; i < numFiles; i++ ) {
				if ( files[fileIndex].reach[i] ) {
					files[i].targets |= bit;
				}
			}
		}
	}
}

/* The marked line of the comment that stands above `line`, or 0. A #pragma or an #ifdef may
   stand between the two, and a comment above an #ifdef is about both of its branches. */
static int MarkedLineAbove( const file_t *file, int line ) {
	while ( line > 1 && !( file->lineFlags[line - 1] & LF_CODE ) ) {
		int i, open = -1;

		if ( file->lineFlags[line - 1] & ( LF_COMMENT | LF_DIRECTIVE ) ) {
			line--;
			if ( file->lineFlags[line] & LF_PROBE ) {
				return line;
			}
			continue;
		}
		/* behind the #else: go to its #if */
		for ( i = 0; i < file->numBranches && file->branches[i].line < line; i++ ) {
			if ( file->branches[i].line == line - 1 && file->branches[i].kind == BRANCH_ELSE ) {
				open = i;
			}
		}
		if ( open >= 0 ) {
			int nested = 0;

			for ( i = open - 1; i >= 0 && ( nested || file->branches[i].kind != BRANCH_IF ); i-- ) {
				nested += file->branches[i].kind == BRANCH_ENDIF;
				nested -= file->branches[i].kind == BRANCH_IF;
			}
			open = i;
		}
		if ( open < 0 ) {
			break;
		}
		line = file->branches[open].line;
	}
	return 0;
}

/* The start of the "template <...>" in front of `begin`, or `begin`. */
static int TemplateHead( const token_t *tokens, int begin ) {
	int depth = 0;
	int i;

	for ( i = begin - 1; i >= 0; i-- ) {
		depth += tokens[i].symbol == sGreater;
		depth += tokens[i].symbol == sShiftRight ? 2 : 0;
		depth -= tokens[i].symbol == sLess;
		if ( tokens[i].symbol == sSemi || tokens[i].symbol == sRBrace || tokens[i].symbol == sLBrace ) {
			break;
		}
		if ( depth <= 0 ) {
			return i > 0 && !strcmp( Text( &tokens[i - 1] ), "template" ) ? i - 1 : begin;
		}
	}
	return begin;
}

/* R17: a declaration or function whose own comment marks it as a probe or a
   fakematch. The marker sits on the node's lines or in the comment just above. */
static void CheckMarkers( int firstNode ) {
	int node;

	for ( node = firstNode; node < numNodes; node++ ) {
		const file_t *file = &files[nodes[node].file];
		const token_t *tokens = ( nodes[node].flags & NF_IN_MACRO ) ? file->macroTokens : file->tokens;
		int first, last, line, marked;

		if ( nodes[node].flags & NF_GENERATED ) {
			continue;
		}
		first = last = nodes[node].line;
		if ( nodes[node].end > nodes[node].begin ) {
			int begin = nodes[node].begin;

			last = tokens[nodes[node].end - 1].line;
			if ( !( nodes[node].flags & NF_IN_MACRO ) && begin > 0 && tokens[begin - 1].symbol == sGreater ) {
				begin = TemplateHead( tokens, begin );
			}
			first = nodes[node].kind == N_MACRO ? nodes[node].line : tokens[begin].line;
		}
		marked = MarkedLineAbove( file, first );
		for ( line = first; !marked && line <= last && line <= file->numLines; line++ ) {
			if ( file->lineFlags[line] & LF_PROBE ) {
				marked = line;
			}
		}
		if ( marked ) {
			Report( nodes[node].file, marked, RULE_R17, node, "marked as a probe or a fakematch" );
			if ( nodes[node].kind == N_MACRO && !file->isHeader ) {
				/* a #define reaches the headers behind it: the mark is about the whole source */
				file_t *source = &files[nodes[node].file];

				source->markedDefines = Grow( source->markedDefines, &source->markedDefineCapacity,
					source->numMarkedDefines + 1, sizeof( int ) );
				source->markedDefines[source->numMarkedDefines++] = numFindings - 1;
			}
		}
	}
}

/* Checks one edition folder ("pc", "ps2"): its sources, then each target's units. */
static void CheckEdition( const char *root, const char *edition ) {
	char *editionDir = Format( "%s/%s", root, edition );
	char *configDir = Format( "%s/config", editionDir );
	char **names;
	int count = ListJson( configDir, &names );
	json_t **configs = Alloc( sizeof( json_t * ) * (size_t)( count + 1 ) );
	json_t ***shards = Alloc( sizeof( json_t ** ) * (size_t)( count + 1 ) );
	int firstFile = numFiles;
	int firstNode = numNodes;
	int i, j;

	currentEditionFirstFile = firstFile;
	for ( i = 0; i < count; i++ ) {
		const json_t *unitFiles, *name;
		int numShards = 0;

		configs[i] = JsonParseFile( Format( "%s/%s", configDir, names[i] ) );
		LoadUnitSources( editionDir, JsonMember( configs[i], "units" ) );
		unitFiles = JsonMember( configs[i], "unit_files" );
		for ( name = unitFiles ? unitFiles->child : NULL; name; name = name->next ) {
			numShards++;
		}
		shards[i] = Alloc( sizeof( json_t * ) * (size_t)( numShards + 1 ) );
		for ( j = 0, name = unitFiles ? unitFiles->child : NULL; name; name = name->next, j++ ) {
			shards[i][j] = JsonParseFile( Format( "%s/%s", editionDir, name->string ) );
			LoadUnitSources( editionDir, shards[i][j] );
		}
	}
	/* files may be added while lexing includes, so parse by index */
	for ( i = firstFile; i < numFiles; i++ ) {
		ParseMacros( i );
	}
	FindFragments( firstFile );
	for ( i = firstFile; i < numFiles; i++ ) {
		if ( files[i].fragment ) {
			ParseFragment( i );
		} else {
			ParseScope( i, 0, files[i].numTokens, 0 );
		}
	}
	LinkFragments( firstNode );
	ResolveTypeScopes( firstNode );
	ComputeReach( firstFile );
	for ( i = 0; i < count; i++ ) {
		MarkTargetFiles( JsonMember( configs[i], "units" ), 1u << ( i & 31 ) );
		for ( j = 0; shards[i][j]; j++ ) {
			MarkTargetFiles( shards[i][j], 1u << ( i & 31 ) );
		}
	}
	ResolveVariants( firstNode );
	CheckDuplicates( firstNode );
	CheckLocalPrototypes( firstNode );
	CheckMarkers( firstNode );
	CheckSwitches( firstFile );
	IndexMembers( firstNode );
	MarkAsmHelpers( editionDir, firstNode, configs, count );

	for ( i = 0; i < count; i++ ) {
		targetTotals_t *totals;
		const json_t *id = JsonMember( configs[i], "id" );
		const json_t *unit, *units;

		targets = Grow( targets, &targetCapacity, numTargets + 1, sizeof( *targets ) );
		totals = &targets[numTargets++];
		snprintf( totals->id, sizeof( totals->id ), "%s", id && id->kind == J_STRING ? id->string : names[i] );
		units = JsonMember( configs[i], "units" );
		for ( unit = units ? units->child : NULL; unit; unit = unit->next ) {
			JudgeUnit( totals, unit, 1u << ( i & 31 ) );
		}
		for ( j = 0; shards[i][j]; j++ ) {
			for ( unit = shards[i][j]->child; unit; unit = unit->next ) {
				JudgeUnit( totals, unit, 1u << ( i & 31 ) );
			}
		}
	}
}

/* Writes the committed report: totals, and the units R18 wants listed. It changes when a status
   changes, or when a unit begins or ceases to reach an original assembly helper. */
static void WriteJson( FILE *out ) {
	int counts[NUM_RULES];
	int i, j, rule;

	memset( counts, 0, sizeof( counts ) );
	for ( i = 0; i < numFindings; i++ ) {
		counts[findings[i].rule]++;
	}
	fprintf( out, "{\n  \"schema_version\": 1,\n  \"checker\": \"tools/rules/rules.c\",\n" );
	fprintf( out, "  \"rules\": \"docs/code-rules/rules.md\",\n  \"sources\": {\n    \"files\": %d,\n", numFiles );
	fprintf( out, "    \"match_findings\": {" );
	for ( rule = 0; rule < NUM_MATCH_RULES; rule++ ) {
		fprintf( out, "%s\"%s\": %d", rule ? ", " : "", ruleNames[rule], counts[rule] );
	}
	fprintf( out, "},\n    \"advisory_findings\": {" );
	for ( rule = NUM_MATCH_RULES; rule < NUM_RULES; rule++ ) {
		fprintf( out, "%s\"%s\": %d", rule > NUM_MATCH_RULES ? ", " : "", ruleNames[rule], counts[rule] );
	}
	fprintf( out, "}\n  },\n  \"targets\": [\n" );
	for ( i = 0; i < numTargets; i++ ) {
		const targetTotals_t *t = &targets[i];

		fprintf( out, "    {\n      \"id\": \"%s\",\n", t->id );
		fprintf( out, "      \"bytes_matched\": {\"functions\": %d, \"bytes\": %d},\n", t->numFunctions, t->numBytes );
		fprintf( out, "      \"verified\": {\"functions\": %d, \"bytes\": %d},\n", t->verifiedFunctions, t->verifiedBytes );
		fprintf( out, "      \"verified_under_rules\": {\"functions\": %d, \"bytes\": %d},\n", t->ruleFunctions, t->ruleBytes );
		fprintf( out, "      \"candidate_under_rules\": {\"functions\": %d, \"bytes\": %d},\n", t->candidateRuleFunctions,
			t->candidateRuleBytes );
		fprintf( out, "      \"match_pending\": {\"functions\": %d, \"bytes\": %d},\n",
			t->numFunctions - t->ruleFunctions - t->candidateRuleFunctions,
			t->numBytes - t->ruleBytes - t->candidateRuleBytes );
		fprintf( out, "      \"pending_by_rule\": {" );
		for ( rule = 0; rule < NUM_MATCH_RULES; rule++ ) {
			fprintf( out, "%s\"%s\": {\"functions\": %d, \"bytes\": %d}", rule ? ", " : "", ruleNames[rule],
				t->pendingFunctions[rule], t->pendingBytes[rule] );
		}
		fprintf( out, "},\n      \"one_function_several_addresses\": {\"functions\": %d, \"units\": %d, \"bytes\": %d}",
			t->sharedFunctions, t->sharedUnits, t->sharedBytes );
		fprintf( out, ",\n      \"source_found_by\": {\"function\": %d, \"class\": %d, \"file\": %d},\n",
			t->byFunction, t->byClass, t->byFile );
		fprintf( out, "      \"reaches_original_assembly_helper\": {\"functions\": %d, \"bytes\": %d, \"units\": [",
			t->helperFunctions, t->helperBytes );
		for ( j = 0, rule = 0; j < numHelperUses; j++ ) {
			if ( helperUses[j].target == i ) {
				fprintf( out, "%s\n        {\"id\": \"%s\", \"helpers\": \"%s\"}", rule++ ? "," : "", helperUses[j].unit,
					helperUses[j].helpers );
			}
		}
		fprintf( out, "%s]}\n    }%s\n", rule ? "\n      " : "", i + 1 < numTargets ? "," : "" );
	}
	fprintf( out, "  ]\n}\n" );
}

/* Prints every unit whose source reaches an original assembly helper (R18). */
static void WriteHelpers( FILE *out ) {
	int i;

	for ( i = 0; i < numHelperUses; i++ ) {
		fprintf( out, "%s: %s, %d bytes, %s, reaches an original assembly helper: %s\n", targets[helperUses[i].target].id,
			helperUses[i].unit, helperUses[i].bytes, helperUses[i].isPending ? "MATCH-PENDING" : "matched",
			helperUses[i].helpers );
	}
}

/* Prints the status table for the README. */
static void WriteMarkdown( FILE *out ) {
	int i;

	fprintf( out, "| Target | Bytes matched | Verified | Verified under the rules | MATCH-PENDING |\n" );
	fprintf( out, "| --- | ---: | ---: | ---: | ---: |\n" );
	for ( i = 0; i < numTargets; i++ ) {
		const targetTotals_t *t = &targets[i];

		fprintf( out, "| `%s` | %d | %d | %d | %d |\n", t->id, t->numBytes, t->verifiedBytes, t->ruleBytes,
			t->numBytes - t->ruleBytes - t->candidateRuleBytes );
	}
}

static void WriteSummary( FILE *out ) {
	int counts[NUM_RULES];
	int i, rule;

	memset( counts, 0, sizeof( counts ) );
	for ( i = 0; i < numFindings; i++ ) {
		counts[findings[i].rule]++;
	}
	fprintf( out, "%d source files, %d findings\n", numFiles, numFindings );
	for ( rule = 0; rule < NUM_RULES; rule++ ) {
		fprintf( out, "  %-4s %-8s %6d\n", ruleNames[rule], rule < NUM_MATCH_RULES ? "[match]" : "advisory", counts[rule] );
	}
	for ( i = 0; i < numTargets; i++ ) {
		const targetTotals_t *t = &targets[i];

		if ( !t->numFunctions ) {
			continue;
		}
		fprintf( out, "%s\n", t->id );
		fprintf( out, "  bytes matched:            %6d functions %9d bytes\n", t->numFunctions, t->numBytes );
		fprintf( out, "  verified:                 %6d functions %9d bytes\n", t->verifiedFunctions, t->verifiedBytes );
		fprintf( out, "  verified under the rules: %6d functions %9d bytes\n", t->ruleFunctions, t->ruleBytes );
		fprintf( out, "  MATCH-PENDING:            %6d functions %9d bytes\n",
			t->numFunctions - t->ruleFunctions - t->candidateRuleFunctions,
			t->numBytes - t->ruleBytes - t->candidateRuleBytes );
		for ( rule = 0; rule < NUM_MATCH_RULES; rule++ ) {
			if ( t->pendingFunctions[rule] ) {
				fprintf( out, "    %-4s %6d functions %9d bytes\n", ruleNames[rule], t->pendingFunctions[rule],
					t->pendingBytes[rule] );
			}
		}
		if ( t->sharedFunctions ) {
			fprintf( out, "  R34 review: %d source functions are each matched at several addresses (%d units, %d bytes)\n",
				t->sharedFunctions, t->sharedUnits, t->sharedBytes );
		}
		if ( t->helperFunctions ) {
			fprintf( out, "  R18 list: %d functions reach an original assembly helper (%d bytes; --helpers names them)\n",
				t->helperFunctions, t->helperBytes );
		}
	}
}

int main( int argc, char **argv ) {
	const char *root = ".";
	const char *jsonPath = NULL;
	const char *unitsPath = NULL;
	int listFindings = 0, check = 0, markdown = 0, listHelpers = 0;
	int i;

	for ( i = 1; i < argc; i++ ) {
		if ( !strcmp( argv[i], "--root" ) && i + 1 < argc ) {
			root = argv[++i];
		} else if ( !strcmp( argv[i], "--json" ) && i + 1 < argc ) {
			jsonPath = argv[++i];
		} else if ( !strcmp( argv[i], "--units" ) && i + 1 < argc ) {
			unitsPath = argv[++i];
		} else if ( !strcmp( argv[i], "--explain" ) && i + 1 < argc ) {
			explainUnit = argv[++i];
		} else if ( !strcmp( argv[i], "--findings" ) ) {
			listFindings = 1;
		} else if ( !strcmp( argv[i], "--check" ) ) {
			check = 1;
		} else if ( !strcmp( argv[i], "--markdown" ) ) {
			markdown = 1;
		} else if ( !strcmp( argv[i], "--helpers" ) ) {
			listHelpers = 1;
		} else {
			fprintf( stderr, "usage: rules [--root DIR] [--findings] [--units FILE] [--explain UNIT]\n"
				"             [--json FILE] [--check] [--markdown] [--helpers]\n" );
			return 2;
		}
	}
	InternKeywords();
	if ( unitsPath ) {
		unitsOut = fopen( unitsPath, "wb" );
		if ( !unitsOut ) {
			Fatal( "cannot write %s", unitsPath );
		}
		fprintf( unitsOut, "target\tunit\tbytes\tevidence\tstatus\tsource_found_by\trules\tasm_helpers\n" );
	}
	CheckEdition( root, "pc" );
	CheckEdition( root, "ps2" );
	if ( unitsOut ) {
		fclose( unitsOut );
	}
	if ( listFindings ) {
		for ( i = 0; i < numFindings; i++ ) {
			printf( "%s:%d: %s %s %s\n", files[findings[i].file].path, findings[i].line, ruleNames[findings[i].rule],
				findings[i].rule < NUM_MATCH_RULES ? "[match]" : "advisory", findings[i].message );
		}
	}
	if ( listHelpers ) {
		WriteHelpers( stdout );
	}
	if ( markdown ) {
		WriteMarkdown( stdout );
	}
	if ( check || jsonPath ) {
		char *path = jsonPath ? CopyString( jsonPath, (int)strlen( jsonPath ) ) : Format( "%s/reports/rules.json", root );

		if ( check ) {
			char *temporary = Format( "%s.new", path );
			char *expected, *actual;
			int expectedLength = 0, actualLength = 0;
			FILE *out = fopen( temporary, "wb" );

			if ( !out ) {
				Fatal( "cannot write %s", temporary );
			}
			WriteJson( out );
			fclose( out );
			actual = ReadFile( temporary, &actualLength );
			remove( temporary );
			expected = ReadFile( path, &expectedLength );
			if ( !expected || expectedLength != actualLength || memcmp( expected, actual, (size_t)actualLength ) ) {
				fprintf( stderr, "rules: %s is stale; run the rules command with --json %s\n", path, path );
				return 1;
			}
			printf( "Rule report is current.\n" );
		} else {
			FILE *out = fopen( path, "wb" );

			if ( !out ) {
				Fatal( "cannot write %s", path );
			}
			WriteJson( out );
			fclose( out );
		}
	}
	if ( !listFindings && !listHelpers && !markdown && !explainUnit ) {
		WriteSummary( stdout );
	}
	return 0;
}
