#pragma once

// Each row runs from tail to nose. One sprite pixel per LCD pixel for the 40 mm prism.
static const char* const whaleRows[] = {
    "",
    ".................bbbb",
    "...............bbbygb",
    ".............bbggygo",
    "ooooooob....bbbgggob",
    ".yyyyygob..bbbygggo",
    ".oggyyygob.bbgglgob...................................bbbbbbbbbbbbbb",
    ".ogggylygbbbbgggoo..................................bbbllwwwwwwwwllllb",
    ".oggggggggbbgggoob...............................bbbwwwwwwwwwwwwwlllllbb",
    ".bbogggggggbggoob.............................bblllwwwwwwyyyyyyyyllllllob",
    "...boogggggggobb.....................bbbbbbooolwwwyyyyyyyyyyyyyyyyyyyyyyob",
    "....booggggobb.......................bbbbbollwlyyyyyyyyyyyyyyyyyyyyyyyyyyob",
    ".....bbboggggy......................bbbbllllyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyb",
    "........bboggy......................bbblllyyyyyyyyyyyyyyyyyyyyyyyyyylyyyyyob",
    "..........bogy.....................bbylyyyyyyyyygggggggggggggggyyyyyyyyyyyyb",
    "...........ogy....................byyyygggggglgggggggggggggggggggggggyyyyyyb",
    "...........bogy..................yyyyglggggggggggggggggggggggggggggggggyyyyb",
    "...........boggy...............byyygggggggggggglggggggggggggggggggggggggyyyb",
    "...........bblggy.............byygglgggggglggggggggggggggggggggggggggggggyyb",
    "...........bbogggy..........byglggggggggggggggggggggggggggggggggggggggggggyb",
    "............bogogoybbbbbbbyygggggggggggggggggggggggggggggggggggggggggggggggb",
    ".............bogogggyyyyyygglggggggglggggggggggggggggggggggggggggggggggggggb",
    "..............boglggggglgggggggggggggggggggggggggggggggggggggggggggggggggggb",
    "..............bboooogggggggggggglgggggggggggggggggggggggggggggggggggggggggob",
    "...............boooooooggggggggggggggggggggggggggggggggggggggggggggggggggobb",
    "................bboooobbbgggggggggggggggggggggggggggggggggggggggggggggooobbb",
    ".................bboocbbooobooggggggggggggggggggggggggggggggggggggoooooobbb",
    ".................bbbbcbbcoooooooooggggbooggggggggbggggggggggooooooooooobbww",
    "...................bbbbcccccooooobbboobogyyyyygggboooooooooooooobbbbbbbwww",
    "....................bbbcccccccccooooccbgyyyyygggobbbbbbbbbbbbbbbwwwwwwwwc",
    ".....................bbccccccccccccowbbyyyyygggoobwcwwwwcwwwwcwwwwcwwwcc",
    "......................cccccccccccccccbbyyyygggoobbwcwwwwcwwwwcwwwwcccc",
    ".........................cccccccccccbbgyyygggoobbwcwwwwcwwwwcwwccccc",
    "...........................cccccccccbbyyygggoobbccccccccccccccccc",
    ".............................ccccccbbgyygggoobbccccccccccccccc",
    "..................................bbogygggoobbcccccccccccc",
    "..................................bogggggoobb",
    ".................................booggggoobb",
    "................................booggoooobb",
    "...............................bbooooooob",
    "...............................bbbbbbb",
    "",
    "",
};

static uint16_t whaleColor(char shade) {
  switch (shade) {
    case 'b': return RGB565(170, 85, 18);
    case 'o': return RGB565(232, 126, 12);
    case 'g': return RGB565(255, 181, 19);
    case 'y': return RGB565(255, 216, 62);
    case 'l': return RGB565(255, 239, 145);
    case 'c': return RGB565(255, 197, 99);
    default: return RGB565(255, 250, 213);
  }
}

static bool whaleBubbles = true;
static int whaleSpeed = 1;
static constexpr float cruiseSpeed[] = {8, 14, 23};

