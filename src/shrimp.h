#pragma once

enum class ShrimpAction { Walk, Graze, Curl, Escape, Swim, Hide };
static ShrimpAction shrimpAction = ShrimpAction::Walk;
static float shrimpTimer = 5, shrimpCooldown = 0, shrimpPhase = 0;
static float shrimpGoal = tankLeft+135, hopStart = 0, hopEnd = 0;
static int shrimpFacing = 1;

static void setShrimpAction(ShrimpAction action, float seconds) {
  shrimpAction = action;
  shrimpTimer = seconds;
}

static void startHop(bool escape) {
  hopStart = shrimpX;
  float distance = escape ? frand(34,57) : frand(21,35);
  int direction = escape ? -shrimpFacing : shrimpFacing;
  hopEnd = clampVal(hopStart+direction*distance,tankLeft+18.0f,tankRight-18.0f);
  if (escape) {
    // Land near a stem on the escape side, within one tail flick.
    float best = 36;
    for (const auto& stem: stems) {
      float cover = tankLeft+stem.root;
      float travel = direction*(cover-hopStart);
      float cost = fabsf(cover-hopEnd);
      if (travel>=17 && travel<=72 && cost<best) {
        best = cost;
        hopEnd = cover;
      }
    }
  }
  setShrimpAction(escape ? ShrimpAction::Escape : ShrimpAction::Swim,escape ? 0.82f : 1.35f);
}

static Flake* shrimpMeal() {
  Flake* best = nullptr;
  for (auto& f: flakes) {
    if (!f.active || !f.resting) continue;
    if (!best || fabsf(f.x-shrimpX)<fabsf(best->x-shrimpX)) best = &f;
  }
  return best;
}

static void updateShrimp(float dt) {
  shrimpTimer -= dt;
  shrimpCooldown = max(0.0f,shrimpCooldown-dt);
  shrimpPhase += dt*(shrimpAction==ShrimpAction::Walk ? 13 : 7);
  if (shrimpAction==ShrimpAction::Curl) {
    if (shrimpTimer<=0) startHop(true);
    return;
  }
  if (shrimpAction==ShrimpAction::Escape || shrimpAction==ShrimpAction::Swim) {
    bool escape = shrimpAction==ShrimpAction::Escape;
    float p = 1-max(0.0f,shrimpTimer)/(escape ? 0.82f : 1.35f);
    float glide = escape ? 1-(1-p)*(1-p)*(1-p) : p*p*(3-2*p);
    shrimpX = hopStart+(hopEnd-hopStart)*glide;
    shrimpY = bedHeight(shrimpX)-6-(escape ? 25 : 16)*sinf(PI*p);
    if (shrimpTimer<=0) setShrimpAction(escape ? ShrimpAction::Hide : ShrimpAction::Walk,frand(2,4));
    return;
  }
  if (shrimpAction==ShrimpAction::Hide && shrimpTimer>0) return;

  MouthPoint mouth = mouthPosition();
  float separation = hypotf(shrimpX-mouth.x,shrimpY-mouth.y);
  bool fast = glideSpeed>21 || fabsf(verticalSpeed)>24;
  if (shrimpCooldown<=0 && turnRemaining<=0 && separation<(fast ? 32 : 17)) {
    shrimpFacing = mouth.x<shrimpX ? -1 : 1;
    if (shrimpX<tankLeft+33) shrimpFacing = -1;
    if (shrimpX>tankRight-33) shrimpFacing = 1;
    setShrimpAction(ShrimpAction::Curl,0.18f);
    shrimpCooldown = frand(14,24);
    return;
  }

  if (shrimpAction==ShrimpAction::Graze && shrimpTimer>0) return;
  Flake* meal = shrimpMeal();
  if (meal) {
    shrimpGoal = meal->x;
    if (fabsf(shrimpX-shrimpGoal)<=12 && fabsf(meal->y-shrimpY)<18) {
      shrimpFacing = shrimpGoal>shrimpX ? 1 : -1;
      meal->active = false;
      setShrimpAction(ShrimpAction::Graze,2);
      return;
    }
    setShrimpAction(ShrimpAction::Walk,1);
  } else if (shrimpTimer<=0) {
    if (shrimpAction==ShrimpAction::Walk) {
      if (random(4)==0) startHop(false);
      else setShrimpAction(ShrimpAction::Graze,frand(2,6));
      return;
    }
    shrimpGoal = frand(tankLeft+19,tankRight-19);
    setShrimpAction(ShrimpAction::Walk,frand(4,10));
  }
  if (shrimpAction!=ShrimpAction::Walk) return;
  shrimpFacing = shrimpGoal>=shrimpX ? 1 : -1;
  float step = dt*(meal ? 8.5f : 4.5f);
  shrimpX = clampVal(shrimpX+clampVal(shrimpGoal-shrimpX,-step,step),tankLeft+14.0f,tankRight-14.0f);
  shrimpY = bedHeight(shrimpX)-6;
  if (fabsf(shrimpGoal-shrimpX)<1) setShrimpAction(ShrimpAction::Graze,3);
}

