#include "common.h"

typedef struct Packet {
    u8 pad_00[0x58];
    s32 unknown_58;
    u8 pad_5C[0x24];
} Packet;

typedef struct Slot {
    Packet *packets;
    u8 pad_04[0x18];
} Slot;

extern Slot D_00430610[][4];

void func_0010AB58(void *, void *);

Packet *func_00116BF8(s32 arg0, s32 arg1)
{
    Packet *packets = D_00430610[arg0][arg1].packets;
    s32 index;

    func_0010AB58(packets, (u8 *)packets + 0xFF);
    index = packets[0].unknown_58 < packets[1].unknown_58;
    return &packets[index];
}
