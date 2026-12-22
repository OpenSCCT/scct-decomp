/* versus_d3dx_inflate_trees_fixed.cpp -- D3DX zlib: the tables of the fixed codes */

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


#include "versus_d3dx_infutil.h"

namespace D3DX {

// The fixed tables of inffixed.h.
extern inflate_huft fixed_tl[];
extern inflate_huft fixed_td[];

/* inflate_trees_fixed: return the tables of the fixed codes. */
int inflate_trees_fixed(uIntf *bl, uIntf *bd, inflate_huft **tl, inflate_huft **td, z_streamp z)
{
  static uInt fixed_bl = 9;
  static uInt fixed_bd = 5;
  *bl = fixed_bl;
  *bd = fixed_bd;
  *tl = fixed_tl;
  *td = fixed_td;
  return Z_OK;
}

} // namespace D3DX
