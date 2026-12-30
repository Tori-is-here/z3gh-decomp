#include "m2c_prelude.h"
#include <stddef.h>

typedef struct RenderGraphSourceNode RenderGraphSourceNode;
typedef struct { float x, y, z, w; } StateVector;
typedef unsigned __int128 StateQuad;
typedef struct { StateQuad b, c; } PushedStatePair;
typedef struct { StateVector a; PushedStatePair pair; StateVector d, e; } PushedStateRecord;
typedef struct { StateQuad a, b; } DefaultStatePair;
typedef struct { StateVector d, e; } DefaultStateTail;
typedef struct { StateVector a; DefaultStatePair pair; DefaultStateTail tail; } DefaultStateRecord;
typedef struct {
    u8 opaque00[0x14];
    const RenderGraphSourceNode **sources;
} MenuRenderGraph;
typedef struct {
    u8 metadata[8];
    u8 saved_state[16];
    u8 tail[8];
} MenuSideRecord;
typedef struct {
    u8 opaque00[0x28];
    MenuRenderGraph *graph;
    u8 *resource;
    u8 opaque30[0x28];
    MenuSideRecord side0;
    MenuSideRecord side1;
    u8 opaque98[8];
    s32 clockA0;
    u8 opaqueA4[0x24];
    s32 actionC8;
    u8 opaqueCC[4];
    s32 clockD0;
    u8 opaqueD4[0x2C];
    s32 clock100;
    u8 opaque104[0x2C];
    s32 clock130;
    u8 opaque134[0x24];
    s32 graph_index;
    u8 opaque15C[4];
    s32 graph_clock;
    u8 opaque164[0x2C];
    s32 clock190;
} MenuScenePrefix;

void func_0027BF80(void);
void func_0027BA20(s32 side, s32 mode);
void func_001F2510(u8 *roster);
s32 func_002ED7B0(void);
s32 func_002943F0(s32,s32,s32,s32,s32,s32,s32,void *,s32);
s32 func_00145200(s32 route, s32 command, f32 gain);
s32 func_00145040(s32 route, s32 command, s32 resource, s32 *optional);
void func_0027C760(u8 *task);
void func_0027D7F0(u8 *task);
void set_scene_runtime_mode_selection(s32 mode);
void *memcpy_001256A0(void *out, const void *from, s32 size);
void build_and_dispatch_render_records_from_source_graph(const RenderGraphSourceNode *source, f32 value, s32 after_children);
void push_render_state_record(const PushedStateRecord *source);
void load_default_render_state_record(DefaultStateRecord *destination);
void pop_render_state_record(void);
void queue_zbuf_register_update(s32, s32);
void set_resource_translation_context(u8 *resource, s32 base);

extern u8 *D_004283AC;
#define ACTIVE_MENU_SCENE ((MenuScenePrefix *)D_004283AC)
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern f32 D_004960D0[];

typedef struct { struct { s8 first; s8 second; } pair[4]; } RosterBytePairs4;
typedef struct { struct { s8 first; s8 second; } pair[8]; } RosterPair10;
typedef struct { struct { s8 first; s8 second; } pair[8]; } RosterPair20;
typedef struct { struct { s8 first; s8 second; } pair[10]; } RosterPair68;
typedef struct { struct { s8 first; s8 second; } pair[6]; } RosterPairD0C;
typedef struct { struct { s16 first; s16 second; } pair[411]; } RosterPairAA;
typedef struct { struct { s32 first; s32 second; } pair[57]; } RosterPair718;
typedef struct { struct { s16 first; s16 second; } pair[267]; } RosterPair8E0;
typedef struct { struct { s32 first; s32 second; } pair[16]; } RosterPairD18;
typedef struct { struct { s8 first; s8 second; } pair[304]; } RosterPairD45D;
typedef struct { s128 value[0xC6B]; } RosterVectorRegion;
typedef struct { f32 x; f32 y; f32 z; } RosterFloatTriplet;
typedef struct { u8 x; u8 y; u8 z; } RosterByteTriplet;
typedef struct { u8 x; u8 y; u8 z; } RosterFlagTriplet;
typedef struct SelectionRoster {
    RosterBytePairs4 entry0;
    s32 field08;
    s32 field0C;
    RosterPair10 field10;
    RosterPair20 field20;
    s128 field30;
    s128 field40;
    s32 field50;
    RosterFloatTriplet field54;
    s16 field60;
    s16 field62;
    s16 field64;
    s16 field66;
    RosterPair68 field68;
    s16 field7C;
    s16 field7E;
    s16 field80;
    s16 field82;
    s8 field84;
    s8 field85;
    u8 field86;
    u8 field87;
    u8 field88;
    s8 field89;
    s8 field8A;
    s8 field8B;
    s8 field8C;
    RosterByteTriplet field8D;
    s64 field90;
    s32 field98;
    s32 field9C;
    s8 fieldA0;
    RosterFlagTriplet fieldA1;
    u16 fieldA4;
    s8 fieldA6; s8 fieldA7; s8 fieldA8; s8 fieldA9; RosterPairAA fieldAA;
    RosterPair718 field718;
    RosterPair8E0 field8E0;
    RosterPairD0C fieldD0C;
    RosterPairD18 fieldD18;
    RosterVectorRegion fieldDA0;
    s64 fieldD450;
    s32 fieldD458;
    s8 fieldD45C;
    RosterPairD45D fieldD45D;
} SelectionRoster;

/* Two 16-byte-aligned retail roster records. The destination owner has the
 * same two records at +0x280, after its fixed header. */
