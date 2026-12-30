#include "m2c_prelude.h"

extern u8 D_004131F0[], D_00413250[], D_00413310[], D_00413440[];
extern u8 D_00413480[], D_00413540[], D_00413730[], D_00413770[];
extern u8 D_004137E0[], D_00413850[], D_004139E0[], D_00413A20[];
extern u8 D_00413A90[], D_00413C20[], D_00413C60[], D_00413D60[];
extern u8 D_00413DE0[], D_00413E60[], D_00413EB0[];
extern u32 D_0042795C, D_0042805C;
extern s8 D_00428078, D_00428084, D_00428128;
extern s8 D_004280CC, D_004280DC;
extern u32 D_00428094, D_00428098, D_004280EC, D_00428110, D_00428114;
extern s32 D_00428118, D_0042811C;
extern f32 D_0042808C, D_00428090, D_004280AC, D_004280B0;
extern f32 D_004280BC, D_004280C0, D_004280C4, D_004280C8;
extern f32 D_00428120, D_00428124;
extern f32 D_004346E8[], D_004346EC[], D_00434700[], D_00434704[];

typedef union { u128 align; f32 row[4][4]; } DisplayVuMatrix;

/* GS writes go through the uncached alias of each resident packet. */
#define PACKET(address) ((u8 *)((u32)(address) | 0x20000000U))
#define WRITE32(off, value) (*(u32 *)(packet + (off)) = (u32)(value))
#define WRITE16(off, value) (*(u16 *)(packet + (off)) = (u16)(value))
#define ROW_WIDTH (D_00428094 >> 6)
#define PSM ((u32)(s32)D_004280CC)
#define CLUT ((u32)(s32)D_004280DC)
#define FRAME_WORD ((ROW_WIDTH << 16) | (PSM << 24))
#define FRAME_WITH_BASE(address) ((PSM << 24) | ((address) | (ROW_WIDTH << 16)))
#define TEX_CLUT ((CLUT << 24) | D_00428110)
#define TEX_WORD(address) ((PSM << 20) | ((address) | (ROW_WIDTH << 14)) | 0xA8000000U)
#define SPRITE(off, dx, dy) do { \
    WRITE32((off) + 0x20, left + (dx)); \
    WRITE32((off) + 0x24, top + (dy)); \
    WRITE32((off) + 0x30, width); \
    WRITE32((off) + 0x34, height); \
    WRITE32((off) + 0x50, right + (dx)); \
    WRITE32((off) + 0x54, bottom + (dy)); \
} while (0)
#define TEXTURE_HEADER(addr) do { \
    WRITE32(0, FRAME_WORD); \
    WRITE32(4, FRAME_WITH_BASE(addr)); \
    WRITE32(0x20, D_00428094); \
    WRITE32(0x24, D_00428098); \
} while (0)

