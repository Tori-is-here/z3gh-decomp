#include "common.h"

typedef struct Ring {
    u8 *data;
    u8 *tags;
    s32 count;
    s32 start;
    s32 used;
    s32 bytes;
    u8 pad_18[0x28];
    s32 sema;
    s32 active;
} Ring;

s32 WaitSema(s32);
s32 SignalSema(s32);
void setD4_CHCR(u32);
s32 func_00199330(Ring *, u32);
void func_00199450(void *, void *, s32, s32);

static inline void add(Ring *ring, s32 index, s32 id)
{
    func_00199450(ring->tags + index * 16, ring->data + index * 2048, id, 128);
}

s32 func_001997F0(Ring *ring)
{
    u32 control;
    s32 i;
    s32 end;
    s32 done;
    s32 blocks;
    s32 last;
    s32 start;
    s32 used;
    s32 total;
    s32 next;
    s32 flag = 0;
    WaitSema(ring->sema);
    if (ring->active == 0) {
        SignalSema(ring->sema);
        return 0;
    }
    setD4_CHCR(5);
    control = *(volatile u32 *)0x1000B400;
    done = (func_00199330(ring, *(volatile u32 *)0x1000B410) + ring->count - ring->start) % ring->count;
    start = (ring->start + done) % ring->count;
    used = ring->used - done;
    ring->used = used;
    ring->start = start;
    total = ring->start + ring->used;
    next = total % ring->count;
    blocks = ring->bytes / 2048;
    ring->bytes -= blocks * 2048;
    if (blocks > 0) {
        last = (total + ring->count - 1) % ring->count;
        func_00199450(ring->tags + last * 16, ring->data + last * 2048, 3, 128);
        flag = 1;
    }
    end = next;
    for (i = 0; i < blocks; i++) {
        add(ring, end, i == blocks - 1 ? 0 : 3);
        end = (end + 1) % ring->count;
    }
    ring->used += blocks;
    if (ring->used != 0) {
        if (flag)
            control = (control & 0x0FFFFFFF) | 0x30000000;
        setD4_CHCR(control | 0x100);
    }
    SignalSema(ring->sema);
    return 1;
}
