// simd_matrix_functions.h -- the SSE routines of D3DX for matrices, one text for both objects
//
// See simd_vector_functions.h for SIMD(name).

// Two floats into the low half of a vector, two into the high half
#define LOAD_HALVES(v, low, high) \
    _mm_loadh_pi(_mm_loadl_pi(v, (const __m64 *)&(low)), (const __m64 *)&(high))

// One row of the product of left and the matrix whose rows are r0 to r3
#define PRODUCT_ROW(i) \
    _mm_add_ps( \
        _mm_add_ps( \
            _mm_add_ps(_mm_mul_ps(_mm_set_ps1(left->m[i][0]), r0), \
                       _mm_mul_ps(_mm_set_ps1(left->m[i][1]), r1)), \
            _mm_mul_ps(_mm_set_ps1(left->m[i][2]), r2)), \
        _mm_mul_ps(_mm_set_ps1(left->m[i][3]), r3))

// LoadPlane: a plane, the high half first. The name is invented.
__forceinline __m128 LoadPlane(const __m64 *low, const __m64 *high)
{
    __m128 v;
    return _mm_loadl_pi(_mm_loadh_pi(v, high), low);
}

// The constants of D3DXMatrixRotationX. In the library they are local to it. The verifier takes a
// read-only table only as an external name.
extern __declspec(selectany) __declspec(align(16)) const FLOAT SIMD(RotationXAxisX)[4] = { 1.0f, 0.0f, 0.0f, 0.0f };
extern __declspec(selectany) __declspec(align(16)) const DWORD SIMD(RotationXSignX)[4] = { 0x80000000, 0, 0, 0 };
extern __declspec(selectany) __declspec(align(16)) const FLOAT SIMD(RotationXAxisW)[4] = { 0.0f, 0.0f, 0.0f, 1.0f };

// sse_D3DXMatrixRotationX: a rotation about the x axis. No entry of the table names it; the name follows from the
// matrix it builds.
D3DXMATRIX *__stdcall SIMD(D3DXMatrixRotationX)(D3DXMATRIX *out, FLOAT angle)
{
    __m128 rotation = SimdSineCosine(_mm_set_ps1(angle));
    __m128 w = _mm_load_ps(SIMD(RotationXAxisW));
    __m128 sign = _mm_load_ps((const FLOAT *)SIMD(RotationXSignX));
    __m128 x = _mm_load_ps(SIMD(RotationXAxisX));

    _mm_storeu_ps(&out->m[0][0], x);
    _mm_store_ss(&out->m[1][0], w);
    _mm_storel_pi((__m64 *)&out->m[1][1], rotation);
    _mm_storel_pi((__m64 *)&out->m[1][3], w);
    _mm_storel_pi((__m64 *)&out->m[2][1], _mm_xor_ps(_mm_shuffle_ps(rotation, rotation, 0x11), sign));
    _mm_store_ss(&out->m[2][3], w);
    _mm_storeu_ps(&out->m[3][0], w);
    return out;
}