extern SelectionRoster D_00543C90[2];

#define ADVANCE(clock) ((clock) = (s32)((u32)(clock) + 1u))

void func_0027C940(u8 *task)
{
    MenuSideRecord *left;
    MenuSideRecord *right;
    u8 save[16];
    MenuRenderGraph *graph;
    u8 *resource;
    s32 mode;
    ADVANCE(ACTIVE_MENU_SCENE->clockA0);
    ADVANCE(ACTIVE_MENU_SCENE->clock100);
    ADVANCE(ACTIVE_MENU_SCENE->clock130);
    ADVANCE(ACTIVE_MENU_SCENE->clock190);
    ADVANCE(ACTIVE_MENU_SCENE->clockD0);
    func_0027BF80();
    ADVANCE(ACTIVE_MENU_SCENE->graph_clock);
    resource = ACTIVE_MENU_SCENE->resource;
    D_004282F8 = resource;
    D_00428300 = 0x11401400;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x11401400);
    D_00427EB8 = 0;
    queue_zbuf_register_update(0, 1);
    graph = ACTIVE_MENU_SCENE->graph;
    push_render_state_record(0);
    load_default_render_state_record(0);
    build_and_dispatch_render_records_from_source_graph(graph->sources[ACTIVE_MENU_SCENE->graph_index],
                                                        ACTIVE_MENU_SCENE->graph_clock * D_0042803C, 1);
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
    mode = func_002ED7B0();
    switch (mode) {
    case 4:
        left = &ACTIVE_MENU_SCENE->side0;
        right = &ACTIVE_MENU_SCENE->side1;
        memcpy_001256A0(save, left->saved_state, sizeof(save));
        memcpy_001256A0(left->saved_state, right->saved_state, sizeof(save));
        memcpy_001256A0(right->saved_state, save, sizeof(save));
        {
            MenuScenePrefix *scene = ACTIVE_MENU_SCENE;
            scene->actionC8 = 8;
            scene->clockD0 = 0;
        }
        func_00145200(0, 0, *D_004960D0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 0x13, 0);
        }
        *((void (**)(u8 *))(task + 0x1C)) = (func_0027C760 == 0) ? (0) : (func_0027C760);
        goto update_mode;

    case 5:

    case 3:
        set_scene_runtime_mode_selection(1);
        *((void (**)(u8 *))(task + 0x1C)) = (func_0027D7F0 == 0) ? (0) : (func_0027D7F0);
        goto update_mode;

    case 6: {
        s32 var_s2 = 0;
        s32 var_s1 = 0;
        SelectionRoster *var_s0 = D_00543C90;
        do {
            SelectionRoster *dst = (SelectionRoster *)(D_004283AC + var_s1 + 0x280);
            dst->entry0 = var_s0->entry0;
            dst->field08 = var_s0->field08;
            dst->field0C = var_s0->field0C;
            dst->field10 = var_s0->field10;
            dst->field20 = var_s0->field20;
            dst->field30 = var_s0->field30;
            dst->field40 = var_s0->field40;
            dst->field50 = var_s0->field50;
            dst->field54 = var_s0->field54;
            dst->field60 = var_s0->field60;
            dst->field62 = var_s0->field62;
            dst->field64 = var_s0->field64;
            dst->field66 = var_s0->field66;
            dst->field68 = var_s0->field68;
            dst->field7C = var_s0->field7C;
            dst->field7E = var_s0->field7E;
            dst->field80 = var_s0->field80;
            dst->field82 = var_s0->field82;
            dst->field84 = var_s0->field84;
            dst->field85 = var_s0->field85;
            dst->field86 = var_s0->field86;
            dst->field87 = var_s0->field87;
            dst->field88 = var_s0->field88;
            dst->field89 = var_s0->field89;
            dst->field8A = var_s0->field8A;
            dst->field8B = var_s0->field8B;
            dst->field8C = var_s0->field8C;
            dst->field8D = var_s0->field8D;
            dst->field90 = var_s0->field90;
            dst->field98 = var_s0->field98;
            dst->field9C = var_s0->field9C;
            dst->fieldA0 = var_s0->fieldA0;
            dst->fieldA1 = var_s0->fieldA1;
            dst->fieldA4 = var_s0->fieldA4;
            dst->fieldA6 = var_s0->fieldA6;
            dst->fieldA7 = var_s0->fieldA7;
            dst->fieldA8 = var_s0->fieldA8;
            dst->fieldA9 = var_s0->fieldA9;
            dst->fieldAA = var_s0->fieldAA;
            dst->field718 = var_s0->field718;
            dst->field8E0 = var_s0->field8E0;
            dst->fieldD0C = var_s0->fieldD0C;
            dst->fieldD18 = var_s0->fieldD18;
            dst->fieldDA0 = var_s0->fieldDA0;
            dst->fieldD450 = var_s0->fieldD450;
            dst->fieldD458 = var_s0->fieldD458;
            dst->fieldD45C = var_s0->fieldD45C;
            dst->fieldD45D = var_s0->fieldD45D;
            func_0027BA20(var_s2, 1);
            func_001F2510(D_004283AC + var_s1 + 0x280);
            var_s1 += sizeof(SelectionRoster);
            ++var_s0;
            var_s2 += 1;
        } while (var_s2 < 2);
        return;
    }

    default:
        return;
    }

update_mode:
    {
        MenuScenePrefix *scene = ACTIVE_MENU_SCENE;
        scene->graph_index = 4;
        scene->graph_clock = 0;
    }

    func_002943F0(6, 0, 0, 0, 0, 0, 0, 0, 0x1F);
}
