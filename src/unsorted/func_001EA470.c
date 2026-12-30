#include "m2c_prelude.h"
typedef struct { s32 command; f32 time; } RecentEvent;
typedef struct {
    u8 reserved00[0x20]; s32 channel;
    u8 reserved24[0x18]; f32 scale;
    u32 flags; RecentEvent entries[16]; s32 head,tail;
} EventRing;
extern u8 *D_00428160;
extern s32 func_001454D0(s32 *,f32,f32,f32);
void func_001EA470(s32 mode, s32 command, u32 mask, s32 *packet, f32 delay, f32 volume)
{
    s32 offset;
    u8 *scene = D_00428160;
    s32 local[4];
    EventRing *ring;
    if (mode < 0 || mode >= 4)
        return;
    offset = mode * 0xcc;
    ring = (EventRing *)(scene + offset + 0x290);
    if (command < 0)
        return;
    volume *= *((f32 *)(((u8 *)ring) + 0x3c));
    if (volume <= 0.0f)
        return;
    if (ring->flags & mask)
        return;
    if (!(delay <= 0.0f)) {
        RecentEvent *found;
        s32 head = ring->head;
        s32 tail = ring->tail;
        if (head == tail) {
            found = 0;
        } else {
            s32 i = (tail + 15) % 16;
            for (;;) {
                RecentEvent *entry = &ring->entries[i];
                if (entry->command == command) {
                    found = entry;
                    break;
                }
                i = (i + 15) % 16;
                if (head == i) {
                    found = 0;
                    break;
                }
            }
        }
        if (found && !(found->time + delay <= *((f32 *)(scene + 0x8948))))
            return;
    }
    if (!packet)
        packet = local;
    packet[0] = ring->channel;
    packet[1] = *((s32 *)(scene + 0x5c0));
    packet[3] = command;
    packet[2] = 0;
    func_001454D0(packet, volume, 0.0f, 0.0f);
    ++(*((u32 *)(scene + 0x5c0)));
    if (*((u32 *)(scene + 0x5c0)) >= 0x12100000u)
        *((u32 *)(scene + 0x5c0)) = 0x12000000u;
    {
        u8 *current = D_00428160;
        RecentEvent *entry;
        EventRing *ring_after = (EventRing *)(current + offset + 0x290);
        entry = &ring_after->entries[ring_after->tail];
        entry->command = command;
        entry->time = *((f32 *)(current + 0x8948));
        ring_after->tail = (ring_after->tail + 1) % 16;
        if (ring_after->head == ring_after->tail)
            ring_after->head = (ring_after->head + 1) % 16;
    }
}
