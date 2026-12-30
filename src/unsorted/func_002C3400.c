#include "m2c_prelude.h"
void func_00145040(s32, s32, s32, s32);
void func_00145200(s32, s32, f32);
void func_002BD7D0(u64, u8);
void func_00300440(void *, s32);
void begin_fade_increment_with_callbacks(s32, void (*)(), s32);
extern u8 *g_mode_reset_word_004284DC;
extern u16 D_0058664E[];
extern s8 D_0046A5B1[];
extern s8 D_0046A5D6[];
extern f32 D_004960D0[];
extern void func_002C1850();
extern void func_002C33A0();
typedef struct {
 u8 pad;
 u8 a,b,c,d,e,f,g,h,i;
 u16 j,k,l,m,n,o,p;
 u8 trailing[16];
} Packet;
void func_002C3400(u8 *arg0)
{
    struct {
        s8 pad;
        s8 a;
        s8 zero;
        s8 b[8];
        s16 extra[14];
    } packet;
    void (*callback)();
    u64 flags;
    u16 temp;
    if (*D_0046A5B1 == 6) {
        if (*((s32 *)(g_mode_reset_word_004284DC + 0x280)) == 0) {
            return;
        }
    }
    temp = *((u16 *)(((u8 *)D_0058664E) + *D_0046A5D6 * 0xB8));
    if (temp & 1) {
        flags = 0x200;
        if (*((s32 *)(g_mode_reset_word_004284DC + 0x280))) {
            flags |= ((u64)0x200000) << 32;
        } else {
            flags |= ((u64)0x100000) << 32;
        }
        func_002BD7D0(flags, 1 << *D_0046A5D6 & 0xFF);
        return;
    }
    if (temp & 0x5000) {
        func_00145200(0, 0, *D_004960D0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 5, 0);
        }
        begin_fade_increment_with_callbacks(10, func_002C1850, 0);
        *((void **)(arg0 + 0x1C)) = 0;
        return;
    }
    if (temp & 8 || *((s32 *)(g_mode_reset_word_004284DC + 0x400)) > 0) {
        *((s32 *)(g_mode_reset_word_004284DC + 0x400)) = 0;
        func_00145200(0, 0, *D_004960D0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 0, 0);
        }
        {
            u8 *work = g_mode_reset_word_004284DC;
            s16 *extra = packet.extra;
            packet.a = *((s32 *)(work + 0x288));
            packet.zero = 0;
            packet.b[0] = *((s32 *)(work + 0x298));
            packet.b[1] = *((s32 *)(work + 0x29C));
            packet.b[2] = *((s32 *)(work + 0x2A0));
            packet.b[3] = *((s32 *)(work + 0x2A4));
            packet.b[4] = *((s32 *)(work + 0x2A8));
            packet.b[5] = *((s32 *)(work + 0x2AC));
            packet.b[6] = *((s32 *)(work + 0x2B0));
            packet.b[7] = *((s32 *)(work + 0x2B4));
            extra[0] = *((s32 *)(work + 0x2DC));
            extra[1] = *((s32 *)(work + 0x2E0));
            extra[2] = *((s32 *)(work + 0x2E4));
            extra[3] = *((s32 *)(work + 0x2E8));
            extra[4] = *((s32 *)(work + 0x2EC));
            extra[5] = *((s32 *)(work + 0x2F0));
            extra[6] = *((s32 *)(work + 0x2F4));
        }
        func_00300440(&packet, 0xC000);
        callback = func_002C33A0;
        if (callback == 0) {
            callback = 0;
        } else {
            callback = func_002C33A0;
        }
        *((void (**)())(arg0 + 0x1C)) = callback;
    }
}
