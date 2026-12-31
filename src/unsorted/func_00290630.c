#include "m2c_prelude.h"

typedef struct {
    s8 values[8];
} Group;

typedef struct {
    s16 left;
    s16 right;
    s16 top;
    s16 bottom;
    s8 first;
    s8 second;
} Layout;

typedef struct {
    Layout layout;
    Group group;
    s8 first;
    s8 second;
} Controls;

typedef struct {
    u8 a;
    u8 b;
    u8 c;
} Options;

typedef struct {
    u16 a;
    s16 b;
} Pair;

typedef struct {
    s8 values[10];
    u8 names[14];
    u8 records[16];
} OldRow;

typedef struct {
    s8 a;
    s8 b;
    s8 unknown02;
    s8 values[8];
    u8 unknown0B;
    u8 names[14];
    u8 records[16];
} NewRow;

typedef struct {
    f32 values[4];
    s32 numbers[4];
    s8 flags[8];
    u8 text[7];
    u8 unknown37;
    u8 title[14];
    u8 unknown46[2];
    s32 kind;
} Tail;

typedef struct {
    u8 a[0x80];
    u8 b[0x1000];
    u8 c[0x120];
    u8 d[0x20];
    Tail tail;
    u8 unknown[12];
} OldProfile;

typedef struct {
    u8 a[0x80];
    u8 b[0x1000];
    u8 c[0x120];
    u8 d[0x20];
    Tail tail;
    s8 language;
    u8 unknown[11];
} NewProfile;

typedef struct {
    u8 unknown0000[0x60];
    Controls controls[1];
    Group group;
    Layout layout;
    Options options;
    u8 unknown0089[2];
    s8 unknown008B;
    s8 unknown008C;
    u64 characters;
    s32 unknown0098;
    s32 unknown009C;
    s8 unknown00A0[4];
    u8 unknown00A4[2];
    u8 unknown00A6[0x17C];
    Pair pair;
    OldRow rows[30];
    u8 unknown06D6[2];
    u8 unknown06D8[0x1C8];
    u8 unknown08A0[0x42C];
    u8 unknown0CCC[0xC];
    u8 unknown0CD8[0x80];
    u8 unknown0D58[8];
    OldProfile profiles[11];
    u8 unknownD410[8];
    u8 unknownD418[4];
    u8 unknownD41C;
    u8 unknownD41D[0x260];
} OldSave;

typedef struct {
    u8 unknown0000[0x60];
    Controls controls[1];
    Group group;
    Layout layout;
    Options options;
    u8 unknown0089;
    s8 is_converted;
    s8 unknown008B;
    s8 unknown008C;
    u64 characters;
    s32 unknown0098;
    s32 unknown009C;
    s8 unknown00A0[4];
    u8 unknown00A4[2];
    s8 flags[3];
    u8 unknown00A9;
    u8 unknown00AA[0x17C];
    Pair pair;
    NewRow rows[30];
    u8 unknown0716[2];
    u8 unknown0718[0x1C8];
    u8 unknown08E0[0x42C];
    u8 unknown0D0C[0xC];
    u8 unknown0D18[0x80];
    u8 unknown0D98[8];
    NewProfile profiles[11];
    u8 unknownD450[8];
    u8 unknownD458[4];
    u8 unknownD45C;
    u8 unknownD45D[0x260];
} NewSave;

extern void *memcpy(void *, const void *, u32);
typedef char a1[sizeof(OldRow) == 0x28 ? 1 : -1];
typedef char a2[sizeof(NewRow) == 0x2A ? 1 : -1];
typedef char a3[sizeof(OldProfile) == 0x1210 ? 1 : -1];
typedef char a4[sizeof(NewProfile) == 0x1210 ? 1 : -1];
typedef char a5[(u32) & ((OldSave *)0)->unknownD418 == 0xD418 ? 1 : -1];
typedef char a6[(u32) & ((NewSave *)0)->unknownD458 == 0xD458 ? 1 : -1];

