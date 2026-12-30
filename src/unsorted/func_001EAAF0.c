#include "m2c_prelude.h"

void func_00144AC0(s32 *p);
void func_00145EE0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void memset_00125858(void *p, s32 v, s32 n);

void func_001EAAF0(void)
{
    s32 buf[16];
    memset_00125858(buf, 0, 0x40);
    buf[0] = 0;
    buf[1] = 0x2D000;
    buf[2] = 0x50000;
    buf[3] = 0xD7000;
    buf[15] = 0x2D000;
    buf[4] = 0x145000;
    func_00144AC0(buf);
    func_00145EE0(3, 3, 0x50A, 0x50A, 0, 0);
}
