#include "m2c_prelude.h"

typedef struct Animation {
    u8 unknown_00[0x80];
    s32 first_ground_record;
    s32 ground_record_count;
} Animation;
typedef struct Context {
    void *unknown_00;
    Animation *animation;
    u8 unknown_08[0x1C];
} Context;
extern Context *D_004D27D4[];
extern s32 D_004D27E0[];
extern void register_static_callback_record_for_index(s32);

void register_static_callback_records_for_active_context_range(void)
{
    s32 index = D_004D27E0[0];
    Context *context = D_004D27D4[0] + index;
    Animation *animation = context->animation;
    s32 i = animation->first_ground_record;
    s32 end = animation->ground_record_count + i;

    for (; i < (s32)end; i++)
        register_static_callback_record_for_index(i);
}
