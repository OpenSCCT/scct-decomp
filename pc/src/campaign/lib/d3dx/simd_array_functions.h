// simd_array_functions.h -- the SSE routines of D3DX that transform whole arrays, one text for both objects
//
// Four elements are turned into columns, multiplied at once and turned back. SIMD(name) puts the prefix of the
// object in front of the name. LONGEST_SINGLE is the longest array that is left to the routine for one element.
// The file that includes this one defines both.

// The element at a byte offset from the current one
#define INPUT(offset) ((const __m64 *)((const BYTE *)in + (offset)))
#define INPUT_FLOAT(offset) ((const FLOAT *)((const BYTE *)in + (offset)))
#define OUTPUT(offset) ((__m64 *)((BYTE *)out + (offset)))
#define OUTPUT_FLOAT(offset) ((FLOAT *)((BYTE *)out + (offset)))

// Two floats from each of two places into one vector
#define LOAD_HALVES(v, low, high) _mm_loadh_pi(_mm_loadl_pi(v, low), high)

// The odd and the even elements of two vectors
#define EVEN(a, b) _mm_shuffle_ps(a, b, _MM_SHUFFLE(2, 0, 2, 0))
#define ODD(a, b) _mm_shuffle_ps(a, b, _MM_SHUFFLE(3, 1, 3, 1))

// sse_D3DXVec2TransformArray: points (x, y, 0, 1) times a matrix. Entry Vec2TransformArray of the
// table for the processor names it.
D3DXVECTOR4 *__stdcall SIMD(D3DXVec2TransformArray)(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count)
{
    UINT blocks = count > LONGEST_SINGLE ? count & ~3 : 0;
    UINT rest = count - blocks;
    blocks /= 4;
    D3DXVECTOR4 *result = out;
    UINT i;

    if (blocks) {
        MatrixElements e(*matrix);
        UINT inStride2 = 2 * inStride;
        UINT inStride3 = 3 * inStride;
        UINT outStride2 = 2 * outStride;
        UINT outStride3 = 3 * outStride;
        F32vec4 x, y, z, w;
        F32vec4 outX, outY, outZ, outW;

        for (i = 0; i < blocks; i++) {
            y = LOAD_HALVES(y, (const __m64 *)in, INPUT(inStride));
            x = y;
            w = LOAD_HALVES(w, INPUT(inStride2), INPUT(inStride3));
            x = EVEN(x, w);
            y = ODD(y, w);
            outX = x * e._11 + y * e._21 + e._41;
            outY = x * e._12 + y * e._22 + e._42;
            outZ = x * e._13 + y * e._23 + e._43;
            outW = x * e._14 + y * e._24 + e._44;
            x = unpack_low(outX, outY);
            y = unpack_high(outX, outY);
            z = unpack_low(outZ, outW);
            w = unpack_high(outZ, outW);
            _mm_storel_pi((__m64 *)out, x);
            // BUG: the library adds 8 to the typed pointer, so this half lands eight elements ahead
            _mm_storel_pi((__m64 *)(out + 8), z);
            _mm_storeh_pi(OUTPUT(outStride), x);
            _mm_storeh_pi(OUTPUT(outStride + 8), z);
            _mm_storel_pi(OUTPUT(outStride2), y);
            _mm_storel_pi(OUTPUT(outStride2 + 8), w);
            _mm_storeh_pi(OUTPUT(outStride3), y);
            _mm_storeh_pi(OUTPUT(outStride3 + 8), w);
            in = (const D3DXVECTOR2 *)((const BYTE *)in + 4 * inStride);
            out = (D3DXVECTOR4 *)((BYTE *)out + 4 * outStride);
        }
    }

    for (i = 0; i < rest; i++) {
        D3DXVec2Transform(out, in, matrix);
        out = (D3DXVECTOR4 *)((BYTE *)out + outStride);
        in = (const D3DXVECTOR2 *)((const BYTE *)in + inStride);
    }
    return result;
}

