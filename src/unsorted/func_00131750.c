#include "common.h"

struct RenderParams {
    s8 interlace;
    s8 frame_format;
    s8 depth_format;
    s8 has_nominal_size;
    s16 width;
    s16 height;
    s16 nominal_width;
    s16 nominal_height;
    s32 frame_page;
    s32 depth_page;
};

extern struct RenderParams D_00436870;
extern s32 D_0042805C;
extern s8 D_00428078, D_00428084, D_004280CC, D_004280D0;
extern s8 D_004280DC, D_004280E0, D_00428128;
extern f32 D_0042808C, D_00428090, D_004280AC, D_004280B0;
extern f32 D_004280B4, D_004280B8, D_004280E8;
extern u32 D_00428094, D_00428098, D_004280E4, D_004280EC;
extern u32 D_004280F0, D_004280F8, D_0042810C, D_00428114;
extern s32 D_004280F4, D_00428110;

void func_00131750(struct RenderParams *p)
{
    s32 use_default;
    f32 height;
    f32 aspect_height;
    if (p != 0) {
        use_default = 0;
        p->interlace = 0;
    } else {
        use_default = 1;
        p = &D_00436870;
    }
    D_00428128 = (s8)use_default;
    D_00428078 = p->interlace;
    D_00428084 = p->has_nominal_size;
    D_0042808C = (f32)p->width;
    D_00428090 = (f32)p->height;
    D_00428094 = (u32)D_0042808C;
    if (D_00428078 != 0) {
        height = D_00428090 / 2.0f;
    } else {
        height = D_00428090;
    }
    D_00428098 = (u32)height;
    if (p->has_nominal_size != 0) {
        D_004280AC = (f32)p->nominal_width;
        D_004280B0 = (f32)p->nominal_height;
    } else {
        D_004280AC = (f32)p->width;
        D_004280B0 = (f32)p->height;
    }

    D_004280F4 = p->frame_page;
    D_004280F8 = (u32)D_004280F4 << 13;
    D_004280CC = p->frame_format;
    D_004280EC = D_00428094 * D_00428098;
    D_004280F0 = D_004280EC;
    switch (D_004280CC) {
    case 0:
    case 1:
        D_004280D0 = 4;
        D_004280F0 <<= 2;
        break;
    case 2:
    case 10:
        D_004280D0 = 2;
        D_004280F0 <<= 1;
        break;
    }

    D_00428110 = p->depth_page;
    D_00428114 = (u32)D_00428110 << 13;
    D_004280DC = p->depth_format;
    D_0042810C = D_00428094 * D_00428098;
    switch (D_004280DC) {
    case 0:
        D_004280E0 = 4;
        D_004280E4 = 0xFFFFFFFFu;
        D_004280E8 = 16770000.0f;
        D_0042810C <<= 2;
        break;
    case 1:
        D_004280E0 = 4;
        D_004280E4 = 0x00FFFFFFu;
        D_004280E8 = 16770000.0f;
        D_0042810C <<= 2;
        break;
    case 2:
    case 10:
        D_004280E0 = 2;
        D_004280E4 = 0x0000FFFFu;
        D_004280E8 = 65500.0f;
        D_0042810C <<= 1;
        break;
    }

    if (use_default != 0) {
        if (D_0042805C & 1) {
            aspect_height = (3.0f * D_004280AC) / 4.0f;
            D_004280B4 = (3.0f * D_0042808C) / (4.0f * D_004280AC);
        } else {
            aspect_height = (3.0f * D_004280AC) / 4.0f;
            D_004280B4 = D_0042808C / D_004280AC;
        }
        if (D_00428078 == 0) {
            D_004280B8 = (f32)D_00428098 / aspect_height;
        } else {
            D_004280B8 = (2.0f * (f32)D_00428098) / aspect_height;
        }
    } else if (p->has_nominal_size != 0) {
        D_004280B4 = D_0042808C / D_004280AC;
        D_004280B8 = D_00428090 / D_004280B0;
    } else {
        D_004280B4 = 1.0f;
        D_004280B8 = 1.0f;
    }
}
