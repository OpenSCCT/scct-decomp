// simd_plane_functions.h -- the SSE routines of D3DX for planes and quaternions, one text for both objects
//
// See simd_vector_functions.h for SIMD(name).

// LoadPoint: a point as z, 0, x, y. The name is invented.
__forceinline __m128 LoadPoint(const FLOAT *z, const __m64 *xy)
{
    return _mm_loadh_pi(_mm_load_ss(z), xy);
}

// sse_D3DXPlaneNormalize: the plane with a normal of length one, or zero when the normal is too short. Entry
// PlaneNormalize of the table for the processor names it.
D3DXPLANE *__stdcall SIMD(D3DXPlaneNormalize)(D3DXPLANE *out, const D3DXPLANE *plane)
{
    F32vec1 a = _mm_set_ss(plane->a);
    F32vec1 b = _mm_set_ss(plane->b);
    F32vec1 c = _mm_set_ss(plane->c);
    F32vec1 square = a * a + b * b + c * c;

    if (_mm_comigt_ss(F32vec1(SHORTEST_SQUARE), square)) {
        _mm_store_ss(&out->a, _mm_setzero_ps());
        _mm_store_ss(&out->b, _mm_setzero_ps());
        _mm_store_ss(&out->c, _mm_setzero_ps());
        _mm_store_ss(&out->d, _mm_setzero_ps());
    } else {
        F32vec1 scale = _mm_rsqrt_ss(square);
        scale = (F32vec1(0.5f) * scale) * (F32vec1(3.0f) - (square * scale) * scale);
        _mm_store_ss(&out->a, scale * a);
        _mm_store_ss(&out->b, scale * b);
        _mm_store_ss(&out->c, scale * c);
        _mm_store_ss(&out->d, scale * F32vec1(_mm_set_ss(plane->d)));
    }
    return out;
}

// sse_D3DXPlaneFromPoints: the plane through three points. Entry PlaneFromPoints of the table for the processor
// names it.
D3DXPLANE *__stdcall SIMD(D3DXPlaneFromPoints)(
    D3DXPLANE *out, const D3DXVECTOR3 *first, const D3DXVECTOR3 *second, const D3DXVECTOR3 *third)
{
    static __declspec(align(16)) DWORD signBits[4] = { 0x80000000, 0x80000000, 0x80000000, 0x80000000 };
    static __declspec(align(16)) FLOAT half[4] = { 0.5f, 0.0f, 0.0f, 0.0f };
    static __declspec(align(16)) FLOAT three[4] = { 3.0f, 0.0f, 0.0f, 0.0f };

    __m128 a = LoadPoint(&first->z, (const __m64 *)&first->x);
    __m128 b = LoadPoint(&second->z, (const __m64 *)&second->x);
    __m128 c = LoadPoint(&third->z, (const __m64 *)&third->x);
    __m128 side1 = _mm_sub_ps(a, b);
    __m128 side2 = _mm_sub_ps(a, c);
    __m128 normal = _mm_sub_ps(
        _mm_mul_ps(_mm_shuffle_ps(side2, side2, 0x78), _mm_shuffle_ps(side1, side1, 0x63)),
        _mm_mul_ps(_mm_shuffle_ps(side1, side1, 0x78), _mm_shuffle_ps(side2, side2, 0x63)));

    __m128 square = _mm_mul_ps(normal, normal);
    square = _mm_add_ps(square, _mm_movehl_ps(square, square));
    square = _mm_add_ss(square, _mm_shuffle_ps(square, square, 1));
    __m128 scale = _mm_rsqrt_ss(square);
    scale = _mm_mul_ss(_mm_mul_ss(CONSTANT(half), scale),
                       _mm_sub_ss(CONSTANT(three), _mm_mul_ss(_mm_mul_ss(square, scale), scale)));
    normal = _mm_mul_ps(normal, _mm_shuffle_ps(scale, scale, 0));
    _mm_storeu_ps(&out->a, normal);

    // d is minus the distance of the first point along the normal
    normal = _mm_mul_ps(normal, _mm_shuffle_ps(a, a, 0x0e));
    normal = _mm_add_ss(normal, _mm_add_ss(_mm_movehl_ps(square, normal), _mm_shuffle_ps(normal, normal, 0x55)));
    _mm_store_ss(&out->d, _mm_xor_ps(normal, CONSTANT(signBits)));
    return out;
}

// sse_D3DXQuaternionInverse: the conjugate divided by the squared length. Entry QuaternionInverse of the SSE table
// names it; the SSE2 copy stands in no table. One Newton step sharpens the estimate of the quotient.
D3DXQUATERNION *__stdcall SIMD(D3DXQuaternionInverse)(D3DXQUATERNION *out, const D3DXQUATERNION *rotation)
{
    static __declspec(align(16)) FLOAT signs[4] = { -1.0f, -1.0f, -1.0f, 1.0f };
    __m128 q, square, inverse;

    q = _mm_loadl_pi(q, (const __m64 *)&rotation->x);
    q = _mm_loadh_pi(q, (const __m64 *)&rotation->z);
    square = _mm_mul_ps(q, q);
    square = _mm_add_ps(square, _mm_movehl_ps(square, square));
    square = _mm_add_ss(square, _mm_shuffle_ps(square, square, 0x55));
    inverse = _mm_rcp_ss(square);
    square = _mm_sub_ss(_mm_add_ss(inverse, inverse), _mm_mul_ss(_mm_mul_ss(inverse, square), inverse));
    square = _mm_shuffle_ps(square, square, 0);
    q = _mm_mul_ps(q, CONSTANT(signs));
    q = _mm_mul_ps(q, square);
    _mm_storeu_ps(&out->x, q);
    return out;
}