// sse_D3DXVec2TransformCoordArray: points times a matrix, divided by w. Entry Vec2TransformCoordArray
// of the table for the processor names it.
D3DXVECTOR2 *__stdcall SIMD(D3DXVec2TransformCoordArray)(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count)
{
    UINT blocks = count > LONGEST_SINGLE ? count & ~3 : 0;
    UINT rest = count - blocks;
    blocks /= 4;
    D3DXVECTOR2 *result = out;
    UINT i;

    if (blocks) {
        MatrixElements e(*matrix);
        UINT inStride2 = 2 * inStride;
        UINT inStride3 = 3 * inStride;
        UINT outStride2 = 2 * outStride;
        UINT outStride3 = 3 * outStride;
        F32vec4 x, y, w;
        F32vec4 outX, outY, outW, estimate;

        for (i = 0; i < blocks; i++) {
            y = LOAD_HALVES(y, (const __m64 *)in, INPUT(inStride));
            x = y;
            w = LOAD_HALVES(w, INPUT(inStride2), INPUT(inStride3));
            x = EVEN(x, w);
            y = ODD(y, w);
            outW = x * e._14 + y * e._24 + e._44;
            // One Newton step sharpens the estimate of 1 / w
            estimate = _mm_rcp_ps(outW);
            outW = _mm_sub_ps(_mm_add_ps(estimate, estimate), _mm_mul_ps(_mm_mul_ps(estimate, outW), estimate));
            outX = x * e._11 + y * e._21 + e._41;
            outX = outX * outW;
            outY = x * e._12 + y * e._22 + e._42;
            outY = outY * outW;
            x = unpack_low(outX, outY);
            y = unpack_high(outX, outY);
            _mm_storel_pi((__m64 *)out, x);
            _mm_storeh_pi(OUTPUT(outStride), x);
            _mm_storel_pi(OUTPUT(outStride2), y);
            _mm_storeh_pi(OUTPUT(outStride3), y);
            in = (const D3DXVECTOR2 *)((const BYTE *)in + 4 * inStride);
            out = (D3DXVECTOR2 *)((BYTE *)out + 4 * outStride);
        }
    }

    for (i = 0; i < rest; i++) {
        D3DXVec2TransformCoord(out, in, matrix);
        out = (D3DXVECTOR2 *)((BYTE *)out + outStride);
        in = (const D3DXVECTOR2 *)((const BYTE *)in + inStride);
    }
    return result;
}

// sse_D3DXVec2TransformNormalArray: directions times a matrix. Entry Vec2TransformNormalArray of the
// table for the processor names it.
D3DXVECTOR2 *__stdcall SIMD(D3DXVec2TransformNormalArray)(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count)
{
    UINT blocks = count > LONGEST_SINGLE ? count & ~3 : 0;
    UINT rest = count - blocks;
    blocks /= 4;
    D3DXVECTOR2 *result = out;
    UINT i;

    if (blocks) {
        MatrixElements e(*matrix);
        UINT inStride2 = 2 * inStride;
        UINT inStride3 = 3 * inStride;
        UINT outStride2 = 2 * outStride;
        UINT outStride3 = 3 * outStride;
        F32vec4 x, y, w;
        F32vec4 outX, outY;

        for (i = 0; i < blocks; i++) {
            y = LOAD_HALVES(y, (const __m64 *)in, INPUT(inStride));
            x = y;
            w = LOAD_HALVES(w, INPUT(inStride2), INPUT(inStride3));
            x = EVEN(x, w);
            y = ODD(y, w);
            outX = x * e._11 + y * e._21;
            outY = x * e._12 + y * e._22;
            x = unpack_low(outX, outY);
            y = unpack_high(outX, outY);
            _mm_storel_pi((__m64 *)out, x);
            _mm_storeh_pi(OUTPUT(outStride), x);
            _mm_storel_pi(OUTPUT(outStride2), y);
            _mm_storeh_pi(OUTPUT(outStride3), y);
            in = (const D3DXVECTOR2 *)((const BYTE *)in + 4 * inStride);
            out = (D3DXVECTOR2 *)((BYTE *)out + 4 * outStride);
        }
    }

    for (i = 0; i < rest; i++) {
        D3DXVec2TransformNormal(out, in, matrix);
        out = (D3DXVECTOR2 *)((BYTE *)out + outStride);
        in = (const D3DXVECTOR2 *)((const BYTE *)in + inStride);
    }
    return result;
}

