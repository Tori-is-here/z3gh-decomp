#include "m2c_prelude.h"

typedef struct Selection {
    u8 unknown_00[4];
    s8 first;
    s8 values[7];
    s32 stage;
    u8 unknown_10[0x30];
} Selection;

typedef struct Settings {
    u8 unknown_0000[0x11E7];
    s8 first;
    s8 values[7];
    u8 unknown_11EF[0x11];
    s32 stage;
} Settings;

typedef struct Request {
    u8 unknown_00[0x10];
    s32 mode;
    s32 enabled;
    u8 unknown_18[0x18];
} Request;

extern u8 *g_mode_reset_word_004284DC;
extern Settings *D_0055ECC4[];
extern void func_002C5420(Selection *);
extern void func_002C5530(void);
extern void func_002C7BD0(Request *);
extern void retire_tcb_record(void *);
extern void release_pool_block(void *);
extern void func_002ACB00(void);

typedef struct Work {
    u8 unknown_00[8];
    void *task;
} Work;

extern Work *D_00428480;
extern s32 D_00428488;

static inline void apply_selection(Selection *selection)
{
    Settings *settings = D_0055ECC4[0];
    s32 i;

    settings->first = selection->first;
    for (i = 0; i < 7; i++)
        settings->values[i] = selection->values[i];
    settings->stage = selection->stage;
    func_002C5530();
}

void func_002AC820(void)
{
    Selection selection;
    Request request;

    switch (*(s32 *)(g_mode_reset_word_004284DC + 0x27C)) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        func_002C5420(&selection);
        apply_selection(&selection);
        request.enabled = 1;
        request.mode = 2;
        func_002C7BD0(&request);
        {
            Work *work = D_00428480;
            if (work->task != 0) {
                retire_tcb_record(work->task);
                work->task = 0;
            }
        }
        if (D_00428480 != 0) {
            release_pool_block(D_00428480);
            D_00428480 = 0;
        }
        D_00428488 = 0;
        func_002ACB00();
        return;
    }
}
