#pragma once

// Fixed points on the stone and gravel outline, in tank coordinates.
static float bedHeight(float x) {
  static constexpr int heights[] = {166,158,165,184,196,193,181,167,159,155};
  float segment = clampVal((x-tankLeft)/24.0f,0.0f,8.99f);
  int i = int(segment);
  return tankTop + heights[i] + (segment-i)*(heights[i+1]-heights[i]);
}

static float currentAt(float x, float y, float t) {
  return 1.6f*sinf(t*0.74f+y*0.039f) + 0.8f*sinf(t*1.32f+x*0.047f);
}

static void advanceFood(float dt, float t) {
  for (auto& f : flakes) {
    if (!f.active) continue;
    if (f.resting) {
      f.restTime += dt;
      if (f.restTime>=38) f.active = false;
      continue;
    }
    f.vy += (f.terminalSpeed-f.vy)*dt*3;
    float flow = currentAt(f.x,f.y,t) + 0.6f*sinf(2*t+f.terminalSpeed);
    f.vx += (flow-f.vx)*dt*2;
    f.x = clampVal(f.x+dt*f.vx,tankLeft+3.0f,tankRight-4.0f);
    f.y += dt*f.vy;
    float bottom = bedHeight(f.x)-2;
    if (f.y>=bottom) {
      f.resting = true;
      f.y = bottom;
      f.vy = f.vx = 0;
    }
  }
}

static int choosePellet(float x, float y, int facing) {
  int best = -1;
  float score = 1e6f;
  for (int i=0; i<MAX_FLAKES; ++i) {
    auto& f = flakes[i];
    if (!f.active || f.resting) continue;
    float dx = f.x-x, dy = f.y-y;
    float cost = dx*dx+dy*dy + (dx*facing<0 ? 1200 : 0);
    if (cost<score) {
      best = i;
      score = cost;
    }
  }
  return best;
}

struct MouthPoint { float x, y; };

static bool sweptContact(MouthPoint a, MouthPoint b, float x, float y) {
  float dx = b.x-a.x, dy = b.y-a.y;
  float u = clampVal(((x-a.x)*dx+(y-a.y)*dy)/(dx*dx+dy*dy+0.001f),0.0f,1.0f);
  float gapX = a.x+dx*u-x, gapY = a.y+dy*u-y;
  return gapX*gapX + gapY*gapY <= 12.25f;
}

static void drawFood(TFT_eSprite& s) {
  for (const auto& f : flakes) {
    if (!f.active) continue;
    int x = int(f.x), y = int(f.y);
    if (f.restTime<32) s.fillRoundRect(x-1,y-1,4,4,1,RGB565(160,85,32));
    if (f.restTime<36) s.drawFastVLine(x+1,y-1,2,RGB565(239,161,66));
    s.drawPixel(x,y-1,RGB565(255,226,158));
  }
}
