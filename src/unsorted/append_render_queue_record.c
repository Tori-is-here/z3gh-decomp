#include "m2c_prelude.h"
typedef struct QueueEntry { u8 *record; f32 key; } QueueEntry;
extern s32 D_004282B0;
extern QueueEntry *D_004282B4;
void append_render_queue_record(u8 *record)
{
    D_004282B4[D_004282B0].record = record;
    D_004282B4[D_004282B0].key = *(f32 *)(record + 0x28) * 100.0f;
    D_004282B0++;
}
