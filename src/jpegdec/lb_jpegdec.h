/* The one doorway into the vendored JPEGDEC decoder (see THIRD_PARTY.md).
 *
 * Kept deliberately narrow: LB_Canvas never sees JPEGDEC's own header or
 * types, so a sketch that ALSO installs the JPEGDEC library cannot collide
 * with this copy - every decoder function is static inside lb_jpegdec.cpp,
 * and the handful of global symbols are renamed with an lb_ prefix. */
#pragma once
#include <stdint.h>

/* One decoded block, x/y/w/h in IMAGE coordinates (after scaling), pixels
 * RGB565 little-endian, row after row, `pitch` pixels apart. Return false to
 * stop decoding. */
typedef bool (*lb_jpeg_block_cb)(void *user, int x, int y, int w, int h,
                                 const uint16_t *pixels, int pitch);

/* scaleShift: 0 = full size, 1 = 1/2, 2 = 1/4, 3 = 1/8.
 * Returns false if the data is not a JPEG this decoder can read, or if
 * there is no memory for its work area (~18 KB, taken from the heap). */
bool lb_jpeg_decode(const uint8_t *data, uint32_t len, uint8_t scaleShift,
                    lb_jpeg_block_cb cb, void *user);
