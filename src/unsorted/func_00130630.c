#include "m2c_prelude.h"

typedef struct Rect {
    f32 x, y, width, height;
} Rect;

typedef struct Framebuffer {
    u16 page : 9;
    u16 rest : 7;
} Framebuffer;

typedef struct Packet {
    u16 page;
    u8 unknown_02;
    s8 format;
    u8 unknown_04[3];
    s8 buffer_format;
    u8 unknown_08[8];
    u16 x, y;
    u8 unknown_14[12];
    s32 width, height;
} Packet;

extern s32 D_00428094, D_00428098;
extern u32 D_00428114;
extern s32 D_00428030, D_004280F4;
extern s8 D_004280CC, D_004280D0, D_004280DC, D_004280E0, D_00428128, D_00428088;
extern Framebuffer D_00436710[], D_004365A0[];
extern u8 D_004131A0[], D_004131D0[], D_004131F0[];
extern void func_001305F0(void);
extern void func_00130990(void);
extern void wait_for_dma_queue_idle(s32);
extern s32 wait_or_read_vif1_gif_busy_flags(s32, s32);
extern s32 enqueue_dma_transfer(u32, u32, u32, u32, void *, u32, u32, u32);

void func_00130630(u32 image, s32 size, Rect *area, s32 finish)
{
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    Packet *packet;

    if (area != NULL) {
        x = (s32)area->x;
        y = (s32)area->y;
        width = (s32)area->width;
        height = (s32)area->height;
    } else {
        x = 0;
        y = 0;
        width = D_00428094;
        height = D_00428098;
    }
    func_001305F0();
    enqueue_dma_transfer(0, 1, 1, 1, D_004131A0, 0, 0, 0);
    wait_for_dma_queue_idle(0);
    wait_or_read_vif1_gif_busy_flags(0, 0);
    while (!(*(volatile u64 *)0x12001000 & 2)) {
    }
    *(volatile u64 *)0x12001000 &= 0xFFFFFFFFFFFFFFFD;
    packet = (Packet *)((u32)D_004131F0 | 0x20000000);
    packet = (Packet *)((u32)D_004131F0 | 0x20000000);
    if (size == 2) {
        packet->page = D_00428114 >> 8;
        packet->format = (D_004280DC & 0x3E) | 0x30;
        packet->buffer_format = (D_004280DC & 0x3E) | 0x30;
        size = D_004280E0 * (width * height);
    } else {
        packet->format = D_004280CC & 0xE;
        packet->buffer_format = D_004280CC & 0xE;
        if (D_00428128 != 0 && D_00428088 == 1) {
            if (D_00428030 ^ size) {
                packet->page = (D_00436710[0].page & 0x1FF) << 5;
            } else {
                packet->page = (D_004365A0[0].page & 0x1FF) << 5;
            }
        } else {
            packet->page = D_004280F4 << 5;
        }
        size = D_004280D0 * (width * height);
    }
    packet->x = x;
    packet->y = y;
    packet->width = width;
    packet->height = height;
    enqueue_dma_transfer(0, 1, 1, 1, D_004131D0, 0, 0, 0);
    wait_for_dma_queue_idle(0);
    wait_or_read_vif1_gif_busy_flags(0, 0);
    *(volatile u32 *)0x10003C00 |= 0x800000;
    *(volatile u64 *)0x12001040 = 1;
    asm { sync }
    size = (size + 15) >> 4;
    image &= 0x0FFFFFFF;
    while (size > 0xF000) {
        enqueue_dma_transfer(0, 1, 0, 0, NULL, image, 0xF000, 0);
        image += 0xF0000;
        size -= 0xF000;
    }
    enqueue_dma_transfer(0, 1, 0, 0, NULL, image, size, 0);
    if (finish) {
        func_00130990();
    }
}
