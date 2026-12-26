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
  turnAdvance = min(max(0.0f,clearance-53.0f), glideSpeed*turnDuration/float(PI));
  glideSpeed = turnAdvance*float(PI)/turnDuration;
}

static int trackedFood = -1;
static float headPitch = 0, trunkPitch = 0, tailPitch = 0;
static float jaw = 0;
static constexpr float bodyScale = 0.83f;
static float waterForce = 0;

// Unit tangents are shared by the renderer and bite detection. Pitch changes
// the direction of each link, never its length. Keep the skull rigid.
struct SpineAxis { float x, y; };

static SpineAxis spineAxis(int u) {
  float slope = u>=60
    ? trunkPitch+(headPitch-trunkPitch)*min(1.0f,(u-60)/36.0f)
    : trunkPitch+(tailPitch-trunkPitch)*(60-u)/60.0f;
  float horizontal = 1.0f/sqrtf(1+slope*slope);
  return {horizontal, slope*horizontal};
}

static MouthPoint mouthPosition() {
  float x = 0, y = 0;
  for (int u=61; u<=118; ++u) {
    SpineAxis axis = spineAxis(u);
    x += axis.x;
    y += axis.y;
  }
  SpineAxis head = spineAxis(118);
  return {bettaX + bettaFacing*(x+6*head.y)*bodyScale,
          bettaY + (y-6*head.x)*bodyScale};
}

static void poseFish(float dt, float pitch) {
  headPitch += clampVal((pitch-headPitch)*6.0f,-1.65f,1.65f)*dt;
  trunkPitch += (headPitch-trunkPitch)*dt*5;
  tailPitch += (trunkPitch-tailPitch)*dt*3;
  trunkPitch = clampVal(trunkPitch,headPitch-0.29f,headPitch+0.29f);
  tailPitch = clampVal(tailPitch,trunkPitch-0.34f,trunkPitch+0.34f);
}

#include "fish_behavior.h"

static void updateBetta(float dt) {
  float t = aquariumTimeSec();
  advanceFood(dt,t);
  updatePearls(dt,t);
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
  if (!target) {
    idleSwim(dt,t);
    return;
  }
  activityTime = 0;
  depth += (0-depth)*dt*1.2f;
  float reach = 58*bodyScale;
  float minX = tankLeft+reach+2, maxX = tankRight-reach-2;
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
  MouthPoint posed = mouthPosition();
  float nose = (posed.x-bettaX)*bettaFacing;
  if (bettaFacing>0) maxX = tankRight-nose-2;
  else minX = tankLeft+nose+2;
  float dx = goalX-posed.x;
  glideSpeed += (min(65.0f,fabsf(dx)*5)-glideSpeed)*dt*7;
  bettaX = clampVal(bettaX+clampVal(dx,-glideSpeed*dt,glideSpeed*dt),minX,maxX);
  float residual = goalY-posed.y;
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
