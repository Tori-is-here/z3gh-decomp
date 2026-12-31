#include "m2c_prelude.h"

typedef struct Screen {
    u8 unknown_000[0xC];
    void *memory;
    void *block_010;
    void *block_014;
    void *node_018;
    void *node_01C;
    void *node_020[7];
    void *node_03C;
    void *node_040;
    void *node_044;
    void *node_048;
    void *node_04C;
    void *node_050;
    void *node_054;
    void *node_058;
    void *node_05C;
    void *node_060;
    void *node_064;
    void *node_068;
    void *node_06C;
    void *node_070;
    void *node_074;
    void *node_078;
    void *node_07C;
    void *node_080;
    void *node_084;
    void *node_088;
    void *node_08C;
    void *node_090;
    void *node_094;
    void *node_098;
    void *node_09C;
    void *node_0A0;
    void *node_0A4;
    void *node_0A8;
    void *node_0AC;
    void *node_0B0;
    void *node_0B4;
    void *node_0B8;
    void *node_0BC;
    void *node_0C0;
    void *node_0C4;
    void *node_0C8;
    void *node_0CC;
    void *node_0D0;
    void *node_0D4[4];
    void *node_0E4[8];
    void *node_104[2];
    void *node_10C[3];
    void *node_118[2];
    void *node_120[8][10];
    void *node_260[3];
    void *node_26C[2];
    void *node_274;
    void *node_278;
    void *node_27C[2];
    void *node_284;
    void *node_288;
    void *node_28C[3];
    void *node_298;
    void *node_29C;
    void *node_2A0;
    void *node_2A4;
    void *node_2A8;
    void *node_2AC;
    void *node_2B0;
    void *node_2B4;
    void *node_2B8;
    void *node_2BC;
    void *node_2C0;
    void *node_2C4;
    void *node_2C8;
    void *node_2CC;
    void *node_2D0;
    void *node_2D4;
    void *node_2D8;
    void *node_2DC;
    void *node_2E0[4];
    void *node_2F0;
    void *node_2F4;
    void *node_2F8;
    void *node_2FC;
    void *node_300;
    void *node_304;
    void *node_308;
    void *node_30C;
    void *node_310;
    void *node_314;
    void *node_318;
    void *node_31C;
    void *node_320;
    void *node_324;
    void *node_328;
    void *node_32C;
    void *node_330;
    void *node_334;
    void *node_338[2];
    void *node_340;
    void *node_344;
    void *task_348;
    void *task_34C;
    u8 unknown_350[0x18];
    s32 text_368;
    s32 text_36C;
} Screen;

typedef struct Record {
    u8 unknown_00[0x10];
    void *task;
    u8 unknown_14[0x18];
    void *node;
} Record;

extern Screen *g_mode_reset_word_00428500;
extern Record *D_00428504;
extern void collect_render_node_graph(void *, s32);
extern void func_002BD700(void);
extern void func_002C84C0(s32);
extern void func_002ED7D0(void);
extern void release_pool_block(void *);
extern void retire_tcb_record(void *);

static inline void remove_node(void **node)
{
    if (*node != NULL) {
        collect_render_node_graph(*node, 1);
        *node = NULL;
    }
}

static inline void retire_task(void **task)
{
    if (*task != NULL) {
        retire_tcb_record(*task);
        *task = NULL;
    }
}

static inline void release_block(void **block)
{
    if (*block != NULL) {
        release_pool_block(*block);
        *block = NULL;
    }
}

