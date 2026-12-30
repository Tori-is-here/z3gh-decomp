#include "common.h"

/* The object's real type is not known yet. Only the fields used here are named, by offset. */
typedef struct {
    u8 pad_000[0x24];
    f32 unk_024;
    u8 pad_028[0x20];
    f32 unk_048[4];
    u8 pad_058[0x30];
    f32 unk_088[16];
    u8 pad_0C8[0x28];
    s32 unk_0F0;
    u8 pad_0F4[0x1C];
    s64 unk_110;
} UnkObject;

extern f32 D_00427980;
extern f32 D_00428158;

/* Three tables with one row per index, each followed later by a second copy of the same size. */
extern f32 D_0044AAA0[16];
extern f32 D_0044AAE0[16];
extern f32 D_0044ABA0[16][4];
extern f32 D_0044AB20[16];
extern f32 D_0044AB60[16];
extern f32 D_0044ACA0[16][4];

extern s32 D_0044ADA0[16];

#define SET_PAIR(obj, index)                   \
    (obj)->unk_088[0] = D_0044AAA0[index];     \
    (obj)->unk_088[1] = D_0044AAE0[index]

#define SCALE_AND_SET_PAIR(obj, index)         \
    (obj)->unk_048[0] *= D_0044ABA0[index][0]; \
    (obj)->unk_048[1] *= D_0044ABA0[index][1]; \
    (obj)->unk_048[2] *= D_0044ABA0[index][2]; \
    (obj)->unk_048[3] *= D_0044ABA0[index][3]; \
    SET_PAIR(obj, index)

void func_001A6690(UnkObject *obj) {
    s32 i;

    /* Copied as integers: a float copy compiles to lwc1/swc1. */
    for (i = 0; i < 16; i++) {
        ((s32 *)obj->unk_088)[i] = D_0044ADA0[i];
    }
    obj->unk_110 = 5;
}

void func_001A6700(UnkObject *obj) {
    obj->unk_024 = D_00427980;
}

void func_001A6710(UnkObject *obj) {
    SCALE_AND_SET_PAIR(obj, 13);
}

void func_001A6780(UnkObject *obj) {
    SCALE_AND_SET_PAIR(obj, 12);
}

void func_001A67F0(UnkObject *obj) {
    SCALE_AND_SET_PAIR(obj, 11);
}

void func_001A6860(UnkObject *obj) {
    SCALE_AND_SET_PAIR(obj, 10);
}

void func_001A68D0(UnkObject *obj) {
    SET_PAIR(obj, 9);
}

void func_001A68F0(UnkObject *obj) {
    SET_PAIR(obj, 8);
}

void func_001A6910(UnkObject *obj) {
    SET_PAIR(obj, 7);
}

void func_001A6930(UnkObject *obj) {
    SET_PAIR(obj, 6);
}

void func_001A6950(UnkObject *obj) {
    obj->unk_0F0 = 0x54000;
    obj->unk_024 = D_00428158;
}

void func_001A6970(UnkObject *obj) {
    obj->unk_0F0 = 0x50000;
}

/* Copies the second set of tables over the first. */
void func_001A6980(void) {
    memcpy(D_0044AAA0, D_0044AB20, sizeof(D_0044AAA0));
    memcpy(D_0044AAE0, D_0044AB60, sizeof(D_0044AAE0));
    memcpy(D_0044ABA0, D_0044ACA0, sizeof(D_0044ABA0));
}

/* Copies the first set of tables over the second. */
void func_001A69E0(void) {
    memcpy(D_0044AB20, D_0044AAA0, sizeof(D_0044AB20));
    memcpy(D_0044AB60, D_0044AAE0, sizeof(D_0044AB60));
    memcpy(D_0044ACA0, D_0044ABA0, sizeof(D_0044ACA0));
}
