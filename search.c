#include "search.h"

/* TODO 1: bad-character дүрмийн right хүснэгтийг байгуул.
 * Байхгүй байт бүрт -1; байвал хамгийн сүүлийн индексийг хадгална.
 * Зорилт: O(256+m) хугацаа.
 */
void bm_build_rightmost(const unsigned char *pattern, size_t m,
                        ptrdiff_t right[256])
{
    for (size_t c = 0; c < 256; ++c)
        right[c] = -1;

    for (size_t i = 0; i < m; ++i)
        right[pattern[i]] = (ptrdiff_t)i;
}

/* TODO 2: Boyer-Moore-ийн bad-character хувилбарыг хэрэгжүүл.
 *
 * - search.h дахь оролт болон буцаах утгын гэрээг мөрдөнө.
 * - Pattern-ийг баруунаас зүүн тийш харьцуулна.
 * - Үл таарсан тэмдэгт болон right хүснэгтээр шилжилтээ тооцно.
 * - Алхам үргэлж эерэг байна; size_t-ийн хасалт/нэмэлтийн хязгаарыг
 *   шалгана. m>n үед n-m гэж тооцохоос өмнө буцна.
 * - Бүтэн match бүрт emit(start, context) дуудна. Давхцсан олдцыг
 *   хадгалахын тулд бүтэн match-ийн дараа нэг байрлалаар шилжинэ.
 *
 * Энэ лабораторид good-suffix дүрэм шаардахгүй.
 * Бэлтгэл O(256+m), хайлтын хамгийн муу хугацаа O(n*m).
 * Нэмэлт санах ой O(256). Emit-ийн өөрийн ажлыг хугацаанд оруулаагүй.
 * main() аль хэдийн -i сонголтын нормчлолыг хийсэн байна.
 */
int search_all(const unsigned char *text, size_t n,
               const unsigned char *pattern, size_t m,
               match_fn emit, void *context)
{
    if (m == 0 || m > (size_t)PTRDIFF_MAX || pattern == NULL ||
        emit == NULL || (n > 0 && text == NULL))
        return SEARCH_BAD_ARGUMENT;

    if (m > n)
        return SEARCH_OK;

    ptrdiff_t right[256];
    bm_build_rightmost(pattern, m, right);

    size_t start = 0;
    size_t last_start = n - m;
    while (start <= last_start) {
        size_t j = m;
        while (j > 0 && text[start + j - 1] == pattern[j - 1])
            --j;

        if (j == 0) {
            if (emit(start, context) != 0)
                return SEARCH_OUTPUT_ERROR;
            ++start;
        } else {
            size_t mismatch = j - 1;
            ptrdiff_t previous = right[text[start + mismatch]];
            size_t shift = 1;
            if (previous < 0)
                shift = mismatch + 1;
            else if ((size_t)previous < mismatch)
                shift = mismatch - (size_t)previous;
            start += shift;
        }
    }

    return SEARCH_OK;
}
