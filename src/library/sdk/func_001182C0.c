#include "common.h"

typedef struct Packet {
    s32 first_size;
    s32 second_size;
    u8 *first;
    u8 *second;
    u8 first_data[64];
    u8 second_data[64];
} Packet;

extern s32 D_003A47E0;

void func_001180B0(s32 *);

void func_001182C0(void *arg0)
{
    Packet *packet = (Packet *)((u32)arg0 | 0x20000000);
    s32 i;

    if (packet->first_size > 0) {
        u8 *target = packet->first;
        u8 *uncached = (u8 *)((u32)target | 0x20000000);
        for (i = 0; i < packet->first_size; i++) {
            target[i] = uncached[i] = packet->first_data[i];
        }
    }
    if (packet->second_size > 0) {
        u8 *target = packet->second;
        u8 *uncached = (u8 *)((u32)target | 0x20000000);
        for (i = 0; i < packet->second_size; i++) {
            target[i] = uncached[i] = packet->second_data[i];
        }
    }
    func_001180B0(&D_003A47E0);
}
