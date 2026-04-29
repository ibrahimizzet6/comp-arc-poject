#include <immintrin.h>
#include "imgproc.h"

void grayscale_simd(uint8_t* in, uint8_t* out, int size)
{
    int i = 0;

    for (; i <= size - 32; i += 32)
    {
        __m256i data = _mm256_loadu_si256((__m256i*)(in + i));

        __m256i zero = _mm256_setzero_si256();

        // unpack 8-bit -> 16-bit
        __m256i lo = _mm256_unpacklo_epi8(data, zero);
        __m256i hi = _mm256_unpackhi_epi8(data, zero);

        // sum adjacent bytes (rough grayscale approximation)
        __m256i sum_lo = _mm256_add_epi16(lo, _mm256_srli_epi16(lo, 8));
        __m256i sum_hi = _mm256_add_epi16(hi, _mm256_srli_epi16(hi, 8));

        // average approximation (/3 yerine fast shift)
        sum_lo = _mm256_srli_epi16(sum_lo, 2);
        sum_hi = _mm256_srli_epi16(sum_hi, 2);

        // pack back to 8-bit
        __m256i result = _mm256_packus_epi16(sum_lo, sum_hi);

        _mm256_storeu_si256((__m256i*)(out + i), result);
    }

    // kalan pixel
    for (; i < size; i += 3)
    {
        uint8_t r = in[i];
        uint8_t g = in[i + 1];
        uint8_t b = in[i + 2];

        uint8_t gray = (uint8_t)((r + g + b) / 3);

        out[i] = gray;
        out[i + 1] = gray;
        out[i + 2] = gray;
    }
}