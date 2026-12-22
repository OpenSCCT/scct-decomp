/* versus_triangle_filter.c -- triangle kernel of the image resampler, beside the box filter */

/* triangle_filter: a tent of height one over the range from -1 to 1. */
double triangle_filter(double x)
{
    if (x < -1.0)
        return 0.0;
    if (x < 0.0)
        return 1.0 + x;
    if (x < 1.0)
        return 1.0 - x;
    return 0.0;
}