void func_00290630(NewSave *save, OldSave *old)
{
    s32 i;
    s32 j;

    save->controls[0].layout.left = old->controls[0].layout.left;
    save->controls[0].layout.right = old->controls[0].layout.right;
    save->controls[0].layout.top = old->controls[0].layout.top;
    save->controls[0].layout.bottom = old->controls[0].layout.bottom;
    save->controls[0].layout.first = old->controls[0].layout.first;
    save->controls[0].layout.second = old->controls[0].layout.second;
    save->controls[0].group = old->controls[0].group;
    save->controls[0].first = old->controls[0].first;
    save->controls[0].second = old->controls[0].second;
    save->group = old->group;
    save->layout.left = old->layout.left;
    save->layout.right = old->layout.right;
    save->layout.top = old->layout.top;
    save->layout.bottom = old->layout.bottom;
    save->layout.first = old->layout.first;
    save->layout.second = old->layout.second;
    save->options.a = old->options.a;
    save->options.b = old->options.b;
    save->options.c = old->options.c;
    save->is_converted = 1;
    save->unknown008B = old->unknown008B;
    save->unknown008C = old->unknown008C;
    save->characters = old->characters;
    save->unknown0098 = old->unknown0098;
    save->unknown009C = old->unknown009C;
    save->unknown00A0[0] = old->unknown00A0[0];
    save->unknown00A0[1] = old->unknown00A0[1];
    save->unknown00A0[2] = old->unknown00A0[2];
    save->unknown00A0[3] = old->unknown00A0[3];
    save->flags[0] = 0;
    save->flags[1] = 0;
    save->flags[2] = 0;
    memcpy(save->unknown00AA, old->unknown00A6, 0x17C);
    save->pair.a = old->pair.a;
    save->pair.b = old->pair.b;
    for (i = 0; i < 30; i++) {
        save->rows[i].a = old->rows[i].values[0];
        save->rows[i].b = old->rows[i].values[1];
        save->rows[i].values[0] = old->rows[i].values[2];
        save->rows[i].values[1] = old->rows[i].values[3];
        save->rows[i].values[2] = old->rows[i].values[4];
        save->rows[i].values[3] = old->rows[i].values[5];
        save->rows[i].values[4] = old->rows[i].values[6];
        save->rows[i].values[5] = old->rows[i].values[7];
        save->rows[i].values[6] = old->rows[i].values[8];
        save->rows[i].values[7] = old->rows[i].values[9];
        memcpy(save->rows[i].names, old->rows[i].names, 14);
        memcpy(save->rows[i].records, old->rows[i].records, 16);
    }
    memcpy(save->unknown0718, old->unknown06D8, 0x1C8);
    memcpy(save->unknown08E0, old->unknown08A0, 0x42C);
    memcpy(save->unknown0D18, old->unknown0CD8, 0x80);
    for (j = 0; j < 11; j++) {
        memcpy(save->profiles[j].a, old->profiles[j].a, 0x80);
        memcpy(save->profiles[j].b, old->profiles[j].b, 0x1000);
        memcpy(save->profiles[j].c, old->profiles[j].c, 0x120);
        memcpy(save->profiles[j].d, old->profiles[j].d, 0x20);
        save->profiles[j].tail.values[0] = old->profiles[j].tail.values[0];
        save->profiles[j].tail.values[1] = old->profiles[j].tail.values[1];
        save->profiles[j].tail.values[2] = old->profiles[j].tail.values[2];
        save->profiles[j].tail.values[3] = old->profiles[j].tail.values[3];
        save->profiles[j].tail.numbers[0] = old->profiles[j].tail.numbers[0];
        save->profiles[j].tail.numbers[1] = old->profiles[j].tail.numbers[1];
        save->profiles[j].tail.numbers[2] = old->profiles[j].tail.numbers[2];
        save->profiles[j].tail.numbers[3] = old->profiles[j].tail.numbers[3];
        save->profiles[j].tail.flags[0] = old->profiles[j].tail.flags[0];
        save->profiles[j].tail.flags[1] = old->profiles[j].tail.flags[1];
        save->profiles[j].tail.flags[2] = old->profiles[j].tail.flags[2];
        save->profiles[j].tail.flags[3] = old->profiles[j].tail.flags[3];
        save->profiles[j].tail.flags[4] = old->profiles[j].tail.flags[4];
        save->profiles[j].tail.flags[5] = old->profiles[j].tail.flags[5];
        save->profiles[j].tail.flags[6] = old->profiles[j].tail.flags[6];
        save->profiles[j].tail.flags[7] = old->profiles[j].tail.flags[7];
        memcpy(save->profiles[j].tail.text, old->profiles[j].tail.text, 7);
        memcpy(save->profiles[j].tail.title, old->profiles[j].tail.title, 14);
        save->profiles[j].tail.kind = old->profiles[j].tail.kind;
        save->profiles[j].language = old->controls[0].layout.left;
    }
    memcpy(save->unknownD458, old->unknownD418, 4);
    memcpy(&save->unknownD45C, &old->unknownD41C, 1);
    memcpy(save->unknownD45D, old->unknownD41D, 0x260);
}
