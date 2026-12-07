/*
  Chinese, Japanese and Korean text.

  Runs on any ESP32 with nothing attached: it draws into memory (LB_MemPanel)
  and prints the result to the Serial Monitor as # and . at 115200 baud. On a
  real display the calls are exactly the same - see the end of this comment.

  Expected output: three lines, "中文 日本語 한국어", "Wi-Fi: 办公室" at
  double size, and a mixed English/Chinese line with its measured width.

  Picking a font - each one is the 8x16 Latin font with CJK behind it, and you
  pay flash only for the one you name:

      LB_Font8x16_CJ    Chinese + Japanese   about 594 KB
      LB_Font8x16_KR    Korean               about  83 KB
      LB_Font8x16_CJK   all three            about 677 KB

  ASCII is 8 pixels wide, CJK 16, both on one 16-pixel line, and textWidth()
  measures the mix correctly. setTextSize() scales both.

  Flash: this sketch is about 1 MB and fits the default partition scheme (1.25
  MB for the app). Add Wi-Fi and Bluetooth and it will not - a scan sketch with
  LB_Font8x16_CJK measured 1.78 MB - so on a 16 MB board pick Tools > Partition
  Scheme > "16M Flash (3MB APP/9.9MB FATFS)".

  On a display, e.g. the Lumen 2.13 (LonelyBinaryDisplay):

      display.setFont(&LB_Font8x16_CJ);
      display.drawString("办公室", 0, 0);
      display.flush();
*/
#include <LonelyBinaryGFX.h>

const int W = 240, H = 72;
LB_MemPanel mem(W, H, LB_FMT_RGB565);
LB_Canvas canvas(mem);

/* Print the top-left w x h of the canvas as text: # = ink, . = paper. */
void dump(int w, int h) {
  for (int y = 0; y < h; y++) {
    const uint16_t *row = (const uint16_t *)(mem.buffer() + y * mem.stride());
    String line;
    line.reserve(w);
    for (int x = 0; x < w; x++) line += row[x] ? '#' : '.';
    Serial.println(line);
  }
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  if (!mem.ok()) {
    Serial.println("not enough RAM for the canvas");
    return;
  }

  canvas.setTextColor(LB_WHITE);

  /* 1. All three languages in one font. */
  canvas.fillScreen(LB_BLACK);
  canvas.setFont(&LB_Font8x16_CJK);
  canvas.drawString("中文 日本語 한국어", 0, 0);
  dump(canvas.textWidth("中文 日本語 한국어"), canvas.fontHeight());

  /* 2. Scaled, the way a Wi-Fi scan might show a network name. */
  canvas.fillScreen(LB_BLACK);
  canvas.setTextSize(2);
  canvas.drawString("Wi-Fi:办公室", 0, 0);
  dump(canvas.textWidth("Wi-Fi:办公室"), canvas.fontHeight());
  canvas.setTextSize(1);

  /* 3. Measure before you place: centre a mixed string. */
  const char *msg = "Hello 你好";
  const int tw = canvas.textWidth(msg);
  canvas.fillScreen(LB_BLACK);
  canvas.drawRect(0, 0, W, 20, LB_WHITE);
  canvas.drawString(msg, (W - tw) / 2, 2);
  dump(W, 20);
  Serial.printf("\"%s\" is %d pixels wide, %d high\n", msg, tw, canvas.fontHeight());
}

void loop() {}
