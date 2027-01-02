// target_comments.h -- the comments that a target writes into its tokens
//
// Every name of a class, a member or a method is invented: the library keeps none.
#ifndef CAMPAIGN_LIB_D3DX_TARGET_COMMENTS_H
#define CAMPAIGN_LIB_D3DX_TARGET_COMMENTS_H

#include "shader_target.h"

// The token that starts a comment of so many other tokens.
#define CommentToken(count) (((count) << 16) & 0x7fff0000 | 0xfffe)

// VIEW: part of CShaderTarget, to be joined with shader_target.h
class CCommentTarget : public CShaderTarget {
public:
    int WriteConstantTable();                                                       // 0x6e8e98
    int WriteDebugInfo();                                                           // 0x6e953d
};

#endif // CAMPAIGN_LIB_D3DX_TARGET_COMMENTS_H
