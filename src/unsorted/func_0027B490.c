#include "m2c_prelude.h"

#include "progress_menu_task.h"
#include "field.h"

typedef struct { u8 bytes[0x64]; } FileRequestSlot;

extern s32 func_00271500(void);
extern void func_00271570(s32);
extern void func_00271650(s32);
extern void func_00289640(s32);
extern u8 *func_002C8520(u8 *, s32, const void *);
extern s32 dispatch_registered_resource_format(u8 *);
extern void release_file_request(FileRequestSlot *, s32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, char);
extern void func_0027B030(MenuTask *);
extern void func_0027B240(MenuTask *);

extern u8 *volatile D_004283A8;
extern f32 D_004960D4[];

#define FIELD(base, type, offset) M2C_FIELD(base, type *, offset)

void func_0027B490(u8 *task_bytes)
{
    s32 *timer = (s32 *)(task_bytes + 0x30);
    s32 index;
    s32 offset;
    u8 *slot;
    if (FIELD(FIELD(D_004283A8, u8 *, 0xC), s16, 4) != 3)
        return;
    index = 0;
    offset = 0;
    do {
        slot = D_004283A8 + offset;
        FIELD(slot, u8 *, 0x10) = FIELD(FIELD(slot, FileRequestSlot *, 0), u8 *, 0x40);
        FIELD(FIELD(D_004283A8 + offset, FileRequestSlot *, 0), u8 *, 0x40) = 0;
        release_file_request(FIELD(D_004283A8 + offset, FileRequestSlot *, 0), 0);
        FIELD(D_004283A8 + offset, FileRequestSlot *, 0) = 0;
        dispatch_registered_resource_format(FIELD(FIELD(D_004283A8 + offset, u8 *, 0x10), u8 *, 0x50));
        func_00271650(FIELD(D_004283A8 + offset, s32, 0x10));
        index += 1;
        offset += 4;
    } while (index < 4);
    slot = D_004283A8;
    FIELD(slot, u8 *, 0x28) = FIELD(FIELD(slot, u8 *, 0x10), u8 *, 0x50);
    slot = D_004283A8;
    FIELD(slot, u8 *, 0x2C) = FIELD(FIELD(slot, u8 *, 0x14), u8 *, 0x50);
    slot = D_004283A8;
    FIELD(slot, u8 *, 0x30) = FIELD(FIELD(slot, u8 *, 0x18), u8 *, 0x50);
    slot = D_004283A8;
    FIELD(slot, u8 *, 0x34) = FIELD(FIELD(slot, u8 *, 0x1C), u8 *, 0x50);
    slot = func_002C8520(FIELD(D_004283A8, u8 *, 0x34), 0x3010, 0);
    FIELD(D_004283A8, u8 *, 0x24) = slot;
    FIELD(FIELD(D_004283A8, u8 *, 0x24), s16, 0x3A) = 3;
    if (func_00271500() != 0) {
        MenuStep step = func_0027B030;
        *timer = 0;
        ((MenuTask *)task_bytes)->step.menu = (step == 0) ? (0) : (step);
        set_audio_route_gain(1, D_004960D4[0]);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, 0x210C3u, 0);
    } else {
        func_00271570(1);
        func_00289640(0);
        ((MenuTask *)task_bytes)->step.menu = (func_0027B240 == 0) ? (0) : (func_0027B240);
    }
}
