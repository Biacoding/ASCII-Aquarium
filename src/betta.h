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

static float bettaX = SCREEN_W/2, bettaY = SCREEN_H/2;
static int bettaFacing = 1;
static float turnRemaining = 0;
static float turnDuration = 1.6f;
static float turnRise = 0;
static float turnAdvance = 0;
static float finPhase = 0;
static float finRate = 3.4f;
static float feedingPause = 0;
static float glideSpeed = 12;
static float verticalSpeed = 0;

static void beginBettaTurn(const Flake* food) {
  turnDuration = food ? 1.22f : 1.94f - 0.16f*bettaSpeed;
  turnRemaining = turnDuration;
  float rise = food ? food->y-bettaY : (bettaY<SCREEN_H/2 ? 17.0f : -17.0f);
  turnRise = clampVal(bettaY+clampVal(rise,-19.0f,19.0f),tankTop+49.0f,tankBottom-49.0f)-bettaY;
  float clearance = bettaFacing>0 ? tankRight-bettaX : bettaX-tankLeft;
  // Match the arc's initial tangent to the actual incoming speed.
  turnAdvance = min(clearance-60.0f, glideSpeed*turnDuration/float(PI));
  glideSpeed = turnAdvance*float(PI)/turnDuration;
}

static void updateBetta(float dt) {
  const float t = aquariumTimeSec();
  Flake* target = nullptr;
  float nearest = 1000000;
  for (auto& food : flakes) {
    if (!food.active) continue;
    food.y = min(food.y + dt * 9, tankBottom - 4.0f);
    float dx = food.x - bettaX, dy = food.y - bettaY;
    float distance = dx*dx + dy*dy;
    if (distance < nearest) {
      nearest = distance;
      target = &food;
    }
  }

  float rate = target ? 5.4f : 2.5f + cruiseSpeed[bettaSpeed]*0.06f;
  finRate += (rate-finRate)*dt*4.0f;
  finPhase += dt*finRate;
  if (turnRemaining > 0) {
    turnRemaining = max(0.0f, turnRemaining-dt);
    if (turnRemaining == 0) {
      bettaY += turnRise;
      bettaFacing *= -1;
      verticalSpeed = 0;
    }
    return;
  }
  if (feedingPause > 0) {
    feedingPause -= dt;
    return;
  }
  const float minX = tankLeft+62, maxX = tankRight-62;
  if (!target) {
    float clearance = bettaFacing>0 ? maxX-bettaX : bettaX-minX;
    float approach = clampVal((clearance-12)/20.0f,0.0f,1.0f);
    float glide = 0.89f + 0.24f*sinf(t*1.45f);
    float desired = cruiseSpeed[bettaSpeed]*glide*(0.64f+0.36f*approach);
    glideSpeed += (desired-glideSpeed)*dt*3.0f;
    bettaX += bettaFacing*dt*glideSpeed;
    float level = 109 + 16*sinf(t*0.55f) + 5*sinf(t*1.24f);
    float drift = clampVal((level-bettaY)*1.5f,-22.0f,22.0f);
    verticalSpeed += (drift*approach-verticalSpeed)*dt*4.0f;
    bettaY += verticalSpeed*dt;
    if ((bettaFacing>0 && bettaX>=maxX-12) || (bettaFacing<0 && bettaX<=minX+12))
      beginBettaTurn(nullptr);
    return;
  }
  if ((target->x-bettaX)*bettaFacing < -8) {
    beginBettaTurn(target);
    return;
  }
  float dx = target->x - (bettaX + bettaFacing*58);
  float dy = target->y - (bettaY - 6);
  glideSpeed += (min(54.0f, fabsf(dx)*4.0f)-glideSpeed)*dt*7.0f;
  verticalSpeed += (clampVal(dy*4.0f,-54.0f,54.0f)-verticalSpeed)*dt*7.0f;
  float step = glideSpeed*dt;
  bettaX = clampVal(bettaX+clampVal(dx,-step,step),minX,maxX);
  bettaY = clampVal(bettaY+verticalSpeed*dt,tankTop+48.0f,tankBottom-48.0f);
  if (fabsf(dx)<62 && fabsf(dy)<60) {
    target->x -= dx*dt*4;
    target->y -= dy*dt*4;
    if (fabsf(dx)<5 && fabsf(dy)<5) {
      target->active = false;
      feedingPause = 0.42f;
      glideSpeed = 0;
      verticalSpeed = 0;
    }
  }
}

