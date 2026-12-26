#pragma once
#include "betta_textures.h"

static bool bettaBubbles = true;
static int bettaSpeed = 1;
static constexpr float cruiseSpeed[] = {8, 14, 23};

// Only the nine 16x16 glyphs used by the toolbar. Bit 0 is the left edge.
enum BettaGlyph { Swim, Speed, Slow, Medium, Fast, Air, BubbleGlyph, On, Off };
static const uint16_t bettaGlyphs[][16] = {
  {0x0000, 0x0000, 0x0422, 0x0644, 0x7ff8, 0x0331, 0x3f36, 0x20f4, 0x10b0, 0x7fb4, 0x1896, 0x1896, 0x1892, 0x089a, 0x0eea, 0x0000}, // 游
  {0x0000, 0x0000, 0x0202, 0x7ff4, 0x0204, 0x3fe0, 0x3267, 0x3264, 0x3fe4, 0x3364, 0x0f84, 0x3a64, 0x2234, 0x000e, 0x7ffb, 0x0000}, // 速
  {0x0000, 0x0000, 0x3fec, 0x306c, 0x3ffe, 0x307e, 0x3fff, 0x000f, 0x7fef, 0x6dad, 0x6dac, 0x7fec, 0x18cc, 0x078c, 0x3dec, 0x0000}, // 慢
  {0x0000, 0x0000, 0x0080, 0x0080, 0x0080, 0x3ffe, 0x3086, 0x3086, 0x3086, 0x3ffe, 0x3086, 0x0080, 0x0080, 0x0080, 0x0080, 0x0000}, // 中
  {0x0000, 0x0000, 0x030c, 0x030c, 0x030c, 0x1ffe, 0x131f, 0x130f, 0x130f, 0x7fec, 0x030c, 0x078c, 0x0c8c, 0x186c, 0x303c, 0x0000}, // 快
  {0x0000, 0x0000, 0x0008, 0x0008, 0x3ffc, 0x0004, 0x1ffe, 0x0002, 0x0fff, 0x0800, 0x0800, 0x4800, 0x7800, 0x7800, 0x3000, 0x0000}, // 气
  {0x0000, 0x0000, 0x0042, 0x0064, 0x3fe8, 0x3033, 0x37fe, 0x3624, 0x3620, 0x37e0, 0x1024, 0x5e24, 0x6026, 0x2066, 0x3fc2, 0x0000}, // 泡
  {0x0000, 0x0000, 0x3ffe, 0x0410, 0x0410, 0x0410, 0x0410, 0x7fff, 0x0410, 0x0410, 0x0410, 0x0418, 0x0408, 0x0406, 0x0402, 0x0000}, // 开
  {0x0000, 0x0000, 0x0408, 0x0410, 0x0230, 0x3ffe, 0x0080, 0x0080, 0x0080, 0x7fff, 0x00c0, 0x0140, 0x0630, 0x0c1c, 0x3006, 0x0000}, // 关
};

static void drawBettaMenu(TFT_eSprite& s) {
  if (!hudVisible) return;
  const uint16_t muted = RGB565(170, 213, 227);
  const uint16_t panel = RGB565(6, 25, 43);
  const uint16_t gold = RGB565(255, 204, 72);
  auto glyph = [&](int id, int x, int y, uint16_t color) {
    for (int row=0; row<16; ++row) {
      uint16_t bits = bettaGlyphs[id][row];
      for (int col=0; col<16; ++col)
        if (bits & (1u << col)) s.drawPixel(tankLeft+x+col, tankTop+y+row, color);
    }
  };
  s.fillRoundRect(tankLeft+4, tankTop+4, tankSize-8, 72, 8, panel);
  s.drawLine(tankLeft+16, tankTop+17, tankLeft+26, tankTop+27, muted);
  s.drawLine(tankLeft+16, tankTop+27, tankLeft+26, tankTop+17, muted);
  glyph(Swim, 44, 14, muted);
  glyph(Speed, 61, 14, muted);
  for (int i=0; i<3; ++i) {
    int x = 85 + i*39;
    if (i==bettaSpeed) s.fillRoundRect(tankLeft+x, tankTop+9, 36, 27, 5, gold);
    glyph(Slow+i, x+10, 14, i==bettaSpeed ? panel : TFT_WHITE);
  }
  glyph(Air, 44, 48, muted);
  glyph(BubbleGlyph, 61, 48, muted);
  s.fillRoundRect(tankLeft+85, tankTop+43, 114, 27, 5, bettaBubbles ? gold : RGB565(45, 70, 88));
  glyph(bettaBubbles ? On : Off, 134, 48, bettaBubbles ? panel : TFT_WHITE);
}

static void handleBettaTap(int x, int y) {
  if (x<tankLeft || x>=tankRight || y<tankTop || y>=tankBottom) return;
  int u = x-tankLeft, v = y-tankTop;
  if (!hudVisible) {
    if (u<42 && v<36) hudVisible = true;
    else spawnFlake(clampVal(x,tankLeft+3,tankRight-4), clampVal(y,tankTop+3,tankBottom-10));
    return;
  }
  if (v>=76 || u<40) hudVisible = false;
  else if (u>=84 && u<201 && v<40) bettaSpeed = (u-84)/39;
  else if (v>=40) bettaBubbles = !bettaBubbles;
}

#include "feeding.h"
#include "fish_motion.h"

static uint16_t blendBetta(uint16_t fg, uint16_t bg, int alpha) {
  int inv = 255-alpha;
  int r = ((fg>>11)*alpha + (bg>>11)*inv + 127)/255;
  int g = (((fg>>5)&63)*alpha + ((bg>>5)&63)*inv + 127)/255;
  int b = ((fg&31)*alpha + (bg&31)*inv + 127)/255;
  return (r<<11) | (g<<5) | b;
}

#include "environment.h"
#include "fish_render.h"
#include "aquatic_plants.h"
#include "shrimp.h"

static void updateEcosystem(float dt) {
  updateBetta(dt);
  updatePlants(dt);
  updateShrimp(dt);
}

static void drawBetta(TFT_eSprite& s) {
  bool hiding = shrimpAction==ShrimpAction::Hide;
  if (hiding) drawShrimp(s);
  drawPlants(s,false);
  if (!hiding) drawShrimp(s);
  drawBettaBody(s);
  drawFood(s);
  drawPlants(s,true);
}
