#include "common.h"

typedef struct Object {
    u8 pad_000[4];
    s32 width;
    s32 height;
    u8 pad_00C[0x3C];
    s32 progressive;
    s32 chroma;
    s32 width_high;
    s32 height_high;
    u8 pad_058[0xC0];
    s32 structure;
    u8 pad_11C[0x1A8];
    u32 full_width;
    u32 full_height;
    u32 blocks_wide;
    u32 blocks_high;
    u8 pad_2D4[0x13C];
    s32 luma_width;
    s32 luma_height;
    s32 chroma_width;
    s32 chroma_height;
} Object;

void func_00177498(Object *arg0)
{
    s32 width;
    s32 height;
    s32 chroma_width;
    s32 chroma_height;
    s32 chroma;

    arg0->full_width = (arg0->width_high << 12) | arg0->width;
    arg0->full_height = (arg0->height_high << 12) | arg0->height;
    arg0->blocks_wide = (arg0->full_width + 15) >> 4;
    if (arg0->progressive == 1)
        arg0->blocks_high = (arg0->full_height + 15) >> 4;
    else if (arg0->structure == 3)
        arg0->blocks_high = ((arg0->full_height + 31) >> 5) * 2;
    else
        arg0->blocks_high = (arg0->full_height + 31) >> 5;
    width = arg0->blocks_wide * 16;
    height = arg0->blocks_high * 16;
    arg0->luma_width = width;
    arg0->luma_height = height;
    arg0->chroma_width = arg0->chroma == 3 ? width : width >> 1;
    arg0->chroma_height = arg0->chroma == 1 ? height >> 1 : height;
}
