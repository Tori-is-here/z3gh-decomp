#include "m2c_prelude.h"
void func_0021B0B0(s32);
void cleanup_audio_routes(s32);
#include <stdint.h>
#include "tcb_scheduler.h"
#include "character_audio_resource_request.h"

extern s32 D_004082E8[];
extern u8 *D_00428160;
extern char D_004219E8[];
extern void func_0021A7F0();

void func_0021BB00(void)
{
    s32 index;
    u8 *record;
    u8 *base;
    s32 route;
    s32 j;
    u8 *start;
    s16 selected;
    u8 *tcb;
    index = 2;
    base = D_00428160;
    start = base + 0x5c4;
    record = start + 0x40;
    do {
        route = *((s32 *)(record + 8));
        if (route >= 0 && route < 5)
            cleanup_audio_routes(route);
        route = *((s32 *)(record + 8));
        if (route != 0 && route != 1)
            *((s32 *)(record + 8)) = -1;
        *((s32 *)(record + 0xc)) = 0;
        *((s32 *)(record + 0x10)) = 0;
        *((s16 *)(record + 0x14)) = -1;
        *((s16 *)(record + 0x16)) = -1;
        *((s32 *)(record + 0x18)) = 0xbf800000;
        index++;
        record += 0x20;
    } while (index < 5);
    start += 0x40;
    j = 2;
    do {
        route = *((s32 *)(start + 0x1c));
        if (((void *)route) != 0) {
            retire_tcb_record((tcb_record *)route);
            *((s32 *)(start + 0x1c)) = 0;
        }
        j++;
        start += 0x20;
    } while (j < 5);
    selected = *((s16 *)(base + 0x7e6));
    if (selected < 0) {
        base = D_00428160;
        route = *((s32 *)(base + 0x684));
        if (route > -1) {
            CharacterAudioFadeTaskContext *task;
            record = base + (route << 5);
            start = record + 0x5c4;
            if (((CharacterAudioResourceRequestRecord *)start)->unknown_1c != 0u) {
                task = (CharacterAudioFadeTaskContext *)((CharacterAudioResourceRequestRecord *)start)
                           ->unknown_1c;
            } else {
                task = (CharacterAudioFadeTaskContext *)register_tcb((uintptr_t)func_0021A7F0, 0u, 0x4080u,
                                                                     0x20u, 0x800002u, D_004219E8);
            }
            task->request_record_30 = (CharacterAudioResourceRequestRecord *)start;
            tcb = (u8 *)task;
            *((f32 *)(tcb + 0x34)) = *((f32 *)start);
            *((s32 *)(tcb + 0x38)) = 0;
            *((s32 *)(tcb + 0x3c)) = 0;
            *((s32 *)(tcb + 0x40)) = 0x42f00000;
            *((u8 **)(start + 0x1c)) = tcb;
            *((s32 *)(base + 0x684)) = -1;
        }
    } else {
        func_0021B0B0(*((s32 *)(D_004082E8[0] + selected * 4)));
    }
}
