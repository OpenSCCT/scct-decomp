#ifndef VERSUS_MATERIALS_TEXTURE_FORMAT_H
#define VERSUS_MATERIALS_TEXTURE_FORMAT_H

// Engine.Texture.ETextureFormat in the shipped Versus Engine.u package.
enum ETextureFormat {
    TEXF_P8, TEXF_RGBA7, TEXF_RGB16, TEXF_DXT1, TEXF_RGB8, TEXF_RGBA8,
    TEXF_NODATA, TEXF_DXT3, TEXF_DXT5, TEXF_L8, TEXF_G16, TEXF_RRRGGGBBB, TEXF_P4
};

enum ETexClampMode { TC_Wrap, TC_Clamp };

#endif