// Only the nine 16x16 glyphs used by the toolbar. Bit 0 is the left edge.
enum WhaleGlyph { Swim, Speed, Slow, Medium, Fast, Air, BubbleGlyph, On, Off };
static const uint16_t whaleGlyphs[][16] = {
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

static void drawWhaleMenu(TFT_eSprite& s) {
  if (!hudVisible) return;
  const uint16_t muted = RGB565(170, 213, 227);
  const uint16_t panel = RGB565(6, 25, 43);
  const uint16_t gold = RGB565(255, 204, 72);
  auto glyph = [&](int id, int x, int y, uint16_t color) {
    for (int row=0; row<16; ++row) {
      uint16_t bits = whaleGlyphs[id][row];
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
    if (i==whaleSpeed) s.fillRoundRect(tankLeft+x, tankTop+9, 36, 27, 5, gold);
    glyph(Slow+i, x+10, 14, i==whaleSpeed ? panel : TFT_WHITE);
  }
  glyph(Air, 44, 48, muted);
  glyph(BubbleGlyph, 61, 48, muted);
  s.fillRoundRect(tankLeft+85, tankTop+43, 114, 27, 5, whaleBubbles ? gold : RGB565(45, 70, 88));
  glyph(whaleBubbles ? On : Off, 134, 48, whaleBubbles ? panel : TFT_WHITE);
}

static void handleWhaleTap(int x, int y) {
  if (x<tankLeft || x>=tankRight || y<tankTop || y>=tankBottom) return;
  int u = x-tankLeft, v = y-tankTop;
  if (!hudVisible) {
    if (u<42 && v<36) hudVisible = true;
    else spawnFlake(clampVal(x,tankLeft+3,tankRight-4), clampVal(y,tankTop+3,tankBottom-10));
    return;
  }
  if (v>=76 || u<40) hudVisible = false;
  else if (u>=84 && u<201 && v<40) whaleSpeed = (u-84)/39;
  else if (v>=40) whaleBubbles = !whaleBubbles;
}

static float whaleX = 155, whaleY = 118;
static int whaleFacing = 1;
static float whaleSnack = 0;

static void updateWhale(float dt) {
  float t = aquariumTimeSec();
  whaleSnack = max(0.0f, whaleSnack - dt);
  Flake* target = nullptr;
  float nearest = 1000000;
  for (auto& food : flakes) {
    if (!food.active) continue;
    food.y = min(food.y + dt * 10, tankBottom - 4.0f);
    float dx = food.x - whaleX, dy = food.y - whaleY;
    float distance = dx*dx + dy*dy;
    if (distance < nearest) {
      nearest = distance;
      target = &food;
    }
  }
  if (!target) {
    whaleX += whaleFacing * dt * cruiseSpeed[whaleSpeed];
    if (whaleX >= tankRight - 43) whaleFacing = -1;
    if (whaleX <= tankLeft + 43) whaleFacing = 1;
    whaleY += (119 + 17*sinf(t*0.67f) - whaleY) * dt * 1.7f;
    return;
  }

  // Pull a pellet gently toward the mouth once it is within reach.
  if ((target->x - whaleX)*whaleFacing < -15) whaleFacing *= -1;
  float dx = target->x - (whaleX + whaleFacing*33);
  float dy = target->y - (whaleY + 4);
  float step = dt * 70;
  whaleX = clampVal(whaleX + clampVal(dx,-step,step), tankLeft+40.0f, tankRight-40.0f);
  whaleY = clampVal(whaleY + clampVal(dy,-step,step), tankTop+28.0f, tankBottom-24.0f);
  if (fabsf(dx)<41 && fabsf(dy)<68) {
    target->x -= dx * dt * 4;
    target->y -= dy * dt * 4;
    if (fabsf(dx)<7 && fabsf(dy)<8) {
      target->active = false;
      whaleSnack = 0.65f;
    }
  }
}

static void drawWhaleSea(TFT_eSprite& s, float t) {
  s.fillSprite(TFT_BLACK);
  int start = stripRenderActive ? max(tankTop, stripRenderY) : tankTop;
  int end = stripRenderActive ? min(tankBottom, stripRenderY+mainCanvasRenderHeight) : tankBottom;
  for (int y=start; y<end; ++y) {
    float light = 1.0f - float(y-tankTop) / tankSize;
    uint16_t color = RGB565(5, 13 + 46*light*light, 35 + 49*light);
    s.drawLine(tankLeft,y,tankRight-1,y,color);
  }
  if (!whaleBubbles) return;
  for (int i=0; i<7; ++i) {
    int x = tankLeft + 10 + (i*113)%(tankSize-24) + int(4*sinf(t*0.65f + i));
    int y = tankBottom - 5 - int(fmodf(i*73 + t*(5+i%4), tankSize-4));
    if (i%3 == 0) s.drawRoundRect(x,y,5,5,2,RGB565(33,114,143));
    s.drawPixel(x+1,y,RGB565(93,184,199));
  }
}

static void drawGoldenWhale(TFT_eSprite& s, float t) {
  auto block = [&](int x, int y, uint16_t color) {
    s.drawPixel(int(whaleX) + whaleFacing*(x-38), int(whaleY)+y-21, color);
  };
  int lift[78] = {};
  for (int x=0; x<34; ++x) {
    float bend = (34-x)/34.0f;
    lift[x] = int(roundf(6*bend*bend*sinf(t*2.7f + bend)));
  }
  for (int y=0; y<int(sizeof(whaleRows)/sizeof(*whaleRows)); ++y) {
    for (int x=0; whaleRows[y][x]; ++x) {
      char shade = whaleRows[y][x];
      if (shade != '.') block(x,y+lift[x],whaleColor(shade));
    }
  }
  uint16_t dark = RGB565(39,28,45);
  bool smiling = whaleSnack>0 || fmodf(t,5.8f)<0.16f;
  for (int x=0; x<5; ++x) {
    bool edge = x==0 || x==4;
    if (smiling) block(57+x,21+edge,dark);
    else for (int y=19+edge; y<=23-edge; ++y) block(57+x,y,dark);
  }
  if (!smiling) {
    block(58,20,TFT_WHITE);
    block(59,20,TFT_WHITE);
    block(58,21,TFT_WHITE);
  }
  for (int x=54; x<58; ++x) block(x,25,RGB565(255,121,65));
  for (int x=65; x<73; ++x) block(x, x==65 ? 24 : (x<71 ? 25:24), dark);
  for (auto& food : flakes) {
    if (food.active) s.fillRoundRect(int(food.x)-2,int(food.y)-2,5,5,2,RGB565(255,238,138));
  }
}
