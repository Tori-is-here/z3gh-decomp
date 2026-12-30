#include "m2c_prelude.h"

typedef struct Node Node;
typedef void (*MenuHook)(void);
typedef struct { u8 prefix[0x1C]; MenuHook callback; } MenuTask;
extern void *g_mode_reset_word_00428500;
void set_render_record_value(Node *, s32, f32);
void func_002E3ED0(void), func_002DE7F0(void);
void func_002E3BA0(void), func_002DE2A0(void);
void func_002DEDF0(void), func_002E8A70(void);
void func_002DD700(void), func_002E24D0(void), func_002E2D20(void);
void func_002E14F0(void), func_002E1890(void), func_002E1D90(void);
void func_002E2040(void), func_002E29D0(void);

#define RESET(offset) set_render_record_value(*(Node **)(menu + (offset)), 1, 0.0f)
#define HOOK(offset) (*(MenuHook *)(menu + (offset)))

void func_002E6640(void)
{
    MenuHook mode = 0;
    MenuHook input = 0;
    u8 *menu = g_mode_reset_word_00428500;
    s32 selected = *(s32 *)(menu + 0x3A8);
    *(f32 *)(menu + 0x3B4) = 0.0f;
    switch (selected) {
        case 0:
            mode = func_002E3ED0;
            input = func_002DE7F0;
            RESET(0x2B4);
            RESET(0x2B8);
            break;
        case 1:
            mode = func_002E3BA0;
            input = func_002DE2A0;
            RESET(0x2BC);
            RESET(0x2C0);
            RESET(0x2C4);
            RESET(0x2C8);
            RESET(0x2CC);
            RESET(0x2D0);
            RESET(0x2D4);
            break;
    }
    if (mode != 0) {
        s32 i;
        HOOK(0x370) = mode;
        HOOK(0x39C) = func_002DEDF0;
        HOOK(0x3A0) = input;
        { void *ptr = *(void **)(menu + 0x348);
          void *val = (void *)&func_002E8A70;
          if (&func_002E8A70 == 0) val = (void *)0;
          else val = (void *)&func_002E8A70;
          ((MenuTask *)ptr)->callback = (MenuHook)val;
        }
        HOOK(0x38C) = func_002DD700;
        HOOK(0x37C) = func_002E24D0;
        HOOK(0x374) = func_002E2D20;
        HOOK(0x398) = func_002E14F0;
        HOOK(0x390) = func_002E1890;
        HOOK(0x388) = func_002E1D90;
        HOOK(0x380) = func_002E2040;
        HOOK(0x378) = func_002E29D0;
        RESET(0x78);
        RESET(0x5C);
        RESET(0x60);
        RESET(0x68);
        RESET(0x6C);
        RESET(0x70);
        RESET(0x74);
        for (i = 0; i < 7; i++, menu += 4)
            RESET(0x20);
    }
}
