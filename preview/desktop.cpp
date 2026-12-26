#include <fcntl.h>
#include <io.h>
#include "display.h"
#include "../src/main.cpp"

int main() {
    _setmode(_fileno(stdout),_O_BINARY);
    setup();
    int dt,x,y;
    static unsigned char rgb[SCREEN_W*SCREEN_H*3];
    while(scanf("%d %d %d",&dt,&x,&y)==3) {
        ticks+=dt;
        pointer.x=x<0 ? -1 : TOUCH_RAW_MIN_X+(x*(TOUCH_RAW_MAX_X-TOUCH_RAW_MIN_X)+SCREEN_W-2)/(SCREEN_W-1);
        pointer.y=TOUCH_RAW_MIN_Y+(y*(TOUCH_RAW_MAX_Y-TOUCH_RAW_MIN_Y)+SCREEN_H-2)/(SCREEN_H-1);
        loop();
        for(int i=0;i<SCREEN_W*SCREEN_H;i++) {
            uint16_t c=canvas.pixels[i];
            rgb[3*i]=(c>>11)*255/31;
            rgb[3*i+1]=((c>>5)&63)*255/63;
            rgb[3*i+2]=(c&31)*255/31;
        }
        if(fwrite(rgb,1,sizeof(rgb),stdout)!=sizeof(rgb)) break;
        fflush(stdout);
    }
}
