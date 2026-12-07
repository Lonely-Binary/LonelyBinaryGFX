#pragma once
/*
 * LB_Font.h - the bitmap font format.
 *
 * Deliberately the simplest thing that works: one byte per 8 pixels of width,
 * rows top to bottom. The decoder in LB_Canvas.cpp is a dozen lines, which
 * matters more than compactness - this is the code that runs for every
 * character of every label on every screen.
 *
 * Fonts are generated from BDF by tools/gen_fonts.py into LB_Fonts.cpp,
 * LB_FontCJ16.cpp and LB_FontKR16.cpp.
 *
 * Two layouts:
 *   DENSE   codes == nullptr. Every codepoint first..last has a glyph, at
 *           data + (cp - first) * height * bytesPerRow. The Latin fonts.
 *   SPARSE  codes points at `count` codepoints in ascending order, and glyph i
 *           is at data + i * height * bytesPerRow. Found by binary search
 *           (15 steps for 17,000 ideographs). The CJK sets, which have holes.
 *
 * !! Chinese, Japanese and Korean: use a CHAIN !!
 *   A font can name a `fallback`: the next font to try for a codepoint it does
 *   not have. The ready-made chains below are the 8x16 Latin font with a 16x16
 *   CJK set behind it, so ASCII stays 8 wide and CJK is 16 wide on the same
 *   16-pixel line, with one baseline:
 *
 *       display.setFont(&LB_Font8x16_CJ);
 *       display.drawString("Wi-Fi: 办公室", 0, 0);
 *
 *   Pick the smallest chain that covers your text. Flash is spent only on what
 *   a sketch references; nothing here costs a byte until you name it.
 *
 *       LB_Font8x16_CJ   Chinese + Japanese (hanzi/kanji, kana)   ~594 KB
 *       LB_Font8x16_KR   Korean (Hangul)                           ~83 KB
 *       LB_Font8x16_CJK  all three                                ~677 KB
 *
 *   To put CJK behind another font, copy it and set the fallback (20 bytes of
 *   RAM):
 *
 *       LB_Font small = LB_Font5x8;
 *       small.fallback = &LB_FontCJ16;
 *       display.setFont(&small);
 *
 *   A codepoint no font in the chain has draws ONE placeholder box, the size of
 *   the first font's cell, rather than vanishing - a missing font should look
 *   like a missing font, not a missing string.
 */
#include <stdint.h>

struct LB_Font
{
  uint8_t width;          /* cell width in pixels                          */
  uint8_t height;         /* cell height in pixels                         */
  uint8_t bytesPerRow;    /* (width + 7) / 8                               */
  uint16_t first;         /* lowest codepoint present                      */
  uint16_t last;          /* highest codepoint present                     */
  const uint8_t *data;    /* glyphs, height * bytesPerRow bytes each       */

  /* Everything below was added for CJK. Zero means "as before", so a font
   * written as { w, h, bpr, first, last, data } still works unchanged.     */
  uint8_t ascent;         /* rows from cell top to baseline; 0 = height    */
  uint16_t count;         /* SPARSE only: number of entries in codes       */
  const uint16_t *codes;  /* SPARSE only: sorted codepoints; else nullptr  */
  const LB_Font *fallback;/* next font to try, or nullptr                  */
};

/* Latin (Spleen, ASCII 32..126) */
extern const LB_Font LB_Font5x8;   /* small, for dense readouts            */
extern const LB_Font LB_Font8x16;  /* the workhorse. 80x30 on 640x480      */

/* LB_Font8x16 with CJK behind it - use these for CJK text */
extern const LB_Font LB_Font8x16_CJ;   /* + Chinese and Japanese          */
extern const LB_Font LB_Font8x16_KR;   /* + Korean                        */
extern const LB_Font LB_Font8x16_CJK;  /* + Chinese, Japanese and Korean  */

/* The 16x16 CJK glyph sets on their own (efont, BSD-3), for building your own
 * chain. They have no ASCII, so do not setFont() them directly.
 *   LB_FontCJ16   U+4E00-9FFF ideographs (17,128), kana, CJK and fullwidth
 *                 punctuation, curly quotes and ellipsis
 *   LB_FontKR16   the 2,350 common Hangul syllables (KS X 1001) and jamo
 *   LB_FontCJK16  LB_FontCJ16, then LB_FontKR16                            */
extern const LB_Font LB_FontCJ16;
extern const LB_Font LB_FontKR16;
extern const LB_Font LB_FontCJK16;