static void drawShrimp(TFT_eSprite& s) {
  int x = int(roundf(shrimpX)), y = int(roundf(shrimpY));
  int direction = shrimpFacing;
  bool graze = shrimpAction==ShrimpAction::Graze;
  float curl = 0.06f + 0.04f*sinf(shrimpPhase);
  if (shrimpAction==ShrimpAction::Curl) curl = 1-shrimpTimer/0.18f;
  if (shrimpAction==ShrimpAction::Escape) curl = powf(shrimpTimer/0.82f,4);
  if (shrimpAction==ShrimpAction::Swim) curl = 0.32f+0.28f*sinf(shrimpPhase*2);
  int slope = int((bedHeight(x+10)-bedHeight(x-10))*0.5f);
  if (shrimpAction==ShrimpAction::Escape || shrimpAction==ShrimpAction::Swim) slope=0;
  int headY = y+slope*direction+(graze ? 1 : 0);
  for (int i=0;i<6;++i) {
    int leg = x+direction*(i*2-5);
    int lift = int(roundf(sinf(shrimpPhase+i*2.6f)));
    s.drawLine(leg,y+1,leg+direction*lift,y+5+lift+(leg-x)*slope/10,RGB565(224,114,79));
  }
  for (int i=0;i<26;++i) {
    float tail = max(0.0f,(13-i)/13.0f);
    int dx = int(roundf(i-13+tail*tail*curl*10))*direction;
    int dy = dx*slope/10 + int(roundf(tail*tail*curl*6));
    if (graze && i>18) dy++;
    for (int j=0;j<13;++j) {
      int alpha = shrimpAlpha[j][i];
      if (alpha<16) continue;
      int px=x+dx, py=y+dy+j-7;
      uint16_t color = shrimpPixels[j][i];
      if (shrimpAction==ShrimpAction::Hide) color=blendBetta(color,RGB565(12,39,16),155);
      s.drawPixel(px,py,blendBetta(color,s.readPixel(px,py),alpha));
    }
  }
  int eye = x+direction*10;
  s.drawPixel(eye,headY-3,TFT_BLACK);
  s.drawPixel(eye,headY-4,RGB565(255,219,178));
  for (int i=0;i<2;++i) {
    int tip = clampVal(x+direction*(20+i*3),tankLeft+1,tankRight-2);
    int endY = headY-5-i*4+int(2*sinf(shrimpPhase*0.46f+i));
    s.drawLine(eye+direction,headY-2,tip,endY,RGB565(197,139,100));
  }
  if (graze) s.drawLine(eye,headY,eye+direction*3,headY+3+int(sinf(shrimpPhase)*2),RGB565(254,124,69));
}
