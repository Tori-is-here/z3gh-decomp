#include "m2c_prelude.h"

typedef struct Vector4 {
    f32 x, y, z, w;
} Vector4;

typedef struct Layout {
    u8 unknown_00[0x14];
    void **sources;
    u8 unknown_18[4];
    void **timelines;
} Layout;

typedef struct Globals {
    u8 unknown_000[0x10];
    Layout *layout;
    u8 unknown_014[4];
    void *unknown_18;
    void *unknown_1C;
    void *rows[7];
    void *unknown_3C;
    void *unknown_40;
    void *unknown_44;
    void *unknown_48;
    void *unknown_4C;
    void *unknown_50;
    void *unknown_54;
    void *unknown_58;
    void *unknown_5C;
    void *unknown_60;
    void *unknown_64;
    void *unknown_68;
    void *unknown_6C;
    void *unknown_70;
    void *unknown_74;
    void *unknown_78;
    void *unknown_7C;
    u8 unknown_80[0x2C];
    void *unknown_AC;
    void *unknown_B0;
    void *unknown_B4;
    void *unknown_B8;
    u8 unknown_BC[0x1B8];
    void *unknown_274;
    void *unknown_278;
    u8 unknown_27C[0xB4];
    void *unknown_330;
    void *unknown_334;
    void *unknown_338;
    void *unknown_33C;
    void *unknown_340;
    void *unknown_344;
    u8 unknown_348[0x28];
    void (*unknown_370)();
    void (*unknown_374)();
    void (*unknown_378)();
    void (*unknown_37C)();
    void (*unknown_380)();
    s32 unknown_384;
    void (*unknown_388)();
    s32 unknown_38C;
    void (*unknown_390)();
    s32 unknown_394;
    u8 unknown_398[0x20];
    s32 unknown_3B8;
    u8 unknown_3BC[0x24];
    Vector4 color;
    Vector4 other_color;
} Globals;

extern Globals *g_mode_reset_word_00428500;
extern void *build_render_node_from_source(void *, f32);
extern void *acquire_render_record_node(void *, f32);
extern void func_002E12E0(void);
extern void func_002E04A0(void);
extern void func_002DF070(void);
extern void func_002DD480(void);
extern void func_002E71D0();
extern void func_002E2D20();
extern void func_002E29D0();
extern void func_002E24D0();
extern void func_002E22C0();
extern void func_002E1F40();
extern void func_002E1890();

static inline void set_color(Vector4 *color, f32 x, f32 y, f32 z, f32 w)
{
    color->x = x;
    color->y = y;
    color->z = z;
    color->w = w;
}

static inline void create_gauges(void)
{
    Globals *globals = g_mode_reset_word_00428500;
    globals->unknown_AC = acquire_render_record_node(globals->layout->timelines[55], 0.0f);
    globals->unknown_B8 = acquire_render_record_node(globals->layout->timelines[205], 0.0f);
    globals->unknown_B0 = acquire_render_record_node(globals->layout->timelines[114], 0.0f);
    globals->unknown_B4 = acquire_render_record_node(globals->layout->timelines[115], 0.0f);
}

static inline void create_marks(void)
{
    Globals *globals = g_mode_reset_word_00428500;
    globals->unknown_330 = acquire_render_record_node(globals->layout->timelines[402], 0.0f);
    globals->unknown_334 = acquire_render_record_node(globals->layout->timelines[403], 0.0f);
    globals->unknown_338 = acquire_render_record_node(globals->layout->timelines[405], 0.0f);
    globals->unknown_33C = acquire_render_record_node(globals->layout->timelines[404], 0.0f);
    globals->unknown_340 = acquire_render_record_node(globals->layout->timelines[406], 0.0f);
    globals->unknown_344 = acquire_render_record_node(globals->layout->timelines[407], 0.0f);
}

void func_002E7640(void)
{
    Globals *globals = g_mode_reset_word_00428500;
    s32 i;

    globals->unknown_370 = func_002E71D0;
    globals->unknown_18 = build_render_node_from_source(globals->layout->sources[1], 0.0f);
    globals->unknown_374 = func_002E2D20;
    globals->unknown_58 = acquire_render_record_node(globals->layout->timelines[15], 10.0f);
    globals->unknown_48 = build_render_node_from_source(globals->layout->sources[8], 0.0f);
    globals->unknown_4C = acquire_render_record_node(globals->layout->timelines[360], 0.0f);
    globals->unknown_50 = acquire_render_record_node(globals->layout->timelines[361], 0.0f);
    globals->unknown_54 = acquire_render_record_node(globals->layout->timelines[362], 0.0f);
    globals->unknown_5C = acquire_render_record_node(globals->layout->timelines[359], 0.0f);
    globals->unknown_60 = acquire_render_record_node(globals->layout->timelines[358], 0.0f);
    globals->unknown_64 = build_render_node_from_source(globals->layout->sources[6], 0.0f);
    globals->unknown_68 = acquire_render_record_node(globals->layout->timelines[357], 0.0f);
    globals->unknown_6C = acquire_render_record_node(globals->layout->timelines[360], 0.0f);
    globals->unknown_70 = acquire_render_record_node(globals->layout->timelines[361], 0.0f);
    globals->unknown_74 = acquire_render_record_node(globals->layout->timelines[362], 0.0f);
    globals->unknown_78 = build_render_node_from_source(globals->layout->sources[7], 0.0f);
    globals->unknown_40 = build_render_node_from_source(globals->layout->sources[0], 0.0f);
    globals->unknown_274 = build_render_node_from_source(globals->layout->sources[9], 0.0f);
    globals->unknown_44 = acquire_render_record_node(globals->layout->timelines[383], 0.0f);
    globals->unknown_378 = func_002E29D0;
    globals->unknown_1C = build_render_node_from_source(globals->layout->sources[5], 0.0f);
    globals->unknown_278 = build_render_node_from_source(globals->layout->sources[14], 0.0f);
    globals->unknown_37C = func_002E24D0;
    for (i = 0; i < 7; i++)
        globals->rows[i] = acquire_render_record_node(globals->layout->timelines[387 + i], 0.0f);
    globals->unknown_380 = func_002E22C0;
    globals->unknown_3B8 = 0;
    globals->unknown_384 = 0;
    globals->unknown_3C = build_render_node_from_source(globals->layout->sources[22], 0.0f);
    globals->unknown_388 = func_002E1F40;
    globals->unknown_7C = acquire_render_record_node(globals->layout->timelines[197], 0.0f);
    globals->unknown_390 = func_002E1890;
    globals->unknown_38C = 0;
    globals->unknown_394 = 0;
    globals->color.w = 1.0f;
    globals->other_color.w = 1.0f;
    set_color(&globals->color, 1.0f, 1.0f, 1.0f, 1.0f);
    set_color(&globals->other_color, 0.5f, 0.5f, 0.5f, 1.0f);
    func_002E12E0();
    create_gauges();
    func_002E04A0();
    func_002DF070();
    func_002DD480();
    create_marks();
}
