#include "common.h"

typedef unsigned int QWord __attribute__((mode(TI)));
typedef struct GParam {
    s16 inter;
    s16 omode;
    s16 ffmd;
    s16 version;
    s64 intc;
} GParam;

typedef struct DispEnv {
    s64 pmode;
    s64 smode2;
    s64 dispfb;
    s64 display;
    s64 bgcolor;
} DispEnv;

typedef struct DrawEnv {
    s64 frame;
    s64 rest[15];
} DrawEnv;

typedef struct Clear {
    s64 data[12];
} Clear;

typedef struct GifTag {
    u64 nloop : 15;
    u64 eop : 1;
    u64 pad : 30;
    u64 pre : 1;
    u64 prim : 11;
    u64 flag : 2;
    u64 nreg : 4;
    u64 reg0 : 4;
    u64 reg1 : 60;
} GifTag __attribute__((aligned(16)));

typedef struct DoubleBuffer {
    DispEnv disp[2];
    GifTag tag0;
    DrawEnv draw01;
    DrawEnv draw02;
    Clear clear0;
    GifTag tag1;
    DrawEnv draw11;
    DrawEnv draw12;
    Clear clear1;
} DoubleBuffer;

GParam *sceGsGetGParam(void);
s32 func_00100508(DispEnv *, s16, s16, s16, s16, s16);
s32 func_001012B8(DrawEnv *, s16, s16, s16, s16, s16);
s32 sceGsSetDefDrawEnv(DrawEnv *, s16, s16, s16, s16, s16);
s32 sceGsSetDefClear(Clear *, s16, s16, s16, s16, s16, u8, u8, u8, u8, u32);
s16 sceGszbufaddr(s16, s16, s16);

typedef struct Fbp {
    u64 fbp : 9;
    u64 rest : 55;
} Fbp;

void func_00101520(DoubleBuffer *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6)
{
    s32 address;
    s32 page;
    s16 short_page;
    GParam *param = sceGsGetGParam();

    func_00100508(&arg0->disp[0], arg1, arg2, arg3, 0, 0);
    func_00100508(&arg0->disp[1], arg1, arg2, arg3, 0, 0);
    sceGsSetDefDrawEnv(&arg0->draw01, arg1, arg2, arg3, arg4, arg5);
    func_001012B8(&arg0->draw02, arg1, arg2, arg3, arg4, arg5);
    sceGsSetDefDrawEnv(&arg0->draw11, arg1, arg2, arg3, arg4, arg5);
    func_001012B8(&arg0->draw12, arg1, arg2, arg3, arg4, arg5);
    if (arg6) {
        sceGsSetDefClear(&arg0->clear0, arg4, 0x800 - (arg2 >> 1), 0x800 - (arg3 >> 1), arg2, arg3, 0, 0, 0,
                         0, 0);
        sceGsSetDefClear(&arg0->clear1, arg4, 0x800 - (arg2 >> 1), 0x800 - (arg3 >> 1), arg2, arg3, 0, 0, 0,
                         0, 0);
    }
    *(QWord *)&arg0->tag0 = 0;
    arg0->tag0.nloop = arg6 ? 22 : 16;
    arg0->tag0.eop = 1;
    arg0->tag0.nreg = 1;
    arg0->tag0.reg0 = 14;
    *(QWord *)&arg0->tag1 = 0;
    arg0->tag1.nloop = arg6 ? 22 : 16;
    arg0->tag1.eop = 1;
    arg0->tag1.nreg = 1;
    arg0->tag1.reg0 = 14;
    address = sceGszbufaddr(arg1, arg2, arg3);
    if ((param->inter == 1 && param->ffmd == 1) || param->inter == 0) {
        page = address >> 1;
        short_page = page;
        ((Fbp *)&arg0->disp[1].dispfb)->fbp = short_page;
        ((Fbp *)&arg0->draw01.frame)->fbp = page;
        ((Fbp *)&arg0->draw02.frame)->fbp = page;
    }
}
