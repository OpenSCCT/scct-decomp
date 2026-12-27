// spline.cpp -- resizes rows and images with cubic splines in double precision
//
// Every name is invented: the library keeps none.
#include <stddef.h>

#include "spline.h"

// Fits a cubic spline to evenly spaced values and reads it at other evenly spaced places.
// Invented name.
void Resample(double *values, int count, double *output, int outputCount)
{
    int i;
    double *slopes = new double[count];
    for (i = 0; i < count; i++) {
        slopes[i] = 0;
    }
    GetSlopes(values, count, slopes);
    double step = (double)(count - 1) / (double)(outputCount - 1);
    double constant;
    double linear;
    double square;
    double cube;
    int previous = -1;
    int index = 0;
    double position = 0;
    for (i = 0; i < outputCount; i++) {
        if (index != previous) {
            previous = index;
            constant = values[index];
            linear = slopes[index];
            double difference = values[index + 1] - values[index];
            square = 3.0 * difference - 2.0 * slopes[index] - slopes[index + 1];
            cube = slopes[index + 1] - 2.0 * difference + slopes[index];
        }
        double t = position - (double)index;
        output[i] = ((cube * t + square) * t + linear) * t + constant;
        position += step;
        index = (int)position;
    }
    if (slopes) {
        delete slopes;
    }
}

// Finds the slopes of the spline through evenly spaced values. Invented name.
void GetSlopes(double *values, int count, double *slopes)
{
    slopes[0] = 4.0 * values[1] - 5.0 * values[0] + values[2];
    for (int i = 1; i < count - 1; i++) {
        slopes[i] = 3.0 * (values[i + 1] - values[i - 1]);
    }
    slopes[count - 1] = 5.0 * values[count - 1] - (4.0 * values[count - 2] + values[count - 3]);
    SolveEvenSlopes(slopes, count);
}

// Solves the equations for the slopes when the values are evenly spaced. Invented name.
void SolveEvenSlopes(double *values, int count)
{
    int i;
    double *factors = new double[count];
    for (i = 0; i < count; i++) {
        factors[i] = 0;
    }
    values[0] = values[0] * 0.5;
    values[1] = (values[1] - values[0]) * 0.5;
    factors[1] = 2.0;
    for (i = 2; i < count - 1; i++) {
        factors[i] = 1.0 / (4.0 - factors[i - 1]);
        values[i] = (values[i] - values[i - 1]) / (4.0 - factors[i]);
    }
    factors[i] = 1.0 / (4.0 - factors[i - 1]);
    values[i] = (values[i] - 4.0 * values[i - 1]) / (2.0 - 4.0 * factors[i]);
    for (i = count - 2; i >= 0; i--) {
        values[i] = values[i] - factors[i + 1] * values[i + 1];
    }
    delete factors;
}

// Fits a cubic spline to values at any places and reads it at other places. Returns nonzero when
// a place lies outside. Invented name.
int Interpolate(double *places, double *values, int count, double *outputPlaces, double *output, int outputCount)
{
    int i;
    double *slopes = new double[count];
    for (i = 0; i < count; i++) {
        slopes[i] = 0;
    }
    int result = GetSlopes(places, values, slopes, count);
    if (result) {
        if (slopes) {
            delete slopes;
        }
        return result;
    }
    if (outputPlaces[0] < places[0] || outputPlaces[outputCount - 1] > places[count - 1]) {
        if (slopes) {
            delete slopes;
        }
        return -1;
    }
    double start;
    double constant;
    double linear;
    double square;
    double cube;
    int index = 0;
    double end = outputPlaces[0] - 1.0;
    for (i = 0; i < outputCount; i++) {
        double place = outputPlaces[i];
        if (place > end) {
            while (index < count && place > places[index]) {
                index++;
            }
            if (place < places[index]) {
                index++;
            }
            start = places[index];
            end = places[index + 1];
            double scale = 1.0 / (places[index + 1] - places[index]);
            double slope = (values[index + 1] - values[index]) * scale;
            constant = values[index];
            linear = slopes[index];
            square = (3.0 * slope - 2.0 * slopes[index] - slopes[index + 1]) * scale;
            cube = (slopes[index] + slopes[index + 1] - 2.0 * slope) * scale * scale;
        }
        double t = place - start;
        output[i] = ((cube * t + square) * t + linear) * t + constant;
    }
    if (slopes) {
        delete slopes;
    }
    return 0;
}

// Resizes an image, first the rows and then the columns. Invented name.
void Resize(double *values, int height, int width, double *output, int outputHeight, int outputWidth)
{
    int x;
    int y;
    double *column = new double[height];
    double *outputColumn = new double[outputHeight];
    int size = height * outputWidth;
    double *rows = new double[size];
    for (y = 0; y < height; y++) {
        column[y] = 0;
    }
    for (y = 0; y < outputHeight; y++) {
        outputColumn[y] = 0;
    }
    for (y = 0; y < size; y++) {
        rows[y] = 0;
    }
    for (y = 0; y < height; y++) {
        Resample(&values[y * width], width, &rows[y * outputWidth], outputWidth);
    }
    for (x = 0; x < outputWidth; x++) {
        for (y = 0; y < height; y++) {
            column[y] = rows[y * outputWidth + x];
        }
        Resample(column, height, outputColumn, outputHeight);
        for (y = 0; y < outputHeight; y++) {
            output[y * outputWidth + x] = outputColumn[y];
        }
    }
    if (column) {
        delete column;
    }
    if (outputColumn) {
        delete outputColumn;
    }
    if (rows) {
        delete rows;
    }
}
