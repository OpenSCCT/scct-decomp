// simd_vector_functions.h -- the SSE routines of D3DX for vectors, one text for the SSE and the SSE2 object
//
// Retail holds every routine twice, byte for byte the same but for the addresses. SIMD(name) puts the prefix of
// the object in front of the name. The file that includes this one defines it.

// The smallest squared length that is still normalised
#define SHORTEST_SQUARE 1.4210855e-14f

// sse_D3DXVec3Transform: a point times a matrix (x, y, z, 1). Entry Vec3Transform of the table for the processor
// names it.
D3DXVECTOR4 *__stdcall SIMD(D3DXVec3Transform)(
    D3DXVECTOR4 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix)
{
    __m128 xy;
    xy = _mm_loadl_pi(xy, (const __m64 *)vector);
    F32vec4 result;

    if (IsAligned(matrix)) {
        result = (F32vec4(AlignedRow(0)) * F32vec4(Splat(xy, 0))
                  + F32vec4(AlignedRow(1)) * F32vec4(Splat(xy, 1)))
            + (F32vec4(AlignedRow(2)) * F32vec4(_mm_set_ps1(vector->z)) + F32vec4(AlignedRow(3)));
    } else {
        result = (F32vec4(Row(0)) * F32vec4(Splat(xy, 0)) + F32vec4(Row(1)) * F32vec4(Splat(xy, 1)))
            + (F32vec4(Row(2)) * F32vec4(_mm_set_ps1(vector->z)) + F32vec4(Row(3)));
    }
    _mm_storeu_ps(&out->x, result);
    return out;
}

// sse_D3DXVec3TransformNormal: a direction times a matrix (x, y, z, 0). Entry Vec3TransformNormal of the table for
// the processor names it.
D3DXVECTOR3 *__stdcall SIMD(D3DXVec3TransformNormal)(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *normal, const D3DXMATRIX *matrix)
{
    if (IsAligned(matrix)) {
        __m128 xy;
        xy = _mm_loadl_pi(xy, (const __m64 *)normal);
        F32vec4 result = F32vec4(Splat(xy, 0)) * F32vec4(AlignedRow(0))
            + F32vec4(Splat(xy, 1)) * F32vec4(AlignedRow(1))
            + F32vec4(_mm_set_ps1(normal->z)) * F32vec4(AlignedRow(2));
        _mm_storel_pi((__m64 *)out, result);
        _mm_store_ss(&out->z, _mm_movehl_ps(result, result));
    } else {
        __m128 xy;
        xy = _mm_loadl_pi(xy, (const __m64 *)normal);
        F32vec4 result = F32vec4(Row(0)) * F32vec4(Splat(xy, 0))
            + F32vec4(Row(1)) * F32vec4(Splat(xy, 1))
            + F32vec4(Row(2)) * F32vec4(_mm_set_ps1(normal->z));
        _mm_storel_pi((__m64 *)out, result);
        _mm_store_ss(&out->z, _mm_movehl_ps(result, result));
    }
    return out;
}

// sse_D3DXVec3TransformCoord: a point times a matrix, divided by w. Entry Vec3TransformCoord of the table for the
// processor names it. One Newton step sharpens the estimate of 1 / w.
D3DXVECTOR3 *__stdcall SIMD(D3DXVec3TransformCoord)(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix)
{
    __m128 xy;
    xy = _mm_loadl_pi(xy, (const __m64 *)vector);

    if (IsAligned(matrix)) {
        F32vec4 result = (F32vec4(AlignedRow(0)) * F32vec4(Splat(xy, 0))
                          + F32vec4(AlignedRow(1)) * F32vec4(Splat(xy, 1)))
            + (F32vec4(AlignedRow(2)) * F32vec4(_mm_set_ps1(vector->z)) + F32vec4(AlignedRow(3)));
        __m128 inverse = _mm_rcp_ps(result);
        inverse = _mm_sub_ps(_mm_add_ps(inverse, inverse),
                             _mm_mul_ps(_mm_mul_ps(inverse, result), inverse));
        result = _mm_mul_ps(result, Splat(inverse, 3));
        _mm_storel_pi((__m64 *)out, result);
        _mm_store_ss(&out->z, _mm_movehl_ps(result, result));
    } else {
        F32vec4 result = (F32vec4(Row(0)) * F32vec4(Splat(xy, 0)) + F32vec4(Row(1)) * F32vec4(Splat(xy, 1)))
            + (F32vec4(Row(2)) * F32vec4(_mm_set_ps1(vector->z)) + F32vec4(Row(3)));
        __m128 inverse = _mm_rcp_ps(result);
        inverse = _mm_sub_ps(_mm_add_ps(inverse, inverse),
                             _mm_mul_ps(_mm_mul_ps(inverse, result), inverse));
        result = _mm_mul_ps(result, Splat(inverse, 3));
        _mm_storel_pi((__m64 *)out, result);
        _mm_store_ss(&out->z, _mm_movehl_ps(result, result));
    }
    return out;
}

