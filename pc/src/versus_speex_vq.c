/* versus_speex_vq.c -- vector quantisation of the Speex codec library */

/* scal_quant: index of the first boundary a value does not pass. */
int scal_quant(float in, const float *boundary, int entries) {
    int i = 0;

    while (i < entries - 1 && in > boundary[0]) {
        boundary++;
        i++;
    }
    return i;
}

/* scal_quant32: the same for wide values. */
int scal_quant32(float in, const float *boundary, int entries) {
    int i = 0;

    while (i < entries - 1 && in > boundary[0]) {
        boundary++;
        i++;
    }
    return i;
}

/* vq_index: index of the codebook vector nearest to a vector. */
int vq_index(float *in, const float *codebook, int len, int entries) {
    int i, j;
    float min_dist = 0;
    int best_index = 0;

    for (i = 0; i < entries; i++) {
        float dist = 0;

        for (j = 0; j < len; j++) {
            float tmp = in[j] - *codebook++;

            dist += tmp * tmp;
        }
        if (i == 0 || dist < min_dist) {
            min_dist = dist;
            best_index = i;
        }
    }
    return best_index;
}

/* vq_nbest: the N codebook vectors nearest to a vector, with their distances. */
void vq_nbest(float *in, const float *codebook, int len, int entries, float *E, int N, int *nbest,
              float *best_dist, char *stack) {
    int i, j, k, used;

    used = 0;
    for (i = 0; i < entries; i++) {
        float dist = 0;

        for (j = 0; j < len; j++) {
            float tmp = in[j];

            dist += tmp * *codebook++;
        }
        dist = .5f * E[i] - dist;
        if (i < N || dist < best_dist[N - 1]) {
            for (k = N - 1; (k >= 1) && (k > used || dist < best_dist[k - 1]); k--) {
                best_dist[k] = best_dist[k - 1];
                nbest[k] = nbest[k - 1];
            }
            best_dist[k] = dist;
            nbest[k] = i;
            used++;
        }
    }
}

/* vq_nbest_sign: vq_nbest for a codebook whose vectors may be negated. */
void vq_nbest_sign(float *in, const float *codebook, int len, int entries, float *E, int N,
                   int *nbest, float *best_dist, char *stack) {
    int i, j, k, sign, used;

    used = 0;
    for (i = 0; i < entries; i++) {
        float dist = 0;

        for (j = 0; j < len; j++) {
            float tmp = in[j];

            dist += tmp * *codebook++;
        }
        if (dist > 0) {
            sign = 0;
            dist = -dist;
        } else {
            sign = 1;
        }
        dist += .5f * E[i];
        if (i < N || dist < best_dist[N - 1]) {
            for (k = N - 1; (k >= 1) && (k > used || dist < best_dist[k - 1]); k--) {
                best_dist[k] = best_dist[k - 1];
                nbest[k] = nbest[k - 1];
            }
            best_dist[k] = dist;
            nbest[k] = i;
            used++;
            if (sign) {
                nbest[k] += entries;
            }
        }
    }
}
