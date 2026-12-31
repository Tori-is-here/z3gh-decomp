#include "m2c_prelude.h"

typedef struct Bytes8 {
    s8 value[8];
} Bytes8;

typedef struct Settings {
    s16 unknown_00, unknown_02, unknown_04;
    s8 unknown_06, unknown_07;
    Bytes8 unknown_08;
    s8 unknown_10, unknown_11;
    Bytes8 unknown_12;
    s16 unknown_1A, unknown_1C;
    s16 unknown_1E, unknown_20;
    s32 unknown_24, unknown_28;
    s16 unknown_2C;
    s32 unknown_30;
    f32 color[3];
    s8 unknown_40, unknown_41, unknown_42;
} Settings;

typedef struct Character {
    u8 unknown_0000[0x11E7];
    s8 unknown_11E7;
    s8 unknown_11E8[8];
    s8 unknown_11F0[0x10];
    s32 unknown_1200;
    u8 unknown_1204[0xC];
} Character;

typedef struct State {
    u8 unknown_00000[0x80];
    u128 unknown_00080, unknown_00090;
    s32 unknown_000A0;
    s8 unknown_000A4, unknown_000A5, unknown_000A6, unknown_000A7;
    u8 unknown_000A8[3];
    s8 unknown_000AB;
    s32 unknown_000AC, unknown_000B0;
    s64 unknown_000B8;
    s8 unknown_000C0, unknown_000C1, unknown_000C2, unknown_000C3;
    u8 unknown_000D0[0x80] __attribute__((aligned(16)));
    Character characters[38];
    s64 unknown_2AFB0;
    s32 unknown_2AFB8, unknown_2AFBC;
    s8 unknown_2AFC0;
    u8 unknown_2AFC1[0x28];
    u8 inputs[0x260];
    u8 unknown_2B249[7];
    u8 unknown_2B250[0x216];
    u8 unknown_2B466[0x66C];
    u8 unknown_2BAD2[0x16];
    Settings settings;
} State;

typedef struct SavedCount {
    s8 unknown_00;
    s8 unknown_01[7];
    s32 unknown_08;
} SavedCount;

typedef struct Save {
    u8 unknown_0000[0x30];
    u128 unknown_0030, unknown_0040;
    s32 unknown_0050;
    u8 unknown_0054[0xC];
    s16 unknown_0060, unknown_0062, unknown_0064, unknown_0066;
    s8 unknown_0068, unknown_0069;
    Bytes8 unknown_006A;
    s8 unknown_0072, unknown_0073;
    Bytes8 unknown_0074;
    s16 unknown_007C, unknown_007E, unknown_0080, unknown_0082;
    u8 unknown_0084;
    s8 unknown_0085;
    u8 color[3];
    s8 unknown_0089, unknown_008A, unknown_008B, unknown_008C;
    s64 unknown_0090;
    s32 unknown_0098, unknown_009C;
    s8 unknown_00A0, unknown_00A1, unknown_00A2, unknown_00A3;
    u16 unknown_00A4;
    s8 unknown_00A6, unknown_00A7, unknown_00A8;
    u8 unknown_00A9;
    u8 unknown_00AA[0x66C];
    u8 unknown_0716[2];
    SavedCount counts[38];
    u8 unknown_08E0[0x216];
    u8 unknown_0AF6[2];
    s8 names[38][14];
    u8 unknown_0D0C[0xC];
    u8 unknown_0D18[0x80];
    u8 unknown_0D98[8];
    Character characters[11];
    s64 unknown_D450;
    s32 unknown_D458;
    s8 unknown_D45C;
    u8 inputs[0x260];
} Save;

extern void *memcpy(void *, const void *, u32);
extern void rebuild_input_state_from_snapshot(State *, u8 *);