// sse_D3DXVec3TransformArray: points times a matrix. Entry Vec3TransformArray of the table for the
// processor names it.
D3DXVECTOR4 *__stdcall SIMD(D3DXVec3TransformArray)(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count)
{
    UINT blocks = count > LONGEST_SINGLE ? count & ~3 : 0;
    UINT rest = count - blocks;
    blocks /= 4;
    D3DXVECTOR4 *result = out;
    UINT i;

    if (blocks) {
        MatrixElements e(*matrix);
        UINT inStride2 = 2 * inStride;
        UINT inStride3 = 3 * inStride;
        UINT outStride2 = 2 * outStride;
        UINT outStride3 = 3 * outStride;
        F32vec4 x, y, z, w;
        F32vec4 outX, outY, outZ, outW;

        for (i = 0; i < blocks; i++) {
            y = LOAD_HALVES(y, (const __m64 *)in, INPUT(inStride));
            x = y;
            w = LOAD_HALVES(w, INPUT(inStride2), INPUT(inStride3));
            x = EVEN(x, w);
            y = ODD(y, w);
            // BUG: the library adds 8 to the typed pointer, so this reads eight elements ahead
            z = EVEN(_mm_movelh_ps(_mm_load_ss((const FLOAT *)(in + 8)), _mm_load_ss(INPUT_FLOAT(inStride + 8))),
                     _mm_movelh_ps(_mm_load_ss(INPUT_FLOAT(inStride2 + 8)), _mm_load_ss(INPUT_FLOAT(inStride3 + 8))));
            outX = x * e._11 + y * e._21 + z * e._31 + e._41;
            outY = x * e._12 + y * e._22 + z * e._32 + e._42;
            outZ = x * e._13 + y * e._23 + z * e._33 + e._43;
            outW = x * e._14 + y * e._24 + z * e._34 + e._44;
            x = unpack_low(outX, outY);
            y = unpack_high(outX, outY);
            z = unpack_low(outZ, outW);
            w = unpack_high(outZ, outW);
            _mm_storel_pi((__m64 *)out, x);
            // BUG: the library adds 8 to the typed pointer, so this half lands eight elements ahead
            _mm_storel_pi((__m64 *)(out + 8), z);
            _mm_storeh_pi(OUTPUT(outStride), x);
            _mm_storeh_pi(OUTPUT(outStride + 8), z);
            _mm_storel_pi(OUTPUT(outStride2), y);
            _mm_storel_pi(OUTPUT(outStride2 + 8), w);
            _mm_storeh_pi(OUTPUT(outStride3), y);
            _mm_storeh_pi(OUTPUT(outStride3 + 8), w);
            in = (const D3DXVECTOR3 *)((const BYTE *)in + 4 * inStride);
            out = (D3DXVECTOR4 *)((BYTE *)out + 4 * outStride);
        }
    }

    for (i = 0; i < rest; i++) {
        SIMD(D3DXVec3Transform)(out, in, matrix);
        out = (D3DXVECTOR4 *)((BYTE *)out + outStride);
        in = (const D3DXVECTOR3 *)((const BYTE *)in + inStride);
    }
    return result;
}

