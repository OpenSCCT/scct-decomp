// word_vector_storage.c -- functions at file offsets 0x650de0 to 0x650e70.

struct DwordVector { unsigned char allocator; unsigned *begin, *end, *limit; };

struct WordVector { unsigned char allocator; unsigned short *begin, *end, *limit; };

/* FAKEMATCH: the original passes a byte reference as a stack argument; this one-member struct
   only steers that stack slot. */
struct ByteRef { const unsigned char *ptr; };

/* FAKEMATCH: the original passes a position as a stack argument; this one-member struct only
   steers that stack slot. */
struct Position { unsigned *ptr; };

struct DwordVector *__fastcall create_vector(struct DwordVector *v, struct ByteRef allocator)
{
    v->allocator = *allocator.ptr;
    v->begin = 0;
    v->end = 0;
    v->limit = 0;
    return v;
}

int __fastcall dword_count(const struct DwordVector *v)
{
    if (!v->begin) return 0;
    return v->end - v->begin;
}

int __fastcall word_capacity(const struct WordVector *v)
{
    if (!v->begin) return 0;
    return v->limit - v->begin;
}

extern void free_storage(void *p);

void __fastcall destroy_vector(struct DwordVector *v)
{
    free_storage(v->begin);
    v->begin = 0;
    v->end = 0;
    v->limit = 0;
}

unsigned *__fastcall erase_dwords(struct DwordVector *v, struct Position first, struct Position last)
{
    unsigned *out = first.ptr;
    unsigned *in = last.ptr;
    unsigned *end = v->end;
    while (in != end) *out++ = *in++;
    v->end = out;
    return first.ptr;
}

#define DEFINE_CONSTRUCT_RANGE(Type, Name) \
    Type *__stdcall construct_##Name(const Type *first, const Type *last, Type *out) \
    { \
        while (first != last) { \
            if (out) *out = *first; \
            ++first; \
            ++out; \
        } \
        return out; \
    }

DEFINE_CONSTRUCT_RANGE(unsigned short, words)
DEFINE_CONSTRUCT_RANGE(unsigned, dwords)

void __stdcall fill_words(unsigned short *out, unsigned count, const unsigned short *value)
{
    for (; count > 0; --count, ++out) {
        if (out) *out = *value;
    }
}

struct Node {
    struct Node *left, *parent, *right;
    unsigned value, color;
};

/* FAKEMATCH: the original members in this range are not recovered; these padding members are not
   named by offset and only push later members into place. */
struct Tree { unsigned reserved; struct Node *head; };

/* FAKEMATCH: the original passes a node reference as a stack argument; this one-member struct
   only steers that stack slot. */
struct NodeRef { struct Node *ptr; };

/* FAKEMATCH: the original passes a color word as a stack argument; this one-member struct only
   steers that stack slot. */
struct Color { unsigned value; };

extern struct Node *nil;
extern void *allocate_node(unsigned size);

struct Node *tree_minimum(struct Node *node)
{
    while (node->left != nil) node = node->left;
    return node;
}

struct Node *__fastcall make_node(struct Tree *tree, struct NodeRef parent, struct Color color)
{
    struct Node *node = allocate_node(sizeof(*node));
    node->parent = parent.ptr;
    node->color = color.value;
    return node;
}

void __fastcall rotate_left(struct Tree *tree, struct NodeRef root)
{
    struct Node *x = root.ptr;
    struct Node *y = x->right;
    x->right = y->left;
    if (y->left != nil) y->left->parent = x;
    y->parent = x->parent;
    if (x == tree->head->parent) tree->head->parent = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->left = x;
    x->parent = y;
}

void __fastcall rotate_right(struct Tree *tree, struct NodeRef root)
{
    struct Node *x = root.ptr;
    struct Node *y = x->left;
    x->left = y->right;
    if (y->right != nil) y->right->parent = x;
    y->parent = x->parent;
    if (x == tree->head->parent) tree->head->parent = y;
    else if (x == x->parent->right) x->parent->right = y;
    else x->parent->left = y;
    y->right = x;
    x->parent = y;
}

void __stdcall fill_dwords(unsigned *out, unsigned count, const unsigned *source)
{
    for (; count > 0; --count, ++out) {
        if (out) *out = *source;
    }
}

#define DEFINE_COPY(Type, Name) \
    Type *copy_##Name(const Type *first, const Type *last, Type *out) \
    { \
        while (first != last) *out++ = *first++; \
        return out; \
    } \
    void init_##Name(Type *out, const Type *source) \
    { \
        if (out) *out = *source; \
    }

DEFINE_COPY(unsigned short, word)
DEFINE_COPY(unsigned, dword)
