/* versus_speex_arch.h -- the arithmetic macros of the Speex 1.1.6 codec, float build

   Speex is an open source library: Copyright (C) 2002-2004 Jean-Marc Valin, BSD licence. Its code
   is written through macros that serve a fixed-point and a float build. The float forms only add
   brackets and casts, yet the compiler orders x87 loads by them, so the retail code needs them. */
#ifndef VERSUS_SPEEX_ARCH_H
#define VERSUS_SPEEX_ARCH_H

#define QCONST16(x, bits) (x)
#define NEG16(x) (-(x))
#define EXTRACT16(x) (x)
#define EXTEND32(x) (x)
#define SHR16(a, shift) (a)
#define SHL16(a, shift) (a)
#define SHR32(a, shift) (a)
#define SHL32(a, shift) (a)
#define PSHR32(a, shift) (a)
#define SATURATE16(x, a) (x)
#define SHR(a, shift) (a)
#define SHL(a, shift) (a)
#define PSHR(a, shift) (a)
#define SATURATE(x, a) (x)
#define ADD16(a, b) ((a) + (b))
#define SUB16(a, b) ((a) - (b))
#define ADD32(a, b) ((a) + (b))
#define SUB32(a, b) ((a) - (b))
#define ADD64(a, b) ((a) + (b))
#define MULT16_16_16(a, b) ((a) * (b))
#define MULT16_16(a, b) ((spx_word32_t)(a) * (spx_word32_t)(b))
#define MAC16_16(c, a, b) ((c) + (spx_word32_t)(a) * (spx_word32_t)(b))
#define MULT16_32_Q14(a, b) ((a) * (b))
#define MULT16_32_Q15(a, b) ((a) * (b))
#define MAC16_32_Q15(c, a, b) ((c) + (a) * (b))
#define MULT16_16_Q14(a, b) ((a) * (b))
#define MULT16_16_Q15(a, b) ((a) * (b))
#define PDIV32_16(a, b) ((a) / (b))
#define DIV32_16(a, b) ((a) / (b))

#endif
