#pragma once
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

static int trackedFood = -1;
static float headPitch = 0, trunkPitch = 0, tailPitch = 0;
static float jaw = 0, bodyScale = 0.83f;
static float waterForce = 0;

static MouthPoint mouthPosition() {
  return {bettaX + bettaFacing*58*bodyScale, bettaY + (58*headPitch-6)*bodyScale};
}

static void poseFish(float dt, float pitch) {
  headPitch += (pitch-headPitch)*dt*8;
  trunkPitch += (headPitch-trunkPitch)*dt*5;
  tailPitch += (trunkPitch-tailPitch)*dt*3;
}

static void updateBetta(float dt) {
  float t = aquariumTimeSec();
  advanceFood(dt,t);
  waterForce = currentAt(bettaX,bettaY,t);
  if (trackedFood<0 || !flakes[trackedFood].active || flakes[trackedFood].resting)
    trackedFood = choosePellet(bettaX,bettaY,bettaFacing);
  Flake* target = trackedFood<0 ? nullptr : &flakes[trackedFood];
  jaw = max(0.0f,jaw-5*dt);
  float rate = target ? 5.4f : 2.5f + cruiseSpeed[bettaSpeed]*0.06f;
  finRate += (rate-finRate)*dt*4.0f;
  finPhase += dt*finRate;
  if (turnRemaining>0) {
    poseFish(dt,0);
    turnRemaining = max(0.0f,turnRemaining-dt);
    if (turnRemaining==0) {
      bettaY += turnRise;
      bettaFacing *= -1;
      verticalSpeed = 0;
    }
    return;
  }
  if (feedingPause>0) {
    feedingPause -= dt;
    poseFish(dt,0);
    return;
  }
  float reach = 58*bodyScale;
  float minX = tankLeft+reach+2, maxX = tankRight-reach-2;
  if (!target) {
    float drift = 109+16*sinf(t*0.55f)+5*sinf(t*1.24f)-bettaY;
    poseFish(dt,clampVal(drift*0.023f,-0.36f,0.36f));
    verticalSpeed += (trunkPitch*35-verticalSpeed)*dt*4;
    bettaY += verticalSpeed*dt;
    bettaX += bettaFacing*dt*cruiseSpeed[bettaSpeed];
    if ((bettaFacing>0 && bettaX>=maxX-12) || (bettaFacing<0 && bettaX<=minX+12))
      beginBettaTurn(nullptr);
    return;
  }

  MouthPoint before = mouthPosition();
  float eta = min(0.75f,hypotf(target->x-before.x,target->y-before.y)/65);
  float goalX = target->x+target->vx*eta;
  float goalY = target->y+target->vy*eta;
  int approach = goalX < minX+reach ? -1 : (goalX > maxX-reach ? 1 : bettaFacing);
  if (approach!=bettaFacing) {
    beginBettaTurn(target);
    return;
  }
  float dy = goalY-bettaY;
  float pitch = clampVal((dy+5)*0.014f,-0.68f,0.68f);
  if (goalY<tankTop+44) pitch = min(pitch,(goalY-tankTop-44+5)/reach);
  if (goalY>tankBottom-44) pitch = max(pitch,(goalY-tankBottom+44+5)/reach);
  poseFish(dt,clampVal(pitch,-0.77f,0.77f));
  float dx = goalX-before.x;
  glideSpeed += (min(65.0f,fabsf(dx)*5)-glideSpeed)*dt*7;
  bettaX = clampVal(bettaX+clampVal(dx,-glideSpeed*dt,glideSpeed*dt),minX,maxX);
  float residual = dy-(58*trunkPitch-6)*bodyScale;
  verticalSpeed += (clampVal(residual*5,-56.0f,56.0f)-verticalSpeed)*dt*5;
  bettaY = clampVal(bettaY+verticalSpeed*dt,tankTop+44.0f,tankBottom-44.0f);
  MouthPoint after = mouthPosition();
  float distance = hypotf(target->x-after.x,target->y-after.y);
  if (distance<13) jaw = min(1.0f,jaw+dt*13);
  if (jaw>0.55f && sweptContact(before,after,target->x,target->y)) {
    target->active = false;
    trackedFood = -1;
    feedingPause = 0.46f;
    glideSpeed = verticalSpeed = 0;
  }
}