/* Frees the nodes, tasks and memory of the current screen and of its speech record. */
void func_002EA1C0(void)
{
    Screen *screen = g_mode_reset_word_00428500;
    Record *record;
    s32 i;
    s32 j;
    s32 k;

    remove_node(&screen->node_018);
    remove_node(&screen->node_040);
    remove_node(&screen->node_274);
    remove_node(&screen->node_044);
    remove_node(&screen->node_048);
    remove_node(&screen->node_04C);
    remove_node(&screen->node_050);
    remove_node(&screen->node_054);
    remove_node(&screen->node_058);
    remove_node(&screen->node_05C);
    remove_node(&screen->node_060);
    remove_node(&screen->node_064);
    remove_node(&screen->node_068);
    remove_node(&screen->node_06C);
    remove_node(&screen->node_070);
    remove_node(&screen->node_074);
    remove_node(&screen->node_078);
    remove_node(&screen->node_01C);
    remove_node(&screen->node_278);
    for (i = 0; i < 7; i++)
        remove_node(&screen->node_020[i]);
    remove_node(&screen->node_03C);
    remove_node(&screen->node_07C);
    remove_node(&screen->node_080);
    remove_node(&screen->node_0A0);
    remove_node(&screen->node_0A4);
    remove_node(&screen->node_0A8);
    remove_node(&screen->node_084);
    remove_node(&screen->node_088);
    remove_node(&screen->node_08C);
    remove_node(&screen->node_090);
    remove_node(&screen->node_094);
    remove_node(&screen->node_098);
    remove_node(&screen->node_09C);
    remove_node(&screen->node_0AC);
    remove_node(&screen->node_0B8);
    remove_node(&screen->node_0B0);
    remove_node(&screen->node_0B4);
    remove_node(&screen->node_0BC);
    remove_node(&screen->node_0C0);
    remove_node(&screen->node_0C4);
    remove_node(&screen->node_0C8);
    remove_node(&screen->node_0CC);
    remove_node(&screen->node_0D0);
    for (k = 0; k < 4; k++)
        remove_node(&screen->node_0D4[k]);
    for (i = 0; i < 8; i++)
        remove_node(&screen->node_0E4[i]);
    for (i = 0; i < 2; i++) {
        remove_node(&screen->node_104[i]);
        remove_node(&screen->node_118[i]);
    }
    for (i = 0; i < 3; i++)
        remove_node(&screen->node_10C[i]);
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 8; j++)
            remove_node(&screen->node_120[j][i]);
    }
    for (i = 0; i < 3; i++)
        remove_node(&screen->node_260[i]);
    for (i = 0; i < 2; i++) {
        remove_node(&screen->node_27C[i]);
        remove_node(&screen->node_26C[i]);
    }
    remove_node(&screen->node_284);
    remove_node(&screen->node_298);
    remove_node(&screen->node_29C);
    remove_node(&screen->node_2A0);
    remove_node(&screen->node_2A4);
    remove_node(&screen->node_2A8);
    remove_node(&screen->node_2AC);
    remove_node(&screen->node_2B0);
    remove_node(&screen->node_2B4);
    remove_node(&screen->node_2B8);
    remove_node(&screen->node_2BC);
    remove_node(&screen->node_2C0);
    remove_node(&screen->node_2C4);
    remove_node(&screen->node_2C8);
    remove_node(&screen->node_2CC);
    remove_node(&screen->node_2D0);
    remove_node(&screen->node_2D4);
    remove_node(&screen->node_2D8);
    remove_node(&screen->node_2DC);
    for (i = 0; i < 4; i++)
        remove_node(&screen->node_2E0[i]);
    remove_node(&screen->node_288);
    for (i = 0; i < 3; i++)
        remove_node(&screen->node_28C[i]);
    remove_node(&screen->node_2F0);
    remove_node(&screen->node_324);
    remove_node(&screen->node_328);
    remove_node(&screen->node_32C);
    remove_node(&screen->node_2F4);
    remove_node(&screen->node_2F8);
    remove_node(&screen->node_2FC);
    remove_node(&screen->node_300);
    remove_node(&screen->node_304);
    remove_node(&screen->node_308);
    remove_node(&screen->node_30C);
    remove_node(&screen->node_310);
    remove_node(&screen->node_314);
    remove_node(&screen->node_318);
    remove_node(&screen->node_31C);
    remove_node(&screen->node_320);
    release_block(&screen->block_010);
    release_block(&screen->block_014);
    remove_node(&screen->node_330);
    remove_node(&screen->node_334);
    for (i = 0; i < 2; i++)
        remove_node(&screen->node_338[i]);
    remove_node(&screen->node_340);
    remove_node(&screen->node_344);
    retire_task(&screen->task_348);
    retire_task(&screen->task_34C);
    func_002C84C0(screen->text_368);
    func_002C84C0(screen->text_36C);
    func_002BD700();
    func_002ED7D0();
    screen = g_mode_reset_word_00428500;
    record = D_00428504;
    retire_task(&record->task);
    remove_node(&record->node);
    release_block((void **)&D_00428504);
    release_block(&screen->memory);
    release_block((void **)&g_mode_reset_word_00428500);
}
