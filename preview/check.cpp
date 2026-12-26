// Desktop-only regression checks. Run with preview/check.py.
#include "display.h"
#include "../src/main.cpp"
#include <assert.h>

static int frames = 0;
static int turns = 0;
static bool activities[7], shrimpActions[6];
static bool bubblesSeen, depthSeen;

static void checkPitchGeometry() {
    // At a uniform pitch, the mouth is a rigid offset from the spine pivot.
    for (int facing=-1; facing<=1; facing+=2) {
        bettaFacing = facing;
        for (int n=-77; n<=77; ++n) {
            headPitch = trunkPitch = tailPitch = n/100.0f;
            MouthPoint point = mouthPosition();
            float distance = hypotf(point.x-bettaX,point.y-bettaY);
            assert(fabsf(distance-bodyScale*hypotf(58,6))<0.001f);
        }
    }
    headPitch = trunkPitch = tailPitch = 0;
}

static void tick() {
    int previousFacing = bettaFacing;
    ticks += 33;
    loop();
    ++frames;
    turns += previousFacing != bettaFacing;
    activities[int(activity)] = true;
    shrimpActions[int(shrimpAction)] = true;
    depthSeen |= depth>0.75f;
    for (const auto& b : pearls) bubblesSeen |= b.speed>0;
    assert(isfinite(bettaX) && isfinite(bettaY) && isfinite(shrimpX));
    assert(shrimpX>=tankLeft && shrimpX<tankRight);
    assert(bettaX>=tankLeft && bettaX<tankRight);
    for (int y=0;y<SCREEN_H;++y) {
        int margin = y<tankTop || y>=tankBottom ? SCREEN_W/2 : tankLeft;
        for (int x=0;x<margin;++x) {
            assert(canvas.readPixel(x,y)==0);
            assert(canvas.readPixel(SCREEN_W-1-x,y)==0);
        }
    }
}

int main() {
    setup();
    checkPitchGeometry();
    randomSeed(73);
    pointer = {-1,0};
    handleBettaTap(5,5);
    assert(!hudVisible);
    handleBettaTap(60,20);
    assert(hudVisible);
    for (int speed=0;speed<3;++speed) {
        handleBettaTap(tankLeft+95+39*speed,tankTop+20);
        assert(bettaSpeed==speed);
    }
    handleBettaTap(202,72);
    assert(!bettaBubbles);
    handleBettaTap(202,72);
    handleBettaTap(72,32);
    assert(!hudVisible && bettaBubbles);

    // Confirm that a local impulse bends a stem and the spring settles.
    Stem& stem = stems[0];
    float savedX = bettaX, savedY = bettaY;
    bettaX = tankLeft+stem.root;
    bettaY = tankTop+stem.base-stem.height*0.6f;
    glideSpeed = 40;
    for (int i=0;i<20;++i) updatePlants(0.033f);
    float bent = stem.bend;
    bettaX = savedX;
    bettaY = savedY;
    glideSpeed = 12;
    for (int i=0;i<80;++i) updatePlants(0.033f);
    assert(bent>stem.bend+1.0f);

    // The pellet trajectory must be identical with and without fish tracking.
    handleBettaTap(230,73);
    Flake saved = flakes[0];
    advanceFood(0.033f,aquariumTimeSec()+0.033f);
    Flake expected = flakes[0];
    flakes[0] = saved;
    tick();
    assert(fabsf(flakes[0].x-expected.x)<0.001f && fabsf(flakes[0].y-expected.y)<0.001f);
    for (int i=0;i<200 && flakes[0].active;++i) tick();
    assert(!flakes[0].active && feedingPause>0 && jaw>0.5f);
    MouthPoint bite = mouthPosition();
    assert(hypotf(bite.x-flakes[0].x,bite.y-flakes[0].y)<7);
    for (int i=0;i<20;++i) tick();
    assert(jaw==0);

    spawnFlake(shrimpX,bedHeight(shrimpX)-1);
    tick();
    assert(flakes[0].resting && !flakes[0].active);
    assert(shrimpAction==ShrimpAction::Graze);
    for (int i=0;i<MAX_FLAKES+3;++i) spawnFlake(tankLeft+5+12*i,55);
    for (int i=0;i<MAX_FLAKES;++i) assert(flakes[i].active);
    for (int i=0;i<2000;++i) tick();
    for (auto& f: flakes) assert(!f.active);

    for (int speed=0;speed<3;++speed) {
        bettaSpeed = speed;
        int startTurns = turns;
        for (int i=0;i<3000;++i) tick();
        assert(turns>=startTurns+2);
    }
    printf("%d frames, %d turns; activities ",frames,turns);
    for (bool seen:activities) printf("%d",seen);
    printf("; shrimp ");
    for (bool seen:shrimpActions) printf("%d",seen);
    printf("\n");
    for (bool seen:activities) assert(seen);
    for (bool seen:shrimpActions) assert(seen);
    assert(depthSeen && bubblesSeen);
    assert(shrimpActions[int(ShrimpAction::Escape)] && shrimpActions[int(ShrimpAction::Hide)]);
    for (auto& plant: stems) assert(fabsf(plant.bend)<=13);
    return 0;
}
