#pragma once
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
  for (const auto& b: pearls) {
    if (b.speed<=0) continue;
    int x=int(b.x), y=int(b.y);
    if (b.speed>20) s.drawRoundRect(x-1,y-1,4,4,2,RGB565(65,134,138));
    s.drawPixel(x,y-1,RGB565(195,242,239));
  }
}