static void drawPlantedTank(TFT_eSprite& s, float t) {
  static_assert(tankSize == 216, "Repack the planted tank texture at the selected size");
  s.fillSprite(TFT_BLACK);
  int start = stripRenderActive ? max(tankTop, stripRenderY) : tankTop;
  int end = stripRenderActive ? min(tankBottom, stripRenderY+mainCanvasRenderHeight) : tankBottom;
  for (int y=start; y<end; ++y) {
    int row = y-tankTop;
    // A small rolling refraction confined to the surface reflections.
    int shift = row<17 ? int(roundf((17-row)*0.12f*sinf(t*1.8f+row*0.63f))) : 0;
    for (int x=0; x<tankSize; ++x)
      s.drawPixel(tankLeft+x, y, plantedPixels[row][clampVal(x+shift,0,tankSize-1)]);
  }
  if (!bettaBubbles) return;
  for (int i=0; i<7; ++i) {
    int x = tankLeft + 25 + (i*71)%162 + int(4*sinf(t*0.65f+i));
    int y = tankBottom-20-int(fmodf(i*73+t*(7+i%4),tankSize-26));
    if (i%3==0) s.drawRoundRect(x,y,4,4,2,RGB565(50,115,110));
    s.drawPixel(x+1,y,RGB565(185,230,211));
  }
}

static uint16_t blendBetta(uint16_t fg, uint16_t bg, int alpha) {
  int inv = 255-alpha;
  int r = ((fg>>11)*alpha + (bg>>11)*inv + 127)/255;
  int g = (((fg>>5)&63)*alpha + ((bg>>5)&63)*inv + 127)/255;
  int b = ((fg&31)*alpha + (bg&31)*inv + 127)/255;
  return (r<<11) | (g<<5) | b;
}

// Project a curved spine from tail to snout. Each section has a local
// heading, so the head can already face back while the tail is still trailing.
struct BettaSection {
  float x, lift, flutter, depth, finSweep, farSide;
};

// One scanline of fractional pixel coverage. A fish moving less than a pixel
// per frame should still move visibly, especially around the eye and fin tips.
struct BettaSample {
  uint16_t r, g, b, weight;

  void add(uint16_t color, int w) {
    r += (color>>11)*w;
    g += ((color>>5)&63)*w;
    b += (color&31)*w;
    weight += w;
  }

  uint16_t resolve(uint16_t water) const {
    int total = max(256,int(weight));
    int rest = total-weight;
    return (((r+(water>>11)*rest+total/2)/total)<<11)
         | (((g+((water>>5)&63)*rest+total/2)/total)<<5)
         | ((b+(water&31)*rest+total/2)/total);
  }
};

