#include "m2c_prelude.h"

/* Draws the current frame of a movie over the whole screen with the given brightness. */
typedef struct Vector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vector;

typedef union Color {
    f32 v[4];

    struct {
        f32 x, y, z, w;
    } position;

    struct {
        f32 r, g, b, a;
    } color;
} __attribute__((aligned(16))) Color;

typedef struct Movie {
    u8 unknown_00[0xC];
    s32 slot;
} Movie;

typedef struct Slot {
    s32 width;
    s32 height;
    u8 unknown_08[8];
    u64 texture;
    u8 unknown_18[0xF8];
} Slot;

extern f32 D_004280AC;
extern f32 D_004280B0;
extern Slot D_004360C8[];
extern s32 func_00143F40(s32);
extern void func_00137930(u32, void *, s32, u64, u64);
extern void func_00138010(void *, void *);
extern void func_00138990(void);

void FUN_002e7400(void *data, f32 intensity)
{
    Movie *movie = data;
    Vector position = {0.0f, 0.0f, 0.0f, 1.0f};
    Vector coordinates = {0.0f, 0.0f, 1.0f, 1.0f};
    Color color = {{intensity, intensity, intensity, 1.0f}};
    s32 status;

    status = func_00143F40(movie->slot);
    switch (status) {
    case -1:
    case 0:
        return;
    }
    switch (status) {
    case 1:
        break;
    case 2:
        break;
    }
    func_00137930(0x40000620, &color, -1, 0x44, D_004360C8[movie->slot].texture);
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    position.w = 1.0f;
    coordinates.x = 0.0f;
    coordinates.y = 0.0f;
    coordinates.z = 1.0f;
    coordinates.w = 1.0f;
    func_00138010(&position, &coordinates);
    position.x = D_004280AC;
    position.y = D_004280B0;
    coordinates.x = D_004360C8[movie->slot].width;
    coordinates.y = D_004360C8[movie->slot].height;
    func_00138010(&position, &coordinates);
    func_00138990();
}
