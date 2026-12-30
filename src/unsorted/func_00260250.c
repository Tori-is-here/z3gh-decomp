#include "m2c_prelude.h"

M2C_UNK func_0020FD20();
void * func_00217720(s16, s32);
M2C_UNK memcpy_001256A0();
extern void func_00214A10();
extern void func_00212580();
extern void func_00213BA0();

typedef struct { u8 pad0[0x1350]; s32 index; } TrackOwner; typedef struct { s32 handle; s32 pad4; TrackOwner *owner; u8 padC[0x14]; f32 time; } TrackRequest; typedef struct { s32 pad0[2]; void *update; void *finish; u8 pad10[8]; f32 time; s32 pad1C; u8 data[0x58]; } TrackEntry;
void func_00260250(void *arg0)
{
    TrackRequest *request = arg0;
    s32 id = request->owner->index;
    TrackEntry *entry;
    func_0020FD20(request->handle);
    entry = func_00217720(id, 0x80);
    if (entry != 0) {
        entry->update = func_00213BA0;
        entry->finish = 0;
        entry->time = request->time;
        entry = func_00217720(id, 0x100);
        if (entry != 0) {
            entry->update = func_00212580;
            entry->finish = func_00214A10;
            entry->time = request->time;
            memcpy_001256A0(entry->data, request, 0x58);
        }
    }
}
