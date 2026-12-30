#include "m2c_prelude.h"
typedef struct Color { f32 x, y, z, w; } Color;
typedef struct Frame { Color position; u128 scale; u128 rotation; Color values[2]; } Frame;
typedef struct Pair { Color a, b; } Pair;
typedef struct Bytes { s8 bytes[32]; } Bytes __attribute__((aligned(1)));
extern const Bytes D_004088C0[], D_004088E0[];
typedef struct Slot { u8 unknown_00[0x60]; } Slot;
typedef struct Record { u8 unknown_00[0x40]; } Record;
typedef struct Entry { u8 unknown_00[0x20]; } Entry;
extern Slot *D_0042829C; extern Slot **D_004282A0;
extern s32 D_004282A4, D_004282A8, D_004282AC, D_004282B0;
extern Frame *D_004282B8; extern Frame **D_004282BC;
extern Frame *D_004282C0; extern Frame **D_004282C4;
extern s32 D_004282C8, D_004282CC;
extern Record *D_004282D0; extern Record **D_004282D4;
extern s32 D_004282D8, D_004282DC, D_004282E0;
extern Entry *D_004282E4; extern Entry **D_004282E8;
extern s32 D_004282EC, D_004282F0, D_004282F4, D_004282F8, D_004282FC, D_00428300, D_0042830C, D_00428310, D_00428314;
extern u8 D_00428318[4];
extern s32 D_0042831C;
typedef struct List { s32 unknown_00[4]; s32 unknown_10; struct List *next; } List;
extern s32 D_005418C0[], D_005418D0[], D_005418E0[], D_005418F4[];
extern void *D_005418D4[], *D_005418F0[];
extern u8 D_00541900[];
extern void *memset(void *, s32, u32);
extern const u128 D_004088B0[];
static inline void initialize_frame(Frame *frame)
{
    Pair values;
    u128 scale[2];
    Color position = {0.0f, 0.0f, 0.0f, 1.0f};
    frame->position = position;
    *(Bytes *)scale = *D_004088C0;
    frame->scale = scale[0];
    frame->rotation = scale[1];
    *(Bytes *)&values = *D_004088E0;
    *(Pair *)frame->values = values;
}
void initialize_render_graph_pool_contents(void)
{
    s32 i;
    memset(D_0042829C, 0, D_004282AC * sizeof(Slot));
    memset(D_004282A0, 0, D_004282AC * 4);
    for (i = 0; i < D_004282AC; i++)
        D_004282A0[i] = &D_0042829C[i];
    D_004282A4 = 0;
    D_004282A8 = 0;
    D_004282B0 = 0;
    memset(D_004282B8, 0, D_004282C8 * 0x50);
    memset(D_004282BC, 0, D_004282CC * 4);
    D_004282C8 = 0;
    D_004282CC = 0;
    D_004282C0 = D_004282B8;
    D_004282C4 = D_004282BC;
    initialize_frame(D_004282C0);
    memset(D_004282D0, 0, D_004282E0 * sizeof(Record));
    memset(D_004282D4, 0, D_004282E0 * 4);
    for (i = 0; i < D_004282E0; i++)
        D_004282D4[i] = &D_004282D0[i];
    D_004282D8 = 0;
    D_004282DC = 0;
    memset(D_004282E4, 0, D_004282E0 * sizeof(Entry));
    memset(D_004282E8, 0, D_004282E0 * 4);
    for (i = 0; i < D_004282F4; i++)
        D_004282E8[i] = &D_004282E4[i];
    D_004282EC = 0;
    D_004282F0 = 0;
    *D_005418C0 = 0;
    *D_005418E0 = -1;
    *D_005418D4 = D_005418E0;
    *D_005418F0 = D_005418C0;
    *D_005418D0 = 0;
    *D_005418F4 = 0;
    D_004282F8 = 0;
    D_004282FC = 0;
    D_00428300 = 0;
    D_0042830C = 0;
    D_00428310 = 0;
    memset(D_00541900, 0, 0x20);
    D_00428314 = 0;
    memset(D_00428318, 0, 4);
    D_0042831C = 0;
}