// sse_D3DXVec3TransformCoordArray: points times a matrix, divided by w. Entry Vec3TransformCoordArray
// of the table for the processor names it.
D3DXVECTOR3 *__stdcall SIMD(D3DXVec3TransformCoordArray)(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count)
{
    UINT blocks = count > LONGEST_SINGLE ? count & ~3 : 0;
    UINT rest = count - blocks;
    blocks /= 4;
    D3DXVECTOR3 *result = out;
    UINT i;

    if (blocks) {
        MatrixElements e(*matrix);
        UINT inStride2 = 2 * inStride;
        UINT inStride3 = 3 * inStride;
        UINT outStride2 = 2 * outStride;
        UINT outStride3 = 3 * outStride;
        F32vec4 x, y, z, w;
        F32vec4 outX, outY, outZ, outW, estimate;

        for (i = 0; i < blocks; i++) {
            y = LOAD_HALVES(y, (const __m64 *)in, INPUT(inStride));
            x = y;
            w = LOAD_HALVES(w, INPUT(inStride2), INPUT(inStride3));
            x = EVEN(x, w);
            y = ODD(y, w);
            // BUG: the library adds 8 to the typed pointer, so this reads eight elements ahead
            z = EVEN(_mm_movelh_ps(_mm_load_ss((const FLOAT *)(in + 8)), _mm_load_ss(INPUT_FLOAT(inStride + 8))),
                     _mm_movelh_ps(_mm_load_ss(INPUT_FLOAT(inStride2 + 8)), _mm_load_ss(INPUT_FLOAT(inStride3 + 8))));
            outW = x * e._14 + y * e._24 + z * e._34 + e._44;
            // One Newton step sharpens the estimate of 1 / w
            estimate = _mm_rcp_ps(outW);
            outW = _mm_sub_ps(_mm_add_ps(estimate, estimate), _mm_mul_ps(_mm_mul_ps(estimate, outW), estimate));
            outX = x * e._11 + y * e._21 + z * e._31 + e._41;
            outX = outX * outW;
            outY = x * e._12 + y * e._22 + z * e._32 + e._42;
            outY = outY * outW;
            outZ = x * e._13 + y * e._23 + z * e._33 + e._43;
            x = unpack_low(outX, outY);
            outZ = outZ * outW;
            z = unpack_low(outZ, outW);
            _mm_storel_pi((__m64 *)out, x);
            _mm_storeh_pi(OUTPUT(outStride), x);
            // BUG: the library adds 8 to the typed pointer, so this z lands eight elements ahead
            _mm_store_ss((FLOAT *)(out + 8), z);
            z = _mm_movehl_ps(z, z);
            _mm_store_ss(OUTPUT_FLOAT(outStride + 8), z);
            y = unpack_high(outX, outY);
            _mm_storel_pi(OUTPUT(outStride2), y);
            _mm_storeh_pi(OUTPUT(outStride3), y);
            w = unpack_high(outZ, outW);
            _mm_store_ss(OUTPUT_FLOAT(outStride2 + 8), w);
            w = _mm_movehl_ps(w, w);
            _mm_store_ss(OUTPUT_FLOAT(outStride3 + 8), w);
            in = (const D3DXVECTOR3 *)((const BYTE *)in + 4 * inStride);
            out = (D3DXVECTOR3 *)((BYTE *)out + 4 * outStride);
        }
    }

    for (i = 0; i < rest; i++) {
        SIMD(D3DXVec3TransformCoord)(out, in, matrix);
        out = (D3DXVECTOR3 *)((BYTE *)out + outStride);
        in = (const D3DXVECTOR3 *)((const BYTE *)in + inStride);
    }
    return result;
}

// sse_D3DXVec3TransformNormalArray: directions times a matrix. Nothing sets outW; the places it fills
// are not stored. Entry Vec3TransformNormalArray of the table for the processor names it.
D3DXVECTOR3 *__stdcall SIMD(D3DXVec3TransformNormalArray)(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count)
{
    UINT blocks = count > LONGEST_SINGLE ? count & ~3 : 0;
    UINT rest = count - blocks;
    blocks /= 4;
    D3DXVECTOR3 *result = out;
    UINT i;

    if (blocks) {
        MatrixElements e(*matrix);
        UINT inStride2 = 2 * inStride;
        UINT inStride3 = 3 * inStride;
        UINT outStride2 = 2 * outStride;
        UINT outStride3 = 3 * outStride;
        F32vec4 x, y, z, w;
        F32vec4 outX, outY, outZ, outW;

        for (i = 0; i < blocks; i++) {
            y = LOAD_HALVES(y, (const __m64 *)in, INPUT(inStride));
            x = y;
            w = LOAD_HALVES(w, INPUT(inStride2), INPUT(inStride3));
            x = EVEN(x, w);
            y = ODD(y, w);
            // BUG: the library adds 8 to the typed pointer, so this reads eight elements ahead
            z = EVEN(_mm_movelh_ps(_mm_load_ss((const FLOAT *)(in + 8)), _mm_load_ss(INPUT_FLOAT(inStride + 8))),
                     _mm_movelh_ps(_mm_load_ss(INPUT_FLOAT(inStride2 + 8)), _mm_load_ss(INPUT_FLOAT(inStride3 + 8))));
            outX = x * e._11 + y * e._21 + z * e._31;
            outY = x * e._12 + y * e._22 + z * e._32;
            outZ = x * e._13 + y * e._23 + z * e._33;
            x = unpack_low(outX, outY);
            z = unpack_low(outZ, outW);
            _mm_storel_pi((__m64 *)out, x);
            _mm_storeh_pi(OUTPUT(outStride), x);
            // BUG: the library adds 8 to the typed pointer, so this z lands eight elements ahead
            _mm_store_ss((FLOAT *)(out + 8), z);
            z = _mm_movehl_ps(z, z);
            _mm_store_ss(OUTPUT_FLOAT(outStride + 8), z);
            y = unpack_high(outX, outY);
            _mm_storel_pi(OUTPUT(outStride2), y);
            _mm_storeh_pi(OUTPUT(outStride3), y);
            w = unpack_high(outZ, outW);
            _mm_store_ss(OUTPUT_FLOAT(outStride2 + 8), w);
            w = _mm_movehl_ps(w, w);
            _mm_store_ss(OUTPUT_FLOAT(outStride3 + 8), w);
            in = (const D3DXVECTOR3 *)((const BYTE *)in + 4 * inStride);
            out = (D3DXVECTOR3 *)((BYTE *)out + 4 * outStride);
        }
    }

    for (i = 0; i < rest; i++) {
        SIMD(D3DXVec3TransformNormal)(out, in, matrix);
        out = (D3DXVECTOR3 *)((BYTE *)out + outStride);
        in = (const D3DXVECTOR3 *)((const BYTE *)in + inStride);
    }
    return result;
}

