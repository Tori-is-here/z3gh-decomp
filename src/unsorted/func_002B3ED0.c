#include "m2c_prelude.h"

void dispatch_transform_channel_sample(s32, void *, s32, f32);
extern u8 D_00570B10[];

s32 func_002B3ED0(u8 *arg0, u8 *arg1)
{
    u8 *base;
    u8 *p;
    f32 length;
    s32 count;
    int new_var;
    s32 data;
    s32 offset;
    f32 difference;
    base = *((u8 **)arg0);
    p = D_00570B10 + *((s32 *)base) * 0x90 + (*((s32 *)(*((u8 **)(arg1 + 0x2C)) + 8)) + 1) * 0x30;
    if (*((s32 *)p) == 0 || *((s32 *)(p + 8)) == 0) {
        *((s32 *)(arg0 + 0x10)) = 0;
        return 1;
    }
    new_var = *((s32 *)(*((u8 **)(p + 4)) + 0x14));
    data = new_var;
    offset = *((s32 *)(p + 0xC)) * 0x10;
    length = *((s32 *)(offset + data + 8));
    if (*((s32 *)(base + 0xC)) != 3) {
        *((f32 *)(p + 0x10)) += *((f32 *)(p + 0x14));
        if (*((s32 *)(p + 0x18)) == 1) {
            length -= 1.0f;
            if (!(*((f32 *)(p + 0x10)) <= length)) {
                *((f32 *)(p + 0x10)) = *((f32 *)(p + 0x10)) - length;
                --(*((s32 *)(p + 0x18)));
                *((s32 *)(arg0 + 0x10)) = 0;
                return 1;
            }
            if (*((f32 *)(p + 0x10)) < 0.0f) {
                *((f32 *)(p + 0x10)) = *((f32 *)(p + 0x10)) + length;
                --(*((s32 *)(p + 0x18)));
                *((s32 *)(arg0 + 0x10)) = 0;
                return 1;
            }
        } else {
            if (!(*((f32 *)(p + 0x10)) <= length - 1.0f)) {
                difference = *((f32 *)(p + 0x10)) - length;
                *((f32 *)(p + 0x10)) = difference;
                if (*((f32 *)(p + 0x10)) < 0.0f) {
                    *((f32 *)(p + 0x10)) = 0.0f;
                }
                count = *((s32 *)(p + 0x18));
                if (count != -1) {
                    *((s32 *)(p + 0x18)) = count - 1;
                    if (*((s32 *)(p + 0x18)) <= 0) {
                        *((s32 *)(arg0 + 0x10)) = 0;
                        return 1;
                    }
                }
            } else {
                if (*((f32 *)(p + 0x10)) < 0.0f) {
                    *((f32 *)(p + 0x10)) = *((f32 *)(p + 0x10)) + length;
                    if (!(*((f32 *)(p + 0x10)) <= length - 1.0f)) {
                        *((f32 *)(p + 0x10)) = length - 1.0f;
                    }
                    count = *((s32 *)(p + 0x18));
                    data = count != -1;
                    if (data) {
                        *((s32 *)(p + 0x18)) = count - 1;
                        if (*((s32 *)(p + 0x18)) <= 0) {
                            *((s32 *)(arg0 + 0x10)) = 0;
                            return 1;
                        }
                    }
                }
            }
        }
    }
    dispatch_transform_channel_sample(*((s32 *)(p + 8)), *((void **)(p + 4)), *((s32 *)(p + 0xC)),
                                      *((f32 *)(p + 0x10)));
    return 3;
}