static void drawBettaBody(TFT_eSprite& s) {
  const float phase = turnRemaining>0 ? 1-turnRemaining/turnDuration : 0;
  const float bend = sinf(PI*phase);
  const float arc = 0.5f-0.5f*cosf(PI*phase);
  const float cy = bettaY + turnRise*arc;
  const float cx = bettaX + bettaFacing*turnAdvance*bend;
  static BettaSection spine[120];
  float offset = 0;
  for (int u=0; u<120; ++u) {
    float along = (u-60)/60.0f;
    float tail = max(0.0f,(92-u)/92.0f);
    // Ease the bend in and out so the fins don't snap at the two tangents.
    float angle = PI*(phase + bend*bend*along*0.25f);
    offset += cosf(angle);
    spine[u].x = offset;
    spine[u].depth = angle>PI/2 ? -sinf(angle) : sinf(angle);
    // Reveal the far cheek only while the snout is facing the viewer.
    spine[u].farSide = clampVal((fabsf(spine[u].depth)-0.78f)/0.20f,0.0f,1.0f);
    spine[u].finSweep = bend*bend*tail*tail*10.0f;
    spine[u].lift = tail*tail*sinf(finPhase-tail*4.6f)*3.6f
                  + bend*bend*along*turnRise*0.27f;
    spine[u].flutter = tail*sinf(finPhase*1.35f-u*0.105f)*2.5f;
  }
  const float pivot = spine[60].x;
  for (auto& section : spine) section.x -= pivot;

  static BettaSample row[tankSize];
  int top = max(tankTop,int(cy)-47);
  int bottom = min(tankBottom,int(cy)+48);
  if (stripRenderActive) {
    top = max(top,stripRenderY);
    bottom = min(bottom,stripRenderY+mainCanvasRenderHeight);
  }
  for (int py=top; py<bottom; ++py) {
    memset(row,0,sizeof(row));
    const float y = py-cy;
    const float edge = max(0.0f,(fabsf(y)-9.0f)/31.0f);
    const float curl = sinf(y*0.098f+phase*PI);
    for (int u=0; u<120; ++u) {
      const auto& section = spine[u];
      float localY = (y-section.lift-edge*section.flutter)*(1+0.22f*bend*bend*edge);
      float v = 40+localY;
      if (v<=-1 || v>=80) continue;
      int lo = int(floorf(v));
      int frac = int((v-lo)*256);
      int a0 = lo>=0 ? (bettaAlpha[lo][u]*(256-frac)+127)/255 : 0;
      int a1 = lo<79 ? (bettaAlpha[lo+1][u]*frac+127)/255 : 0;
      if (a0+a1<3) continue;
      uint16_t color = a0 ? bettaPixels[lo][u] : bettaPixels[lo+1][u];
      if (a0 && a1) color = blendBetta(bettaPixels[lo+1][u],color,a1*255/(a0+a1));

      float longitudinal = (u-86)/33.0f;
      float vertical = (localY+7)/10.5f;
      float radius2 = 1-longitudinal*longitudinal-vertical*vertical;
      float thickness = radius2>0 ? 9.0f*sqrtf(radius2)*fabsf(section.depth) : 0;
      float center = section.x + section.finSweep*curl;
      float cheek = section.depth>=0 ? -thickness : thickness;
      for (int side=0; side<2; ++side) {
        int coverage = a0+a1;
        if (side) {
          if (thickness<=0 || section.farSide<=0) break;
          coverage = int(coverage*section.farSide*min(1.0f,thickness));
        }
        float x = cx-tankLeft + bettaFacing*(center+(side ? -cheek : cheek));
        int left = int(floorf(x));
        int rightWeight = int(coverage*(x-left)+0.5f);
        for (int i=0; i<2; ++i) {
          int col = left+i;
          int w = i ? rightWeight : coverage-rightWeight;
          if (col<0 || col>=tankSize || !w) continue;
          auto& pixel = row[col];
          // Newer sections are nearer the viewer. Limit accumulated opacity.
          if (pixel.weight+w>768) {
            pixel.r >>= 1;
            pixel.g >>= 1;
            pixel.b >>= 1;
            pixel.weight >>= 1;
          }
          pixel.add(color,w);
        }
      }
    }
    for (int i=0;i<tankSize;++i) {
      if (!row[i].weight) continue;
      int x = tankLeft+i;
      uint16_t water = row[i].weight<256 ? s.readPixel(x,py) : 0;
      s.drawPixel(x,py,row[i].resolve(water));
    }
  }
}

static void drawBetta(TFT_eSprite& s) {
  drawBettaBody(s);
  for (auto& food : flakes) {
    if (food.active) s.fillRoundRect(int(food.x)-2,int(food.y)-2,5,5,2,RGB565(255,210,124));
  }
}
