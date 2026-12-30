#include "m2c_prelude.h"

typedef struct Node Node;
typedef void (*MenuHook)(void);
typedef struct tcb_record tcb_record;
typedef void (*TaskHook)(tcb_record *);
typedef struct { u8 prefix[0x1C]; TaskHook callback; } MenuTask;
extern void *g_mode_reset_word_00428500;
extern s8 D_00428074;
void set_render_record_value(Node *, s32, f32);
void func_002E6BD0(void), func_002E29D0(void), func_002E4570(void);
void func_002E9060(tcb_record *);
void func_002E22C0(void), func_002E1F40(void), func_002DD840(void);

#define RESET(offset) set_render_record_value(*(Node **)(menu + (offset)), 1, 0.0f)
#define HOOK(offset) (*(MenuHook *)(menu + (offset)))

extern f32 D_0042803C;
void func_002E6BD0(void)
{
    u8 *menu = g_mode_reset_word_00428500;
    if (*((f32 *)(menu + 0x3b4)) < 75.0f) {
        *((f32 *)(menu + 0x3b4)) += D_0042803C;
        HOOK(0x370) = func_002E6BD0;
        return;
    } else {
        s32 i;
        u8 *entry;
        MenuTask *task;
        TaskHook draw;
        *((f32 *)(menu + 0x3b4)) = 0.0f;
        HOOK(0x378) = func_002E29D0;
        HOOK(0x370) = func_002E4570;
        task = *((MenuTask **)(menu + 0x348));
        if (&func_002E9060 == 0)
            draw = 0;
        else
            draw = func_002E9060;
        task->callback = draw;
        RESET(0x18);
        RESET(0x40);
        RESET(0x1C);
        for (i = 0, entry = menu; i < 7; ++i, entry += 4)
            set_render_record_value(*((Node **)(entry + 0x20)), 1, 0.0f);

        *((f32 *)(menu + 0x3D0)) = 0.0f;
        *((f32 *)(menu + 0x3B8)) = 0.0f;
        HOOK(0x380) = func_002E22C0;
        *((s32 *)(menu + 0x3c0)) = 0;
        HOOK(0x388) = func_002E1F40;
        *((s32 *)(menu + 0x3c4)) = 0;
        HOOK(0x38c) = func_002DD840;
        RESET(0x29C);
        RESET(0x2a0);
        RESET(0x2a4);
        RESET(0x2a8);
        RESET(0x2AC);
        RESET(0x2B0);
    }
}
