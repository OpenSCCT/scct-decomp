// font_file.h -- what the reader of a font file and its image needs
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_FONT_FILE_H
#define CAMPAIGN_MAGMA_FONT_FILE_H

namespace magma {

// What a font file starts with.
extern const char *fontTag;

// The color of a pixel that is read past.
extern unsigned char skippedColor[3];

} // namespace magma

#endif // CAMPAIGN_MAGMA_FONT_FILE_H
