#include "m2c_prelude.h"

void func_001F2300(void *, s32);
void func_001F3600(s32, s32);
void func_001F3620(s32, s32);
void func_002E8E80(void);
s32 func_002ED7B0(void);
void *allocate_pool_block(s32, s32, void *, s32);
void memcpy_001256A0(void *, void *, s32);
void release_pool_block(void *);
extern char D_00426B08[];
extern u8 *g_mode_reset_word_00428500;
extern s8 D_0046A5D6[];
extern u8 D_00543C90[];
extern void func_002E27B0();
extern void func_002E7B60();

static inline void helper(void)
{
  u8 *g = g_mode_reset_word_00428500;
  *(void **)(g + 0x378) = (void *)func_002E27B0;
  *(s32 *)(g + 0x3b4) = 0;
  *(s32 *)(g + 0x3B8) = 0; *(s32 *)(g + 0x3BC) = 0;
  func_001F3620(5, 0);
  func_001F3600(0xA, 0);
}
typedef struct { u8 pad[0x1C]; void *cb; } S0;
extern void func_001F3580();
void func_002E7FB0(S0 *arg0)
{
    void *p;
    s32 v;
    func_002E8E80();
    v = func_002ED7B0();
    switch (v) {
    case 4:
        p = allocate_pool_block(0xD6C0, 0, D_00426B08, 0x8F0);
        memcpy_001256A0(p, D_00543C90 + *D_0046A5D6 * 0xD6C0, 0xD6C0);
        func_001F2300(p, 0xD6C0);
        release_pool_block(p);
        break;

    case 5:

    case 3:
        break;

    default:
        return;
    }

    func_001F3580();
    arg0->cb = (func_002E7B60 == 0) ? (0) : (func_002E7B60);
    helper();
}
