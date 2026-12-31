#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct First {
    u8 unknown_00[0x40];
    f32 transform[16];
    u8 unknown_80[0x20C0];
} First;

typedef struct Second {
    u8 unknown_00[0x50];
    f32 transform[16];
    u8 unknown_90[0x30];
} Second;

extern First D_0051E750[];
extern Second D_0053FB50[];
extern void save_vu_matrix_and_load_optional(const void *);

static inline void vu_scale(const f32 *scale)
{
    /* VU0 macro code */
    asm volatile {
        lqc2 vf1, 0(scale)
        vmulx.xyz vf28, vf28, vf1x
        vmuly.xyz vf29, vf29, vf1y
        vmulz.xyz vf30, vf30, vf1z
    }
}

void func_00210610(s32 index, const f32 *scale, s32 kind)
{
    switch (kind) {
    case 0: {
        First *entry = &D_0051E750[index];

        save_vu_matrix_and_load_optional(entry->transform);
        vu_scale(scale);
        vu_store_transform(entry->transform);
        vu_restore_transform();
        break;
    }
    case 1: {
        Second *entry = &D_0053FB50[index];

        save_vu_matrix_and_load_optional(entry->transform);
        vu_scale(scale);
        vu_store_transform(entry->transform);
        vu_restore_transform();
        break;
    }
    }
}
