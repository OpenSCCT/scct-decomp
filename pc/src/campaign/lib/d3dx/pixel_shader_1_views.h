// pixel_shader_1_views.h -- more methods of the shader compiler's back end for ps_1_1 to ps_1_4
//
// Every name of a class, a member or a method is invented: the library keeps none.
#ifndef CAMPAIGN_LIB_D3DX_PIXEL_SHADER_1_VIEWS_H
#define CAMPAIGN_LIB_D3DX_PIXEL_SHADER_1_VIEWS_H

#include "pixel_shader_1.h"

// What a read of a texture at the coordinates of its own stage has in place of an operation.
#define CODE_SPECIAL_E1 0xe1000000

// VIEW: part of CPixelShader1, to be joined with pixel_shader_1.h
class CPixelShader1Rewriter : public CPixelShader1 {
public:
    int CheckClip();                                                                // 0x6cdc76
    int ReadTexcoordsDirectly();                                                    // 0x6cde9d
    int ReplaceNegation();                                                          // 0x6cdfbe
    int RemoveOutputMove();                                                         // 0x6ce1b5
    int MoveTextureConstants();                                                     // 0x6ce3d6
    int AddOutputMove();                                                            // 0x6ce57e
    int SplitSwizzles();                                                            // 0x6ce899
    int SplitInstruction();                                                         // 0x6cec32
    int JoinReflection(int bVaryingEye);                                            // 0x6cf1de
    int JoinSubtractedProduct();                                                    // 0x6cf7b3
    int JoinScale();                                                                // 0x6cf9f8
};

#endif // CAMPAIGN_LIB_D3DX_PIXEL_SHADER_1_VIEWS_H