// The constants of D3DXMatrixRotationY. In the library they are local to it. The verifier takes a
// read-only table only as an external name.
extern __declspec(selectany) __declspec(align(16)) const FLOAT SIMD(RotationYAxisW)[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
extern __declspec(selectany) __declspec(align(16)) const FLOAT SIMD(RotationYAxisY)[4] = { 0.0f, 1.0f, 0.0f, 0.0f };
extern __declspec(selectany) __declspec(align(16)) const DWORD SIMD(RotationYSignZ)[4] = { 0, 0, 0x80000000, 0 };
extern __declspec(selectany) __declspec(align(16)) const DWORD SIMD(RotationYMaskXZ)[4] = { 0xffffffff, 0, 0xffffffff, 0 };

// sse_D3DXMatrixRotationY: a rotation about the y axis. No entry of the table names it; the name follows from the
// matrix it builds.
D3DXMATRIX *__stdcall SIMD(D3DXMatrixRotationY)(D3DXMATRIX *out, FLOAT angle)
{
    __m128 mask = _mm_load_ps((const FLOAT *)SIMD(RotationYMaskXZ));
    __m128 sign = _mm_load_ps((const FLOAT *)SIMD(RotationYSignZ));
    __m128 rotation = SimdSineCosine(_mm_set_ps1(angle));

    rotation = _mm_and_ps(_mm_shuffle_ps(rotation, rotation, 0x50), mask);
    __m128 row2 = _mm_shuffle_ps(rotation, rotation, 0x46);
    _mm_storeu_ps(&out->m[0][0], _mm_xor_ps(rotation, sign));
    _mm_storeu_ps(&out->m[1][0], _mm_load_ps(SIMD(RotationYAxisY)));
    __m128 w = _mm_load_ps(SIMD(RotationYAxisW));
    _mm_storeu_ps(&out->m[2][0], row2);
    _mm_storeu_ps(&out->m[3][0], w);
    return out;
}

// sse_D3DXMatrixReflect: the reflection in a plane. Entry MatrixReflect of the table for the processor names it.
D3DXMATRIX *__stdcall SIMD(D3DXMatrixReflect)(D3DXMATRIX *out, const D3DXPLANE *plane)
{
    static __declspec(align(16)) FLOAT axisX[4] = { 1.0f, 0.0f, 0.0f, 0.0f };
    static __declspec(align(16)) FLOAT axisW[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    static __declspec(align(16)) FLOAT axisZ[4] = { 0.0f, 0.0f, 1.0f, 0.0f };
    static __declspec(align(16)) FLOAT minusTwo[4] = { -2.0f, -2.0f, -2.0f, 0.0f };
    static __declspec(align(16)) FLOAT axisY[4] = { 0.0f, 1.0f, 0.0f, 0.0f };
    static __declspec(align(16)) FLOAT half[4] = { 0.5f, 0.0f, 0.0f, 0.0f };
    static __declspec(align(16)) FLOAT three[4] = { 3.0f, 0.0f, 0.0f, 0.0f };
    static __declspec(align(16)) DWORD maskXYZ[4] = { 0xffffffff, 0xffffffff, 0xffffffff, 0 };

    __m128 p = LoadPlane((const __m64 *)&plane->a, (const __m64 *)&plane->c);

    __m128 square = _mm_and_ps(p, CONSTANT(maskXYZ));
    square = _mm_mul_ps(square, square);
    square = _mm_add_ps(square, _mm_movehl_ps(square, square));
    square = _mm_add_ss(square, _mm_shuffle_ps(square, square, 1));
    __m128 scale = _mm_rsqrt_ss(square);
    scale = _mm_mul_ss(
        _mm_mul_ss(_mm_load_ss(half), scale),
        _mm_sub_ss(_mm_load_ss(three), _mm_mul_ss(_mm_mul_ss(square, scale), scale)));
    p = _mm_mul_ps(p, _mm_shuffle_ps(scale, scale, 0));

    __m128 normal = _mm_mul_ps(CONSTANT(minusTwo), p);
    __m128 row0 = _mm_add_ps(_mm_mul_ps(normal, Splat(p, 0)), CONSTANT(axisX));
    __m128 row1 = _mm_add_ps(_mm_mul_ps(normal, Splat(p, 1)), CONSTANT(axisY));
    __m128 row2 = _mm_add_ps(_mm_mul_ps(normal, Splat(p, 2)), CONSTANT(axisZ));
    __m128 row3 = _mm_add_ps(_mm_mul_ps(normal, Splat(p, 3)), CONSTANT(axisW));
    _mm_storeu_ps(out->m[0], row0);
    _mm_storeu_ps(out->m[1], row1);
    _mm_storeu_ps(out->m[2], row2);
    _mm_storeu_ps(out->m[3], row3);
    return out;
}

// sse_D3DXMatrixMultiplyTranspose: the product of two matrices, transposed. Entry MatrixMultiplyTranspose of the
// table for the processor names it.
D3DXMATRIX *__stdcall SIMD(D3DXMatrixMultiplyTranspose)(
    D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right)
{
    __m128 r0, r1, r2, r3;
    r0 = LOAD_HALVES(r0, right->m[0][0], right->m[0][2]);
    r1 = LOAD_HALVES(r1, right->m[1][0], right->m[1][2]);
    r2 = LOAD_HALVES(r2, right->m[2][0], right->m[2][2]);
    r3 = LOAD_HALVES(r3, right->m[3][0], right->m[3][2]);

    __m128 row0 = PRODUCT_ROW(0);
    __m128 row1 = PRODUCT_ROW(1);
    __m128 row2 = PRODUCT_ROW(2);
    __m128 row3 = PRODUCT_ROW(3);

    __m128 low01 = _mm_unpacklo_ps(row0, row1);
    __m128 low23 = _mm_unpacklo_ps(row2, row3);
    _mm_storel_pi((__m64 *)&out->m[0][0], low01);
    _mm_storel_pi((__m64 *)&out->m[0][2], low23);
    _mm_storeh_pi((__m64 *)&out->m[1][0], low01);
    _mm_storeh_pi((__m64 *)&out->m[1][2], low23);

    __m128 high01 = _mm_unpackhi_ps(row0, row1);
    __m128 high23 = _mm_unpackhi_ps(row2, row3);
    _mm_storel_pi((__m64 *)&out->m[2][0], high01);
    _mm_storel_pi((__m64 *)&out->m[2][2], high23);
    _mm_storeh_pi((__m64 *)&out->m[3][0], high01);
    _mm_storeh_pi((__m64 *)&out->m[3][2], high23);
    return out;
}
