#include "common.h"

extern s32 D_003A47A8;
extern volatile s32 D_003A47AC;
extern s32 D_003A4800[];
extern s32 D_003A4880[];
extern s32 D_003A5950[];
extern s32 D_003A5980[];
extern s32 D_003A5DC0[];
extern s32 D_003A6300[];

s32 func_00118DC8(s32 arg0, s32 *arg1)
{
    *arg1 = arg0 == 0x8001   ? D_003A47A8
            : arg0 == 0x8003 ? (s32)D_003A4800
            : arg0 == 0x8002 ? (s32)D_003A4880
            : arg0 == 0x8004 ? (s32)D_003A5950
            : arg0 == 0x8011 ? D_003A47AC
            : arg0 == 0x8013 ? (s32)D_003A5980
            : arg0 == 0x8012 ? (s32)D_003A5DC0
            : arg0 == 0x8014 ? (s32)D_003A6300
                             : 0;
    return 1;
}
