#include "m2c_prelude.h"

void func_00283130();
void func_002831D0(s32);
void func_00313570(void *);
void release_file_request(s32, s32);
void release_pool_block(void *);
void retire_tcb_record(s32);

typedef struct { void *p0; void *p4; s32 a8; } S1;
typedef struct { s32 a0; s32 a4; s32 a8; u8 *aC; s32 a10; } S0;
extern S0 *D_00428568;

extern void func_00300290();
void func_003141D0(void)
{
    S0 *s0 = D_00428568;
    void **s2;
    S1 *s1;
    if (s0 != 0) {
        s2 = (void **)(s0->aC + 0x30);
        s1 = *s2;
        if (s1->a8 != 0)
            func_002831D0(s1->a8);
        func_00283130();
        func_00300290();
        release_pool_block(s1);
        func_00313570(s2);
        if (((void *)s0->a0) != 0)
            release_file_request(s0->a0, 0);
        if (((void *)s0->a4) != 0)
            release_file_request(s0->a4, 0);
        if (s1->p0 != 0)
            release_pool_block(s1->p0);
        if (s1->p4 != 0)
            release_pool_block(s1->p4);
        if (((void *)s0->a8) != 0) {
            retire_tcb_record(s0->a8);
        }
        if (s0->a10 != 0)
            retire_tcb_record(s0->a10);
        retire_tcb_record((s32)s0->aC);
        release_pool_block(s0);
        D_00428568 = 0;
    }
}
