#include <immintrin.h>
#include "imgproc.h"

void brightness_simd(uint8_t* in, uint8_t* out, int size, int val)
{
    int i = 0;
    __m256i v = _mm256_set1_epi8((char)val);

    for (; i <= size - 32; i += 32)
    {
        __m256i data = _mm256_loadu_si256((__m256i*)(in + i));
        __m256i res = _mm256_adds_epi8(data, v);
        _mm256_storeu_si256((__m256i*)(out + i), res);
    }

    for (; i < size; i++)
    {
        int tmp = in[i] + val;
        if (tmp > 255) tmp = 255;
        if (tmp < 0) tmp = 0;
        out[i] = tmp;
    }
}