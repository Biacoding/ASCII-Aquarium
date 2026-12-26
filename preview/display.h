#pragma once
#include "hardware.h"
#include "colors.h"
#include "Fonts/Font16.c"
#include "Fonts/glcdfont.c"

enum { TL_DATUM, TC_DATUM, TR_DATUM, ML_DATUM, MC_DATUM, MR_DATUM };

struct TFT_eSPI {
    int face=1, scale=1, datum=TL_DATUM;
    uint16_t ink=0xffff, paper=0xffff;
    static SPIClass& getSPIinstance() {static SPIClass bus(VSPI); return bus;}
    void init() {}
    void setRotation(int) {}
    void setCursor(int,int) {}
    void setTextWrap(bool) {}
    void println(...) {}
    void printf(...) {}
    void fillScreen(int) {}
    void setTextFont(int f) {face=f;}
    void setTextSize(int n) {scale=n;}
    void setTextDatum(int align) {datum=align;}
    void setTextColor(uint16_t fg) {ink=paper=fg;}
    void setTextColor(uint16_t fg,uint16_t bg) {ink=fg; paper=bg;}
    int advance(unsigned char c) {
        return scale*(face==1 ? 6 : widtbl_f16[(c>=32 && c<128) ? c-32 : 0]);
    }
    int textWidth(const char* text) {
        int width=0;
        while (*text) width+=advance(*text++);
        return width;
    }
};

struct TFT_eSprite : TFT_eSPI {
    int width=0,height=0;
    uint16_t* pixels=nullptr;
    explicit TFT_eSprite(TFT_eSPI*) {}
    void setColorDepth(int) {}
    void* createSprite(int w,int h) {
        width=w;
        height=h;
        pixels=(uint16_t*)calloc(w*h,sizeof(uint16_t));
        return pixels;
    }
    void deleteSprite() {free(pixels); pixels=nullptr;}
    void resetViewport() {}
    void setViewport(...) {}
    void pushSprite(...) {}
    void drawPixel(int x,int y,uint16_t color) {
        if ((unsigned)x<width && (unsigned)y<height) pixels[y*width+x]=color;
    }
    uint16_t readPixel(int x,int y) {
        return (unsigned)x<width && (unsigned)y<height ? pixels[y*width+x] : 0;
    }
    void fillSprite(uint16_t color) {
        for(int i=0;i<width*height;i++) pixels[i]=color;
    }
    void pushImage(int x,int y,int w,int h,const uint16_t* data) {
        for(int j=0;j<h;j++) for(int i=0;i<w;i++)
            drawPixel(x+i,y+j,__builtin_bswap16(data[j*w+i]));
    }
    void drawFastVLine(int x,int y,int h,uint16_t color) {
        for(int i=0;i<h;i++) drawPixel(x,y+i,color);
    }
    void drawLine(int x,int y,int x2,int y2,uint16_t color) {
        int dx=abs(x2-x),dy=-abs(y2-y),error=dx+dy;
        int sx=x<x2 ? 1:-1,sy=y<y2 ? 1:-1;
        while(true) {
            drawPixel(x,y,color);
            if(x==x2 && y==y2) break;
            int twice=2*error;
            if(twice>=dy) {error+=dy; x+=sx;}
            if(twice<=dx) {error+=dx; y+=sy;}
        }
    }
    void rounded(int x,int y,int w,int h,int r,uint16_t color,bool fill) {
        for(int j=0;j<h;j++) {
            int dy=max(0,r-min(j,h-1-j));
            int inset=r-int(sqrt(r*r-dy*dy));
            int start=x+inset,end=x+w-inset-1;
            if(fill || j==0 || j==h-1) drawLine(start,y+j,end,y+j,color);
            else {drawPixel(start,y+j,color); drawPixel(end,y+j,color);}
        }
    }
    void drawRoundRect(int x,int y,int w,int h,int r,uint16_t c) {rounded(x,y,w,h,r,c,false);}
    void fillRoundRect(int x,int y,int w,int h,int r,uint16_t c) {rounded(x,y,w,h,r,c,true);}
    int drawChar(unsigned char c,int x,int y) {
        if(c<32 || c>127) c=' ';
        int w=advance(c)/scale,h=face==1 ? 8:16;
        int stride=w>9 ? 2:1;
        for(int j=0;j<h;j++) for(int i=0;i<w;i++) {
            bool on=face==1 ? (i<5 && (font[5*c+i] & (1<<j))) :
                (i<8*stride && (chrtbl_f16[c-32][j*stride+i/8] & (128>>(i%8))));
            if(!on && ink==paper) continue;
            for(int a=0;a<scale;a++) for(int b=0;b<scale;b++)
                drawPixel(x+i*scale+a,y+j*scale+b,on ? ink:paper);
        }
        return w*scale;
    }
    int drawString(const char* text,int x,int y) {
        int w=textWidth(text);
        x-=w*(datum%3)/2;
        if(datum>=ML_DATUM) y-=scale*(face==1 ? 4:8);
        while(*text) x+=drawChar(*text++,x,y);
        return w;
    }
};