// sse_D3DXVec4TransformArray: vectors times a matrix. Entry Vec4TransformArray of the table for
// the processor names it.
D3DXVECTOR4 *__stdcall SIMD(D3DXVec4TransformArray)(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR4 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count)
{
    UINT blocks = count > LONGEST_SINGLE ? count & ~3 : 0;
    UINT rest = count - blocks;
    blocks /= 4;
    D3DXVECTOR4 *result = out;
    UINT i;

    if (blocks) {
        MatrixElements e(*matrix);
        UINT inStride2 = 2 * inStride;
        UINT inStride3 = 3 * inStride;
        UINT outStride2 = 2 * outStride;
        UINT outStride3 = 3 * outStride;
        F32vec4 x, y, z, w, low, high;
        F32vec4 outX, outY, outZ, outW;

        for (i = 0; i < blocks; i++) {
            low = LOAD_HALVES(low, (const __m64 *)in, INPUT(inStride));
            high = LOAD_HALVES(high, INPUT(inStride2), INPUT(inStride3));
            x = EVEN(low, high);
            y = ODD(low, high);
            // BUG: the library adds 8 to the typed pointer, so this reads eight elements ahead
            low = LOAD_HALVES(low, (const __m64 *)(in + 8), INPUT(inStride + 8));
            high = LOAD_HALVES(high, INPUT(inStride2 + 8), INPUT(inStride3 + 8));
            z = EVEN(low, high);
            w = ODD(low, high);
            outX = x * e._11 + y * e._21 + z * e._31 + w * e._41;
            outY = x * e._12 + y * e._22 + z * e._32 + w * e._42;
            outZ = x * e._13 + y * e._23 + z * e._33 + w * e._43;
            outW = x * e._14 + y * e._24 + z * e._34 + w * e._44;
            x = unpack_low(outX, outY);
            low = unpack_high(outX, outY);
            z = unpack_low(outZ, outW);
            high = unpack_high(outZ, outW);
            _mm_storel_pi((__m64 *)out, x);
            // BUG: the library adds 8 to the typed pointer, so this half lands eight elements ahead
            _mm_storel_pi((__m64 *)(out + 8), z);
            _mm_storeh_pi(OUTPUT(outStride), x);
            _mm_storeh_pi(OUTPUT(outStride + 8), z);
            _mm_storel_pi(OUTPUT(outStride2), low);
            _mm_storel_pi(OUTPUT(outStride2 + 8), high);
            _mm_storeh_pi(OUTPUT(outStride3), low);
            _mm_storeh_pi(OUTPUT(outStride3 + 8), high);
            in = (const D3DXVECTOR4 *)((const BYTE *)in + 4 * inStride);
            out = (D3DXVECTOR4 *)((BYTE *)out + 4 * outStride);
        }
    }

    for (i = 0; i < rest; i++) {
        SIMD(D3DXVec4Transform)(out, in, matrix);
        out = (D3DXVECTOR4 *)((BYTE *)out + outStride);
        in = (const D3DXVECTOR4 *)((const BYTE *)in + inStride);
    }
    return result;
}
