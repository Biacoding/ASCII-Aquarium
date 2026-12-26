#pragma once

enum class Activity { Cruise, Hover, Explore, Surface, Dart, Play, Inspect };
static Activity activity = Activity::Cruise;
static float activityTime = 5, surfaceDue = 14, encounterDue = 32;
static float goalLevel = 103, depth = 0, bubbleDue = 8;
static float shrimpX = tankLeft+78, shrimpY = bedHeight(shrimpX)-6;
static bool exhaled = false;
struct Pearl { float x, y, speed; };
static Pearl pearls[12] = {};

static void exhale() {
  if (!bettaBubbles || turnRemaining>0) return;
  MouthPoint lip = mouthPosition();
  int count = random(2,5);
  for (auto& b: pearls) {
    if (b.speed>0) continue;
    b = {lip.x,lip.y+frand(-1,1),frand(15,29)};
    if (--count==0) break;
  }
}

static void updatePearls(float dt, float t) {
  for (auto& b : pearls) {
    if (b.speed<=0) continue;
    b.y -= b.speed*dt;
    b.x += dt*(currentAt(b.x,b.y,t)+3*sinf(t*3+b.speed));
    if (!bettaBubbles || b.y<tankTop+4 || b.x<tankLeft+3 || b.x>tankRight-4) b.speed=0;
  }
}

static void chooseActivity() {
  Activity previous = activity;
  if (encounterDue<=0) {
    activity = Activity::Inspect;
    encounterDue = frand(30,60);
    activityTime = 6;
  } else if (surfaceDue<=0) {
    activity = Activity::Surface;
    surfaceDue = frand(35,65);
    activityTime = 6;
    exhaled = false;
  } else {
    int roll = random(100);
    if (previous!=Activity::Cruise || roll<20) activity = Activity::Cruise;
    else if (roll<48) activity = Activity::Hover;
    else if (roll<74) activity = Activity::Explore;
    else if (roll<90) activity = Activity::Play;
    else activity = Activity::Dart;
    if (activity==Activity::Play) exhale();
    activityTime = activity==Activity::Dart ? 1.4f : frand(3,7);
  }
  goalLevel = activity==Activity::Explore ? 151 : frand(85,134);
}

static void idleSwim(float dt, float t) {
  activityTime -= dt;
  surfaceDue -= dt;
  encounterDue -= dt;
  bubbleDue -= dt;
  if (activityTime<=0) chooseActivity();
  bool surface = activity==Activity::Surface;
  bool inspect = activity==Activity::Inspect;
  float targetDepth = activity==Activity::Explore ? 1.0f : 0.0f;
  depth += (targetDepth-depth)*dt*1.8f;
  bodyScale = 0.83f-0.14f*depth;
  float level = goalLevel + 7*sinf(t*0.66f) + 2*sinf(t*1.51f);
  float pace = 0.86f + 0.28f*sinf(t*1.45f);
  if (activity==Activity::Hover) pace=0.05f;
  if (activity==Activity::Dart) pace=2.35f;
  if (activity==Activity::Play) {
    level += 19*sinf(t*2.1f);
    pace = 1.1f + 0.7f*sinf(t*2.8f);
    for (const auto& pearl: pearls) {
      if (pearl.speed<=0 || fabsf(pearl.x-mouthPosition().x)>30) continue;
      level = max(tankTop+48.0f,pearl.y+12);
      pace *= 0.42f;
      break;
    }
  }
  if (inspect) {
    level = shrimpY-19;
    float dx = shrimpX-bettaX;
    if (dx*bettaFacing < -12) {
      beginBettaTurn(nullptr);
      return;
    }
    pace = clampVal((fabsf(dx)-51)/24,0.0f,1.4f);
  }
  if (surface) {
    level = tankTop+43;
    pace = 0.32f;
  }
  float clearance = bettaFacing>0 ? tankRight-bettaX : bettaX-tankLeft;
  float approach = clampVal((clearance-60)/22,0.0f,1.0f);
  float desired = cruiseSpeed[bettaSpeed]*pace*(0.58f+0.42f*approach);
  glideSpeed += (desired-glideSpeed)*dt*3;
  float pitch = clampVal((level-bettaY)*0.021f,-0.43f,0.43f);
  if (surface) pitch = -0.66f;
  if (inspect && bettaY>level-10) pitch = 0.36f;
  poseFish(dt,pitch);
  float drift = clampVal((level-bettaY)*1.75f,-29.0f,29.0f);
  verticalSpeed += (drift-verticalSpeed)*dt*3.5f;
  bettaY = clampVal(bettaY+verticalSpeed*dt,tankTop+43.0f,tankBottom-44.0f);
  bettaX += bettaFacing*glideSpeed*dt;
  if (surface && !exhaled && mouthPosition().y<tankTop+11) {
    exhaled = true;
    jaw = 1;
    exhale();
    activityTime = 0.85f;
  }
  if (!surface && bubbleDue<=0) {
    exhale();
    bubbleDue = frand(12,29);
  }
  if (clearance<=60 && !inspect) beginBettaTurn(nullptr);
  bettaX = clampVal(bettaX,tankLeft+53.0f,tankRight-53.0f);
}
