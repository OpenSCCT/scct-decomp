/* versus_d3dx_compress.cpp -- D3DX zlib: the one-call compress and uncompress interface */

/* zlib.h -- interface of the 'zlib' general purpose compression library
 * version 1.1.3, July 9th, 1998
 *
 * Copyright (C) 1995-1998 Jean-loup Gailly and Mark Adler
 *
 * This software is provided 'as-is', without any express or implied
 * warranty. In no event will the authors be held liable for any damages
 * arising from the use of this software.
 *
 * Permission is granted to anyone to use this software for any purpose,
 * including commercial applications, and to alter it and redistribute it
 * freely, subject to the following restrictions:
 *
 * 1. The origin of this software must not be misrepresented; you must not
 *    claim that you wrote the original software. If you use this software
 *    in a product, an acknowledgment in the product documentation would be
 *    appreciated but is not required.
 * 2. Altered source versions must be plainly marked as such, and must not be
 *    misrepresented as being the original software.
 * 3. This notice may not be removed or altered from any source distribution.
 *
 * Jean-loup Gailly        Mark Adler
 * jloup@gzip.org          madler@alumni.caltech.net
 */


#include "versus_d3dx_zlib.h"

#define Z_FINISH 4
#define Z_DEFAULT_COMPRESSION (-1)

#undef ZLIB_VERSION
#define ZLIB_VERSION "1.1.3"

namespace D3DX {
int deflate(z_streamp strm, int flush);
int deflateEnd(z_streamp strm);
int deflateInit_(z_streamp strm, int level, const char *version, int stream_size);
}

extern "C" int __cdecl inflateInit_(D3DX::z_streamp z, const char *version, int stream_size);
extern "C" int __cdecl inflate(D3DX::z_streamp z, int f);

/* uncompress: decompress a whole buffer in one call. */
extern "C" int __cdecl uncompress(D3DX::Bytef *dest, D3DX::uLongf *destLen,
                                  const D3DX::Bytef *source, D3DX::uLong sourceLen)
{
    D3DX::z_stream stream;
    int err;

    stream.next_in = (D3DX::Bytef *)source;
    stream.avail_in = (D3DX::uInt)sourceLen;

    stream.next_out = dest;
    stream.avail_out = (D3DX::uInt)*destLen;

    stream.zalloc = (D3DX::alloc_func)0;
    stream.zfree = (D3DX::free_func)0;

    err = inflateInit_(&stream, ZLIB_VERSION, sizeof(D3DX::z_stream));
    if (err != Z_OK) return err;

    err = inflate(&stream, Z_FINISH);
    if (err != Z_STREAM_END) {
        inflateEnd(&stream);
        return err == Z_OK ? Z_BUF_ERROR : err;
    }
    *destLen = stream.total_out;

    err = inflateEnd(&stream);
    return err;
}

/* compress2: compress a whole buffer in one call at a given level. */
int compress2(D3DX::Bytef *dest, D3DX::uLongf *destLen, const D3DX::Bytef *source,
              D3DX::uLong sourceLen, int level)
{
    D3DX::z_stream stream;
    int err;

    stream.next_in = (D3DX::Bytef *)source;
    stream.avail_in = (D3DX::uInt)sourceLen;
    stream.next_out = dest;
    stream.avail_out = (D3DX::uInt)*destLen;

    stream.zalloc = (D3DX::alloc_func)0;
    stream.zfree = (D3DX::free_func)0;
    stream.opaque = (D3DX::voidpf)0;

    err = D3DX::deflateInit_(&stream, level, ZLIB_VERSION, sizeof(D3DX::z_stream));
    if (err != Z_OK) return err;

    err = D3DX::deflate(&stream, Z_FINISH);
    if (err != Z_STREAM_END) {
        D3DX::deflateEnd(&stream);
        return err == Z_OK ? Z_BUF_ERROR : err;
    }
    *destLen = stream.total_out;

    err = D3DX::deflateEnd(&stream);
    return err;
}

/* compress: compress2 at the default level. */
int compress(D3DX::Bytef *dest, D3DX::uLongf *destLen, const D3DX::Bytef *source,
             D3DX::uLong sourceLen)
{
    return compress2(dest, destLen, source, sourceLen, Z_DEFAULT_COMPRESSION);
}