void func_00148930(void)
{
    u8 *packet;
    u32 left, top, right, bottom, width, height;
    u32 strip_word_count;
    DisplayVuMatrix parameters;
    DisplayVuMatrix *matrix;

    left = 16;
    top = D_00428078 != 0 ? 8 : 16;
    if (D_00428084 != 0) {
        D_00428120 = ((f32)left * D_0042808C) / D_004280AC;
        D_00428124 = ((f32)top * D_00428090) / D_004280B0;
    } else {
        D_00428120 = (f32)left;
        D_00428124 = (f32)top;
    }
    if ((D_00428128 != 0) && (D_0042805C & 2)) {
        D_00428120 *= 0.75f;
        {
            u32 scaled_width = D_00428094 * 6;
            D_00428118 = (s32)(0x8000U - scaled_width);
        }
        D_0042811C = (s32)(0x8000U - D_00428098 * 8);
        D_004280BC = (4.0f * D_004280AC) / 3.0f;
        D_004280C0 = D_004280B0;
        D_004280C4 = -0.5f * (D_004280BC - D_004280AC);
        D_004280C8 = -0.5f * (D_004280C0 - D_004280B0);
    } else {
        D_00428118 = (s32)(0x8000U - D_00428094 * 8);
        D_0042811C = (s32)(0x8000U - D_00428098 * 8);
        D_004280BC = D_004280AC;
        D_004280C0 = D_004280B0;
        D_004280C4 = 0.0f;
        D_004280C8 = 0.0f;
    }

    parameters.row[0][0] = D_00428120;
    parameters.row[0][1] = D_00428124;
    parameters.row[0][2] = D_00434700[0];
    parameters.row[0][3] = D_004346E8[0];
    parameters.row[1][0] = (f32)D_00428118;
    parameters.row[1][1] = (f32)D_0042811C;
    parameters.row[1][2] = D_00434704[0];
    parameters.row[1][3] = D_004346EC[0];
    matrix = &parameters;
    /* VU0 macro code */
    asm {
        lqc2 vf20, 0(matrix)
        lqc2 vf21, 0x10(matrix)
    }

    left = (0x800U - (D_00428094 >> 1)) << 4;
    right = (((D_00428094 >> 1) + 0x7FF) << 4) | 0xA;
    top = (0x800U - (D_00428098 >> 1)) << 4;
    bottom = (((D_00428098 >> 1) + 0x7FF) << 4) | 0xA;
    width = D_00428094 << 4;
    height = D_00428098 << 4;

    packet = PACKET(D_004131F0);
    WRITE32(0, FRAME_WORD);
    WRITE32(4, PSM << 24);

    packet = PACKET(D_00413250);
    TEXTURE_HEADER(D_00428114 >> 8);
    WRITE32(0x40, TEX_CLUT);
    WRITE32(0x80, TEX_WORD(D_00428114 >> 8));
    packet = PACKET(D_00413310);
    SPRITE(0x00, 0, 0);
    SPRITE(0x60, 0, -0x10);
    SPRITE(0xC0, 0, 0x10);

    packet = PACKET(D_00413440);
    WRITE32(0x10, TEX_CLUT);
    packet = PACKET(D_00413480);
    TEXTURE_HEADER(D_00428114 >> 8);
    WRITE32(0x40, TEX_CLUT);
    WRITE32(0x80, TEX_WORD(D_00428114 >> 8));
    packet = PACKET(D_00413540);
    SPRITE(0x000, 0, 0);
    SPRITE(0x060, -0x10, 0);
    SPRITE(0x0C0, 0x10, 0);
    SPRITE(0x120, 0, -0x10);
    SPRITE(0x180, 0, -0x18);

    packet = PACKET(D_00413730);
    WRITE32(0x10, TEX_CLUT);
    packet = PACKET(D_00413770);
    TEXTURE_HEADER(D_0042795C);
    packet = PACKET(D_004137E0);
    WRITE32(0, TEX_CLUT);
    WRITE32(0x30, TEX_WORD(D_0042795C));
    packet = PACKET(D_00413850);
    SPRITE(0x00, -0x10, 0);
    SPRITE(0x60, 0x10, 0);
    if (D_00428078 != 0) {
        SPRITE(0xC0, -0x20, 0);
        SPRITE(0x120, 0x20, 0);
    } else {
        SPRITE(0xC0, 0, -0x10);
        SPRITE(0x120, 0, 0x10);
    }

    packet = PACKET(D_004139E0);
    WRITE32(0x10, TEX_CLUT);
    packet = PACKET(D_00413A20);
    WRITE32(0, TEX_CLUT);
    WRITE32(0x30, TEX_WORD(D_0042795C));
    packet = PACKET(D_00413A90);
    SPRITE(0x00, -0x20, 0);
    SPRITE(0x60, 0x20, 0);
    if (D_00428078 != 0) {
        SPRITE(0xC0, -0x40, 0);
        SPRITE(0x120, 0x40, 0);
    } else {
        SPRITE(0xC0, 0, -0x20);
        SPRITE(0x120, 0, 0x20);
    }

    packet = PACKET(D_00413C20);
    WRITE32(0x10, TEX_CLUT);
    packet = PACKET(D_00413C60);
    WRITE32(0, FRAME_WITH_BASE(D_00428114 >> 8));
    WRITE32(0x20, TEX_CLUT);
    WRITE16(0x70, left);
    WRITE16(0x72, top);
    WRITE16(0x90, right);
    WRITE16(0x92, bottom);
    WRITE16(0xA2, ROW_WIDTH | (PSM << 8));
    WRITE32(0xC0, TEX_CLUT);
    packet = PACKET(D_00413D60);
    WRITE32(0x20, TEX_CLUT);
    WRITE16(0x40, left);
    WRITE16(0x42, top);
    WRITE16(0x50, right);
    WRITE16(0x52, bottom);
    packet = PACKET(D_00413DE0);
    WRITE16(0x30, left);
    WRITE16(0x32, top);
    WRITE16(0x40, right);
    WRITE16(0x42, bottom);
    WRITE32(0x50, TEX_CLUT);
    packet = PACKET(D_00413E60);
    WRITE16(0x30, left);
    WRITE16(0x32, top);
    WRITE16(0x40, right);
    WRITE16(0x42, bottom);

    strip_word_count = D_004280EC * 3;
    packet = PACKET(D_00413EB0);
    WRITE16(2, strip_word_count + 0x36);
    WRITE16(4, (strip_word_count + 0x36) >> 16);
    WRITE16(0x12, (u32)D_0042808C);
    WRITE16(0x16, (u32)D_00428090);
    WRITE16(0x22, strip_word_count);
    WRITE16(0x24, strip_word_count >> 16);
}
