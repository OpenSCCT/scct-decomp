// versus_d3dx_deflate.h -- the private types and tables of the D3DX zlib copy's deflate side
//
// Derived from deflate.h and trees.c of zlib 1.1.3, Copyright (C) 1995-1998 Jean-loup Gailly and
// Mark Adler; the licence stands in versus_d3dx_deflate.cpp.
#ifndef VERSUS_D3DX_DEFLATE_H
#define VERSUS_D3DX_DEFLATE_H

#include "versus_d3dx_zlib.h"

namespace D3DX {

typedef unsigned short ush;
typedef unsigned short ushf;
typedef unsigned char uch;
typedef unsigned char uchf;
typedef unsigned long ulg;

#define Z_NULL 0
#define NIL 0
#define MIN_MATCH 3
#define MAX_MATCH 258
#define TOO_FAR 4096
#define Z_NO_FLUSH 0
#define Z_FINISH 4
#define Z_FILTERED 1
#define Z_HUFFMAN_ONLY 2

#define LENGTH_CODES 29

#define LITERALS  256

#define L_CODES (LITERALS+1+LENGTH_CODES)

#define D_CODES   30

#define BL_CODES  19

#define HEAP_SIZE (2*L_CODES+1)

#define MAX_BITS 15

typedef struct ct_data_s {
    union {
        ush  freq;
        ush  code;
    } fc;
    union {
        ush  dad;
        ush  len;
    } dl;
} ct_data;

#define Freq fc.freq

typedef struct static_tree_desc_s  static_tree_desc;

struct static_tree_desc_s {
    const ct_data *static_tree;  /* static tree or NULL */
    const int *extra_bits;       /* extra bits for each code or NULL */
    int     extra_base;          /* base index for extra_bits */
    int     elems;               /* max number of elements in the tree */
    int     max_length;          /* max bit length for the codes */
};

typedef struct tree_desc_s {
    ct_data *dyn_tree;
    int     max_code;
    static_tree_desc *stat_desc;
} tree_desc;

typedef ush Pos;
typedef Pos Posf;
typedef unsigned IPos;

// The deflate stream carries this private state through z_stream_s::state.
struct deflate_state {
    z_streamp strm;
    int   status;
    Bytef *pending_buf;
    ulg   pending_buf_size;
    Bytef *pending_out;
    int   pending;
    int   noheader;
    Byte  data_type;
    Byte  method;
    int   last_flush;

    uInt  w_size;
    uInt  w_bits;
    uInt  w_mask;

    Bytef *window;

    ulg window_size;

    Posf *prev;

    Posf *head;

    uInt  ins_h;
    uInt  hash_size;
    uInt  hash_bits;
    uInt  hash_mask;

    uInt  hash_shift;

    long block_start;

    uInt match_length;
    IPos prev_match;
    int match_available;
    uInt strstart;
    uInt match_start;
    uInt lookahead;

    uInt prev_length;

    uInt max_chain_length;

    uInt max_lazy_match;

    int level;
    int strategy;

    uInt good_match;

    int nice_match;

    struct ct_data_s dyn_ltree[HEAP_SIZE];
    struct ct_data_s dyn_dtree[2*D_CODES+1];
    struct ct_data_s bl_tree[2*BL_CODES+1];

    struct tree_desc_s l_desc;
    struct tree_desc_s d_desc;
    struct tree_desc_s bl_desc;

    ush bl_count[MAX_BITS+1];

    int heap[2*L_CODES+1];
    int heap_len;
    int heap_max;

    uch depth[2*L_CODES+1];

    uchf *l_buf;

    uInt  lit_bufsize;

    uInt last_lit;

    ushf *d_buf;

    ulg opt_len;
    ulg static_len;
    uInt matches;
    int last_eob_len;

    ush bi_buf;

    int bi_valid;

};

#define MIN_LOOKAHEAD (MAX_MATCH+MIN_MATCH+1)
/* Minimum amount of lookahead, except at the end of the input file.
 * See deflate.c for comments about the MIN_MATCH+1.
 */

#define MAX_DIST(s)  ((s)->w_size-MIN_LOOKAHEAD)
/* In order to simplify the code, particularly on 16 bit machines, match
 * distances are limited to MAX_DIST instead of WSIZE.
 */

typedef enum {
    need_more,      /* block not completed, need more input or more output */
    block_done,     /* block flush performed */
    finish_started, /* finish started, need only more output at next deflate */
    finish_done     /* finish done, accept no more input or output */
} block_state;

// The constant tables of trees.c. They are data outside this file's functions.
extern const int extra_lbits[LENGTH_CODES];
extern const int extra_dbits[D_CODES];
extern const uch bl_order[BL_CODES];
extern const ct_data static_ltree[L_CODES+2];
extern const ct_data static_dtree[D_CODES];
extern const int base_length[LENGTH_CODES];
extern const int base_dist[D_CODES];
extern static_tree_desc static_l_desc;
extern static_tree_desc static_d_desc;
extern static_tree_desc static_bl_desc;
extern const uch _length_code[];
extern const uch _dist_code[];

typedef block_state (*compress_func)(deflate_state *s, int flush);

/* Values for max_lazy_match, good_match and max_chain_length, depending on the pack level. */
typedef struct config_s {
    ush good_length;  /* reduce lazy search above this match length */
    ush max_lazy;     /* do not perform lazy search above this match length */
    ush nice_length;  /* quit search above this match length */
    ush max_chain;
    compress_func func;
} config;

extern const config configuration_table[10];

} // namespace D3DX

#endif
