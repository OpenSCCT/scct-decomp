// spline.h -- resizes rows and images with cubic splines, in double and single precision
//
// Every name is invented: the library keeps none.
#ifndef CAMPAIGN_LIB_NVDXT_SPLINE_H
#define CAMPAIGN_LIB_NVDXT_SPLINE_H

void Resample(double *values, int count, double *output, int outputCount);          // 0x656b00
void GetSlopes(double *values, int count, double *slopes);                          // 0x656c20
void SolveEvenSlopes(double *values, int count);                                    // 0x656ca0
int Interpolate(double *places, double *values, int count, double *outputPlaces, double *output,
    int outputCount);                                                               // 0x656db0
int GetSlopes(double *places, double *values, double *slopes, int count);           // 0x656f80
int SolveTridiagonal(double *lower, double *diagonal, double *upper, double *values,
    int count);                                                                     // 0x657190
void Resize(double *values, int height, int width, double *output, int outputHeight,
    int outputWidth);                                                               // 0x657280

void Resample(float *values, int count, float *output, int outputCount);            // 0x657450
void GetSlopes(float *values, int count, float *slopes);                            // 0x657560
void SolveEvenSlopes(float *values, int count);                                     // 0x6575e0
int Interpolate(float *places, float *values, int count, float *outputPlaces, float *output,
    int outputCount);                                                               // 0x6576f0
int GetSlopes(float *places, float *values, float *slopes, int count);              // 0x6578b0
int SolveTridiagonal(float *lower, float *diagonal, float *upper, float *values,
    int count);                                                                     // 0x657aa0
void Resize(float *values, int height, int width, float *output, int outputHeight,
    int outputWidth);                                                               // 0x657b80

#endif // CAMPAIGN_LIB_NVDXT_SPLINE_H
