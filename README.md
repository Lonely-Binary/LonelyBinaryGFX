# Lonely Binary GFX

The drawing layer shared by every Lonely Binary display: TFT over SPI, VGA over
the parallel bus, and e-paper.

You normally do not install this on purpose. You install the library for the
screen you bought — `Lonely Binary Display`, `Lonely Binary VGA`,
`Lonely Binary EPaper` — and this comes with it, already wired to your panel.

```cpp
#include <LonelyBinaryVGA.h>          // or LonelyBinaryDisplay.h, or ...EPaper.h

LB_VGA vga(LB_VGA_320x240);

void setup() {
  vga.begin();
  vga.fillScreen(LB_BLACK);
  vga.drawString("Hello", 10, 10);
  vga.flush();
}
void loop() {}
```

## Why it exists

Before this, the product line spoke three different graphics APIs: the TFT
library used Arduino_GFX, the VGA library used LovyanGFX, e-paper used GxEPD2 on
top of Adafruit_GFX. A sketch could not be moved between our own products, and
this function could not be written at all:

```cpp
void drawGauge(LB_Canvas &c, float value);   // TFT, VGA and e-paper, one body
```

That function is the whole point. Everything else follows from it.

Three other things fall out of owning the layer:

- **One API to learn, one to document.** Tutorials, `llms.txt` and support
  answers stop being per-product.
- **No GPL in the e-paper line.** GxEPD2 is GPL-3.0, which cannot be vendored
  into an MIT library and raises questions about shipping firmware. We already
  write our own e-paper panel drivers, so the dependency bought very little.
- **No third-party graphics dependency at all.** Every available engine carries
  a competitor's copyright notice — Arduino_GFX's licence file is verbatim
  Adafruit's, and LovyanGFX records incorporated Adafruit_GFX and TFT_eSPI code.

## The contract

[`canvas.yaml`](canvas.yaml) is the source of truth, frozen at version 1. It
defines every operation, both language spellings, and the reasoning behind each
decision — including the ones decided against. This header set is reviewed
against it; where they disagree, the YAML is right.

The documentation and `llms.txt` are generated from it. The C++ header is not:
thirty signatures for a single target does not justify a generator.

## Colour

Every call takes an `lb_color_t` — logically 24-bit RGB — and each panel
quantises it to what it can actually show.

```cpp
vga.fillRect(0, 0, 100, 50, LB_RED);
vga.fillRect(0, 0, 100, 50, LB_RGB(255, 128, 0));
```

That is what makes one sketch run everywhere: a TFT shows it directly, a
16-colour VGA nearest-matches it, a black-and-white e-paper thresholds it. The
quantisation happens **once per shape, never per pixel**, so it costs nothing
measurable.

For palette-cycling effects, or when you own the palette, `LB_INDEX(i)` names an
entry directly and skips the matching.

## Always call `flush()`

| Device | What `flush()` costs |
|---|---|
| TFT, straight to the bus | nothing, the pixels already went |
| TFT with a framebuffer | a few milliseconds |
| VGA | nothing, the scan-out interrupt reads the buffer |
| **e-paper** | **1.5 s mono, 20–45 s colour. It blocks.** |

It is a no-op where it is not needed, and writing it every time is the only way
a portable sketch can exist. `supportsPartial()` tells you whether
`flush(LB_FLUSH_PARTIAL)` will do anything; where it will not, it silently does
a full refresh — which on a colour e-paper takes tens of seconds and looks
exactly like a hang, so ask first if that matters to you.

## Do not write per-pixel loops

True of every graphics library, and worst on the sub-byte formats where one
pixel is a read-modify-write of half a byte. Measured on VGA: 0.92 µs per pixel,
282 ms for a full 640×480 screen — and most of that is per-call overhead, not
the pixel. Use `fillRect`, `drawString` and `drawJpg`, which fill whole bytes.

## Text and fonts

`drawString()` takes UTF-8. Pick a font with `setFont()`; a font you never name
costs no flash, because the linker drops it.

| Font | What it covers | Flash |
|---|---|---|
| `LB_Font5x8` | ASCII, 5×8 | 0.8 KB |
| `LB_Font8x16` | ASCII, 8×16 — the default | 1.5 KB |
| `LB_Font8x16_CJ` | ASCII + Chinese and Japanese (16×16) | +594 KB |
| `LB_Font8x16_KR` | ASCII + Korean (16×16) | +83 KB |
| `LB_Font8x16_CJK` | ASCII + all three | +677 KB |

```cpp
display.setFont(&LB_Font8x16_CJK);
display.drawString("中文 日本語 한국어", 0, 0);
```

The CJK fonts are a chain: ASCII comes from the 8×16 font and anything it lacks
from a 16×16 efont set behind it, on the same 16-pixel line and baseline.
`textWidth()` measures the mix (8 per ASCII character, 16 per CJK one) and
`setTextSize()` scales both. Coverage, checked against the standard sets:

- **Chinese and Japanese** — 17,128 CJK Unified Ideographs, including all of
  GB2312 (6,763), Big5 (13,051) and JIS X 0208 (6,355); hiragana, katakana, CJK
  and fullwidth punctuation, curly quotes and the ellipsis.
- **Korean** — the 2,350 Hangul syllables of KS X 1001 (the everyday set, not
  all 11,172) and the compatibility jamo.

A character no font in the chain has draws one hollow box, so a missing glyph
looks like a missing glyph instead of a missing string. To put CJK behind
another font, copy it and set `fallback`:

```cpp
LB_Font small = LB_Font5x8;          // 20 bytes of RAM
small.fallback = &LB_FontCJ16;       // or LB_FontKR16, LB_FontCJK16
display.setFont(&small);
```

**Flash.** Measured on an ESP32-S3: a display sketch is about 396 KB; the same
sketch with `LB_Font8x16_CJK` is 1,074 KB. Arduino's default partition scheme
gives an app 1.25 MB on every flash size, so a sketch that also brings in Wi-Fi
and Bluetooth will not fit (a scan sketch with `LB_Font8x16_CJK` measured
1.78 MB): on a 16 MB board choose **Tools → Partition Scheme →
16M Flash (3MB APP/9.9MB FATFS)**, or use `LB_Font8x16_CJ` / `_KR` alone if you
need only one script.

Glyphs are efont (BSD 3-Clause). A product that ships one of these fonts in its
firmware must reproduce efont's notice in its documentation — see
[THIRD_PARTY.md](THIRD_PARTY.md).

## Writing a device library

Implement `LB_Panel` — geometry, pixel format, buffer, stride, `flush()` — and
subclass `LB_Canvas` holding that panel as a member. The device owns the buffer;
the canvas only draws into memory it was handed. On VGA the scan-out interrupt
reads that exact memory, and a TFT without PSRAM has no buffer at all, so it
could not be the other way round.

## Licence

MIT. See [LICENSE](LICENSE).
