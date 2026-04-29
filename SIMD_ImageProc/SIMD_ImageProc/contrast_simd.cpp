#include <immintrin.h>
#include "imgproc.h"

void contrast_simd(uint8_t* in, uint8_t* out, int size)
{
    // ===== MIN-MAX =====
    uint8_t minVal = 255;
    uint8_t maxVal = 0;

    for (int i = 0; i < size; i++)
    {
        if (in[i] < minVal) minVal = in[i];
        if (in[i] > maxVal) maxVal = in[i];
    }

    int range = maxVal - minVal;
    if (range == 0) range = 1;

    int scale = 255 / range;

    __m128i minv = _mm_set1_epi16(minVal);
    __m128i scalev = _mm_set1_epi16(scale);

    int i = 0;

    // ===== SIMD LOOP (16 pixels per iteration) =====
    for (; i <= size - 16; i += 16)
    {
        __m128i data8 = _mm_loadu_si128((__m128i*)(in + i));

        // expand 8-bit ? 16-bit (low + high safe split)
        __m128i low = _mm_unpacklo_epi8(data8, _mm_setzero_si128());
        __m128i high = _mm_unpackhi_epi8(data8, _mm_setzero_si128());

        // process low
        __m128i subL = _mm_sub_epi16(low, minv);
        __m128i mulL = _mm_mullo_epi16(subL, scalev);

        // process high
        __m128i subH = _mm_sub_epi16(high, minv);
        __m128i mulH = _mm_mullo_epi16(subH, scalev);

        // pack back safely (SATURATED)
        __m128i result = _mm_packus_epi16(mulL, mulH);

        _mm_storeu_si128((__m128i*)(out + i), result);
    }

    // ===== REMAINDER =====
    for (; i < size; i++)
    {
        int val = (in[i] - minVal) * 255 / range;

        if (val < 0) val = 0;
        if (val > 255) val = 255;

        out[i] = (uint8_t)val;
    }
}