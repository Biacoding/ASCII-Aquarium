#pragma once

// Root locations are relative to the glass. Positive widths grow to the right.
struct Stem {
  int root, base, height, width;
  float layer, bend, velocity;
};
static Stem stems[] = {
  {16,151,102,46,0.82f}, {46,178,83,46,0.54f},
  {181,174,109,-49,0.58f}, {201,157,79,-40,0.85f},
  {27,193,63,34,0.0f}, {166,201,54,-33,0.0f},
  {196,190,80,-36,0.0f}, {62,210,32,20,0.0f}
};

static void updatePlants(float dt) {
  float t = aquariumTimeSec();
  for (auto& stem: stems) {
    float x = tankLeft+stem.root;
    float y = tankTop+stem.base-stem.height*0.6f;
    float dx = x-bettaX, dy = y-bettaY;
    float nearFish = max(0.0f,1-dx*dx/4900-dy*dy/3600);
    float wake = nearFish*(bettaFacing*glideSpeed*0.17f + 3*sinf(finPhase));
    if (turnRemaining>0) wake += nearFish*bettaFacing*7*sinf(PI*turnRemaining/turnDuration);
    float aim = currentAt(x,y,t)*1.4f + wake + sinf(t+stem.root);
    stem.velocity += ((aim-stem.bend)*13-stem.velocity*4)*dt;
    stem.bend = clampVal(stem.bend+stem.velocity*dt,-13.0f,13.0f);
  }
}

static void drawPlants(TFT_eSprite& s, bool foreground) {
  float t = aquariumTimeSec();
  for (const auto& stem: stems) {
    if (foreground != (stem.layer<=depth)) continue;
    int width = abs(stem.width);
    for (int j=0; j<stem.height; ++j) {
      int py = tankTop+stem.base-stem.height+j;
      if (stripRenderActive && (py<stripRenderY || py>=stripRenderY+mainCanvasRenderHeight)) continue;
      float reach = 1-float(j)/stem.height;
      float flutter = sinf(t*1.9f-4*reach+stem.root);
      int axis = tankLeft+stem.root+int(roundf(reach*reach*(stem.bend+1.6f*flutter)));
      int v = j*94/stem.height;
      for (int i=0; i<width; ++i) {
        int u = i*48/width;
        int alpha = plantAlpha[v][u];
        if (alpha<12) continue;
        int px = axis+(stem.width>0 ? 1:-1)*(i-width/2);
        if (px<tankLeft || px>=tankRight) continue;
        uint16_t leaf = blendBetta(plantPixels[v][u],RGB565(0,51,33),foreground ? 210:156);
        s.drawPixel(px,py,blendBetta(leaf,s.readPixel(px,py),alpha));
      }
    }
  }
}