void func_001F2700(State *state, Save *save)
{
    Settings *settings = &state->settings;
    s32 i;

    state->unknown_00080 = save->unknown_0030;
    state->unknown_00090 = save->unknown_0040;
    state->unknown_000A0 = save->unknown_0050;
    settings->unknown_00 = save->unknown_0060;
    settings->unknown_02 = save->unknown_0062;
    settings->unknown_04 = save->unknown_0064;
    settings->unknown_2C = save->unknown_0066;
    settings->unknown_06 = save->unknown_0068;
    settings->unknown_07 = save->unknown_0069;
    settings->unknown_08 = save->unknown_006A;
    settings->unknown_10 = save->unknown_0072;
    settings->unknown_11 = save->unknown_0073;
    settings->unknown_12 = save->unknown_0074;
    settings->unknown_1E = save->unknown_007C;
    settings->unknown_20 = save->unknown_007E;
    settings->unknown_24 = save->unknown_0080;
    settings->unknown_28 = save->unknown_0082;
    settings->unknown_30 = save->unknown_0085;
    settings->color[0] = (u32)save->color[0] * (1.0f / 255.0f);
    settings->color[1] = (u32)save->color[1] * (1.0f / 255.0f);
    settings->color[2] = (u32)save->color[2] * (1.0f / 255.0f);
    settings->unknown_40 = save->unknown_0089;
    settings->unknown_41 = save->unknown_008A;
    settings->unknown_42 = save->unknown_008B;
    state->unknown_000AB = save->unknown_008C;
    state->unknown_000AC = save->unknown_00A4;
    state->unknown_000A4 = save->unknown_00A0;
    state->unknown_2AFB8 = save->unknown_0098;
    state->unknown_000B0 = save->unknown_009C;
    state->unknown_000A5 = save->unknown_00A1;
    state->unknown_000A6 = save->unknown_00A2;
    state->unknown_000A7 = save->unknown_00A3;
    state->unknown_000B8 = save->unknown_0090;
    state->unknown_000C0 = save->unknown_00A6;
    state->unknown_000C1 = save->unknown_00A7;
    state->unknown_000C2 = save->unknown_00A8;
    state->unknown_000C3 = 0;
    memcpy(state->unknown_2B466, save->unknown_00AA, sizeof(save->unknown_00AA));
    memcpy(state->unknown_2B250, save->unknown_08E0, sizeof(save->unknown_08E0));
    memcpy(state->unknown_000D0, save->unknown_0D18, sizeof(save->unknown_0D18));
    memcpy(&state->characters[0], &save->characters[0], sizeof(Character));
    memcpy(&state->characters[2], &save->characters[1], sizeof(Character));
    memcpy(&state->characters[3], &save->characters[2], sizeof(Character));
    memcpy(&state->characters[4], &save->characters[3], sizeof(Character));
    memcpy(&state->characters[7], &save->characters[4], sizeof(Character));
    memcpy(&state->characters[10], &save->characters[5], sizeof(Character));
    memcpy(&state->characters[11], &save->characters[6], sizeof(Character));
    memcpy(&state->characters[12], &save->characters[7], sizeof(Character));
    memcpy(&state->characters[13], &save->characters[8], sizeof(Character));
    memcpy(&state->characters[17], &save->characters[9], sizeof(Character));
    memcpy(&state->characters[34], &save->characters[10], sizeof(Character));
    for (i = 0; i < 38; i++)
        memcpy(state->characters[i].unknown_11F0, save->names[i], sizeof(save->names[i]));
    for (i = 0; i < 38; i++) {
        state->characters[i].unknown_11E7 = save->counts[i].unknown_00;
        memcpy(state->characters[i].unknown_11E8, save->counts[i].unknown_01,
               sizeof(save->counts[i].unknown_01));
        state->characters[i].unknown_1200 = save->counts[i].unknown_08;
    }
    state->unknown_2AFB0 = save->unknown_D450;
    state->unknown_2AFBC = save->unknown_D458;
    state->unknown_2AFC0 = save->unknown_D45C;
    memcpy(state->inputs, save->inputs, sizeof(save->inputs));
    rebuild_input_state_from_snapshot(state, state->inputs);
}
