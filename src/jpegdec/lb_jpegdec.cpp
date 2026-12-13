/* Compiles the vendored JPEGDEC decoder into this one file.
 *
 * jpeg.inl is the whole decoder. Included from C++, its functions are all
 * declared static (JPEG_STATIC), so nothing of it is visible outside this
 * file - that is what lets a sketch use the JPEGDEC library alongside us. */
/* jpeg.inl defines three helpers outside its static C API. Rename them here
 * (without touching the vendored file) so they cannot clash with the same
 * names in an installed JPEGDEC library. */
#define JPEG_setFramebuffer lb_JPEG_setFramebuffer
#define JPEG_setCropArea    lb_JPEG_setCropArea
#define JPEG_getCropArea    lb_JPEG_getCropArea
#include "jpeg.inl"
#include "lb_jpegdec.h"
#ifdef ESP_PLATFORM
#include <esp_heap_caps.h>
#endif

namespace {
struct Ctx
{
  lb_jpeg_block_cb cb;
  void *user;
};

int onBlock(JPEGDRAW *d)
{
  const Ctx *c = (const Ctx *)d->pUser;
  /* iWidthUsed is the part of the block inside the image; iWidth is the
   * block's pitch. The last column of blocks is usually narrower. */
  return c->cb(c->user, d->x, d->y, d->iWidthUsed, d->iHeight, d->pPixels, d->iWidth) ? 1 : 0;
}
} /* namespace */

bool lb_jpeg_decode(const uint8_t *data, uint32_t len, uint8_t scaleShift,
                    lb_jpeg_block_cb cb, void *user)
{
  if (!data || !len || !cb) return false;

  /* ~18 KB of tables and buffers. Heap, not stack: the Arduino loop task
   * has 8 KB. Internal RAM if it is there - it is several times faster for
   * the decoder than PSRAM - and PSRAM only as a fallback. */
  JPEGIMAGE *j = nullptr;
#ifdef ESP_PLATFORM
  j = (JPEGIMAGE *)heap_caps_malloc(sizeof(JPEGIMAGE), MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
#endif
  if (!j) j = (JPEGIMAGE *)malloc(sizeof(JPEGIMAGE));
  if (!j) return false;

  Ctx ctx = {cb, user};
  bool ok = false;

  /* What the JPEGDEC class's openRAM() does. Its plain-C JPEG_openRAM() is
   * compiled only on desktop platforms, so set the fields here directly. */
  memset(j, 0, sizeof(JPEGIMAGE));
  j->ucMemType = JPEG_MEM_RAM;
  j->pfnRead = readRAM;
  j->pfnSeek = seekMem;
  j->pfnDraw = onBlock;
  j->JPEGFile.iSize = (int32_t)len;
  j->JPEGFile.pData = (uint8_t *)data;
  j->iMaxMCUs = 1000;
  j->ucPixelType = RGB565_LITTLE_ENDIAN;
  j->pUser = &ctx;

  /* ucMode is the frame type from the SOF marker. Only baseline (0xC0) and
   * extended (0xC1) are decoded properly: for a progressive file (0xC2) this
   * decoder reads just the first scan and returns "success" with a garbled
   * picture. Refuse it instead, so drawJpg keeps its "baseline only, false
   * otherwise" promise. */
  if (JPEGInit(j) && (j->ucMode == 0xC0 || j->ucMode == 0xC1))
  {
    static const int kScale[4] = {0, JPEG_SCALE_HALF, JPEG_SCALE_QUARTER, JPEG_SCALE_EIGHTH};
    j->iOptions = kScale[scaleShift & 3];
    ok = DecodeJPEG(j) == 1;
  }
  free(j);
  return ok;
}
