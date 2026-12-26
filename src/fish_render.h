#pragma once
// Project a curved spine from tail to snout. Each section has a local
// heading, so the head can already face back while the tail is still trailing.
struct BettaSection {
  float x, lift, flutter, depth, finSweep, farSide;
  float invVertical, normalX;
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
  const float pectoral = 0.13f*sinf(finPhase*2.4f);
  const float gill = 0.75f*sinf(finPhase*1.7f+feedingPause*8);
  float upper = 0, lower = 0;
  float offset = 0, elevation = 0;
  for (int u=0; u<120; ++u) {
    float along = (u-60)/60.0f;
    float tail = max(0.0f,(92-u)/92.0f);
    // Ease the bend in and out so the fins don't snap at the two tangents.
    float angle = PI*(phase + bend*bend*along*0.25f);
    SpineAxis axis = spineAxis(u);
    float yaw = bend>0 ? cosf(angle) : 1.0f;
    offset += bodyScale*axis.x*yaw;
    elevation += axis.y;
    spine[u].invVertical = 1.0f/axis.x;
    spine[u].normalX = -bodyScale*axis.y*yaw;
    spine[u].x = offset;
    spine[u].depth = bend>0 ? sinf(angle) : 0;
    if (angle>PI/2) spine[u].depth *= -1;
    // Reveal the far cheek only while the snout is facing the viewer.
    spine[u].farSide = clampVal((fabsf(spine[u].depth)-0.78f)/0.20f,0.0f,1.0f);
    spine[u].finSweep = bend*bend*tail*tail*10.0f;
    float caudal = max(0.0f, (60-u)/60.0f);
    spine[u].lift = elevation + caudal*caudal*(sinf(finPhase-tail*4.6f)*3.6f+waterForce);
    spine[u].flutter = tail*sinf(finPhase*1.35f-u*0.105f)*2.5f;
  }
  const float pivot = spine[60].x;
  const float pivotY = spine[60].lift;
  for (auto& section : spine) {
    section.x -= pivot;
    section.lift -= pivotY;
    upper = min(upper,section.lift);
    lower = max(lower,section.lift);
  }

  static BettaSample row[tankSize];
  int top = max(tankTop,int(cy+(upper-46)*bodyScale));
  int bottom = min(tankBottom,int(cy+(lower+46)*bodyScale)+1);
  if (stripRenderActive) {
    top = max(top,stripRenderY);
    bottom = min(bottom,stripRenderY+mainCanvasRenderHeight);
  }
  for (int py=top; py<bottom; ++py) {
    memset(row,0,sizeof(row));
    const float y = (py-cy)/bodyScale;
    const float edge = max(0.0f,(fabsf(y)-9.0f)/31.0f);
    const float curl = bend>0 ? sinf(y*0.098f+phase*PI) : 0;
    for (int u=0; u<120; ++u) {
      const auto& section = spine[u];
      // Solve the scanline intersection along the normal of this link.
      float normal = (y-section.lift)*section.invVertical;
      float localY = (normal-edge*section.flutter)*(1+0.22f*bend*bend*edge);
      float v = 40+localY;
      if (v<=-1 || v>=80) continue;
      if (u>=80 && u<=97 && v>34 && v<48)
        v += (u-97)*pectoral;
      if (u>96 && u<105 && v>25 && v<45)
        v += gill;
      if (u>=113 && v>34) v -= jaw*(u-113)*0.54f;
      if (v<=-1 || v>=80) continue;
      int lo = int(floorf(v));
      int frac = int((v-lo)*256);
      int a0 = lo>=0 ? (bettaAlpha[lo][u]*(256-frac)+127)/255 : 0;
      int a1 = lo<79 ? (bettaAlpha[lo+1][u]*frac+127)/255 : 0;
      if (a0+a1<3) continue;
      uint16_t color = a0 ? bettaPixels[lo][u] : bettaPixels[lo+1][u];
      if (a0 && a1) color = blendBetta(bettaPixels[lo+1][u],color,a1*255/(a0+a1));

      if (u>=114 && localY>=-6 && localY<-6+jaw*(u-113)*0.54f)
        color = RGB565(48,13,27);
      float thickness = 0;
      if (bend>0 && u>53) {
        float longitudinal = (u-86)/33.0f;
        float vertical = (localY+7)/10.5f;
        float radius2 = 1-longitudinal*longitudinal-vertical*vertical;
        if (radius2>0) thickness = 9.0f*sqrtf(radius2)*fabsf(section.depth);
      }
      float center = section.x + normal*section.normalX + section.finSweep*curl;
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
      uint16_t ink = row[i].resolve(water);
      if (depth>0.05f) ink = blendBetta(ink,RGB565(10,55,49),255-int(depth*46));
      s.drawPixel(x,py,ink);
    }
  }
}
