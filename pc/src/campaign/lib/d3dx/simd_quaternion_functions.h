// simd_quaternion_functions.h -- quaternion routines in the SSE objects of D3DX that use plain C++
//
// Each of the two SSE objects has its own copy. SIMD(name) adds the prefix of the object.

// The axis that follows each axis
extern __declspec(selectany) const int SIMD(NextAxis)[3] = { 1, 2, 0 };

// sse_D3DXQuaternionRotationMatrix: the rotation of a matrix. Entry QuaternionRotationMatrix of the table for
// the processor names it. The calculation is that of c_D3DXQuaternionRotationMatrix.
D3DXQUATERNION *__stdcall SIMD(D3DXQuaternionRotationMatrix)(D3DXQUATERNION *out, const D3DXMATRIX *matrix)
{
    FLOAT trace = matrix->m[0][0] + matrix->m[1][1] + matrix->m[2][2];

    if (trace > 0.0f) {
        FLOAT root = (FLOAT)sqrt(trace + 1.0f) * 0.5f;
        out->w = root;
        FLOAT scale = 0.25f / root;
        out->x = (matrix->m[1][2] - matrix->m[2][1]) * scale;
        out->y = (matrix->m[2][0] - matrix->m[0][2]) * scale;
        out->z = (matrix->m[0][1] - matrix->m[1][0]) * scale;
    } else {
        FLOAT diagonal[3] = { matrix->m[0][0], matrix->m[1][1], matrix->m[2][2] };
        int i = diagonal[0] >= diagonal[1] ? 0 : 1;
        i = diagonal[i] >= diagonal[2] ? i : 2;
        int j = SIMD(NextAxis)[i];
        int k = SIMD(NextAxis)[j];
        FLOAT root = (FLOAT)sqrt(diagonal[i] - diagonal[j] - diagonal[k] + 1.0f) * 0.5f;
        (*out)[i] = root;
        FLOAT scale = 0.25f / root;
        (*out)[j] = (matrix->m[j][i] + matrix->m[i][j]) * scale;
        (*out)[k] = (matrix->m[k][i] + matrix->m[i][k]) * scale;
        out->w = (matrix->m[j][k] - matrix->m[k][j]) * scale;
    }
    return out;
}

extern __declspec(selectany) __declspec(align(16)) const FLOAT SIMD(Halves)[4] = { 0.5f, 0.5f, 0.5f, 0.5f };

extern __declspec(selectany) __declspec(align(16)) const DWORD SIMD(SignsYZ)[4] = { 0, 0x80000000, 0x80000000, 0 };

// sse_D3DXQuaternionRotationYawPitchRoll: the rotation by roll, then pitch, then yaw. Entry
// QuaternionRotationYawPitchRoll of the table for the processor names it. Each place of the result is the
// product of three half-angle functions plus or minus the product of the three others.
D3DXQUATERNION *__stdcall SIMD(D3DXQuaternionRotationYawPitchRoll)(
    D3DXQUATERNION *out, FLOAT yaw, FLOAT pitch, FLOAT roll)
{
    __m128 sines, cosines, first, second, pitches, yaws;

    sines = _mm_mul_ps(_mm_set_ps(0.0f, yaw, pitch, roll), _mm_load_ps(SIMD(Halves)));
    SimdSinesCosines(&sines, &sines, &cosines);
    second = _mm_shuffle_ps(sines, cosines, _MM_SHUFFLE(2, 1, 2, 1));
    first = _mm_shuffle_ps(sines, cosines, 0);
    pitches = _mm_shuffle_ps(second, second, _MM_SHUFFLE(3, 3, 1, 3));
    yaws = _mm_shuffle_ps(second, second, _MM_SHUFFLE(2, 2, 2, 0));
    first = _mm_shuffle_ps(first, first, _MM_SHUFFLE(2, 0, 2, 2));
    second = _mm_shuffle_ps(first, first, _MM_SHUFFLE(2, 0, 2, 2));
    first = _mm_mul_ps(first, pitches);
    first = _mm_mul_ps(first, yaws);
    pitches = _mm_shuffle_ps(pitches, pitches, _MM_SHUFFLE(1, 1, 0, 1));
    yaws = _mm_shuffle_ps(yaws, yaws, _MM_SHUFFLE(0, 0, 0, 1));
    second = _mm_mul_ps(second, pitches);
    second = _mm_mul_ps(second, yaws);
    second = _mm_xor_ps(second, _mm_load_ps((const FLOAT *)SIMD(SignsYZ)));
    first = _mm_add_ps(first, second);
    _mm_storeu_ps(&out->x, first);
    return out;
}