// sse_D3DXVec4Transform: a vector times a matrix. Entry Vec4Transform of the table for the processor names it.
D3DXVECTOR4 *__stdcall SIMD(D3DXVec4Transform)(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *vector, const D3DXMATRIX *matrix)
{
    F32vec4 result;

    if (IsAligned(matrix)) {
        __m128 v = _mm_loadu_ps(&vector->x);
        result = (F32vec4(_mm_load_ps(matrix->m[0])) * F32vec4(Splat(v, 0))
                  + F32vec4(_mm_load_ps(matrix->m[1])) * F32vec4(Splat(v, 1)))
            + (F32vec4(_mm_load_ps(matrix->m[2])) * F32vec4(Splat(v, 2))
               + F32vec4(_mm_load_ps(matrix->m[3])) * F32vec4(Splat(v, 3)));
    } else {
        __m128 v = _mm_loadu_ps(&vector->x);
        result = (F32vec4(Row(0)) * F32vec4(Splat(v, 0)) + F32vec4(Row(1)) * F32vec4(Splat(v, 1)))
            + (F32vec4(Row(2)) * F32vec4(Splat(v, 2)) + F32vec4(Row(3)) * F32vec4(Splat(v, 3)));
    }
    _mm_storeu_ps(&out->x, result);
    return out;
}

// sse_D3DXVec2Normalize: the vector with length one, or zero for a vector that is too short. It stands in no
// table; the name follows from what it computes.
D3DXVECTOR2 *__stdcall SIMD(D3DXVec2Normalize)(D3DXVECTOR2 *out, const D3DXVECTOR2 *vector)
{
    F32vec1 x = _mm_set_ss(vector->x);
    F32vec1 y = _mm_set_ss(vector->y);
    F32vec1 square = x * x + y * y;

    if (_mm_comigt_ss(F32vec1(SHORTEST_SQUARE), square)) {
        _mm_store_ss(&out->x, _mm_setzero_ps());
        _mm_store_ss(&out->y, _mm_setzero_ps());
    } else {
        F32vec1 scale = _mm_rsqrt_ss(square);
        scale = (F32vec1(0.5f) * scale) * (F32vec1(3.0f) - (square * scale) * scale);
        _mm_store_ss(&out->x, scale * x);
        _mm_store_ss(&out->y, scale * y);
    }
    return out;
}

// sse_D3DXVec3Normalize: the vector with length one, or zero for a vector that is too short. Entry Vec3Normalize of
// the table for the processor names it.
D3DXVECTOR3 *__stdcall SIMD(D3DXVec3Normalize)(D3DXVECTOR3 *out, const D3DXVECTOR3 *vector)
{
    F32vec1 x = _mm_set_ss(vector->x);
    F32vec1 y = _mm_set_ss(vector->y);
    F32vec1 z = _mm_set_ss(vector->z);
    F32vec1 square = x * x + y * y + z * z;

    if (_mm_comigt_ss(F32vec1(SHORTEST_SQUARE), square)) {
        _mm_store_ss(&out->x, _mm_setzero_ps());
        _mm_store_ss(&out->y, _mm_setzero_ps());
        _mm_store_ss(&out->z, _mm_setzero_ps());
    } else {
        F32vec1 scale = _mm_rsqrt_ss(square);
        scale = (F32vec1(0.5f) * scale) * (F32vec1(3.0f) - (square * scale) * scale);
        _mm_store_ss(&out->x, scale * x);
        _mm_store_ss(&out->y, scale * y);
        _mm_store_ss(&out->z, scale * z);
    }
    return out;
}
