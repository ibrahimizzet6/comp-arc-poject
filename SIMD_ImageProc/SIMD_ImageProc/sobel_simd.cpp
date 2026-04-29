#include <immintrin.h>
#include "imgproc.h"

void sobel_simd(uint8_t* in, uint8_t* out, int w, int h, int c)
{
    auto idx = [&](int x, int y, int ch)
        {
            return (y * w + x) * 3 + ch;
        };

    for (int y = 1; y < h - 1; y++)
    {
        for (int x = 1; x < w - 16; x += 16)
        {
            for (int ch = 0; ch < 3; ch++)
            {
                __m128i left = _mm_loadu_si128((__m128i*) & in[idx(x - 1, y, ch)]);
                __m128i right = _mm_loadu_si128((__m128i*) & in[idx(x + 1, y, ch)]);

                __m128i diff = _mm_sub_epi8(right, left);

                __m128i absv = _mm_abs_epi8(diff);

                _mm_storeu_si128((__m128i*) & out[idx(x, y, ch)], absv);
            }
        }
    }
}