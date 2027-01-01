/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg/kfiv_mpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libmpeg/mpeg.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

typedef struct {
    int width, height, frameCount, pad0C;
    long long pts, dts;
    long long flags;
    long long pts2nd, dts2nd;
    long long flags2nd;
    struct MpegSys *sys;
} sceMpeg;
typedef int (*sceMpegCallback)(sceMpeg *mp, void *cbdata, void *anyData);
typedef struct {
    unsigned int d4madr;
    unsigned int d4tadr;
    unsigned int d4qwc;
    unsigned int d4chcr;
    unsigned int d3madr;
    unsigned int d3qwc;
    unsigned int d3chcr;
    unsigned int ipubp;
    unsigned int ipuctrl;
} sceIpuDmaEnv;
typedef struct {
    sceMpegCallback func;
    void *data;
} MpegCb;
typedef struct {
    unsigned int base;
    unsigned int size;
    unsigned int cur;
    unsigned int dynamic;
} MpegHeap;
typedef struct MpegSys {
    int isEnd;
    int refCount;
    int outState;
    MpegCb cb[7];
    struct StrCb *strCb;
    int nStrCb;
    sceIpuDmaEnv dmaEnv;
    int usePtsGap;
    int pad74;
    long long ptsGap;
    int lastPts;
    int pad84;
    long long lastShow;
    int halfCount;
    int ni, np, nb;
    int iCount;
    int pCount;
    int bCount;
    int frameBase;
    int csc;
    int centerOffX[3];
    int centerOffY[3];
    int dispWidth;
    int dispHeight;
    int picStructure;
    int imageBuff;
    int buffWidth;
    int buffHeight;
    int buffSize;
    int brokenLink;
    int padEC;
    long long ptm;
    int ptmState;
    int frameBuff[3];
    MpegHeap heap;
} MpegSys;
int sceMpegIsRefBuffEmpty(sceMpeg *mp)
{
    MpegSys *p = mp->sys;
    return p->refCount == 0;
}
