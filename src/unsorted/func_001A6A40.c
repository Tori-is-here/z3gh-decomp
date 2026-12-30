#include "m2c_prelude.h"

typedef struct DepthRenderResource {
    s32 flags;
} DepthRenderResource;
typedef struct DepthRenderAuxiliary {
    u8 template_bytes[16];
    f32 parameter_x;
    f32 parameter_y;
} DepthRenderAuxiliary;
typedef union DepthRenderHookState {
    struct {
        f32 parameter_x;
        f32 parameter_y;
    } direct;
    DepthRenderAuxiliary *indirect;
} DepthRenderHookState;
typedef struct DepthRenderRecord {
    u8 pad00[0xC];
    const DepthRenderResource *resource;
    u8 pad10[0x250];
    DepthRenderHookState hook_state;
} DepthRenderRecord;

extern void *memcpy_001256A0(void *, const void *, u32);
extern f32 D_0044AAB8[];
extern f32 D_0044AAF8[];
extern u8 D_0044AC40[][16];

void func_001A6A40(DepthRenderRecord *record)
{
    const DepthRenderResource *resource = record->resource;
    DepthRenderHookState *state = &record->hook_state;
    s32 mode;
    if (resource == 0)
        return;
    mode = (resource->flags & 0x03C00000) >> 22;
    if (mode != 0) {
        switch (mode) {
        case 6:
            D_0044AAB8[0] = state->direct.parameter_x;
            D_0044AAF8[0] = state->direct.parameter_y;
            break;

        case 7:
            D_0044AAB8[1] = state->direct.parameter_x;
            D_0044AAF8[1] = state->direct.parameter_y;
            break;

        case 8:
            D_0044AAB8[2] = state->direct.parameter_x;
            D_0044AAF8[2] = state->direct.parameter_y;
            break;

        case 9:
            D_0044AAB8[3] = state->direct.parameter_x;
            D_0044AAF8[3] = state->direct.parameter_y;
            break;

        case 10:
            memcpy_001256A0(D_0044AC40[0], record->hook_state.indirect, 0x10);
            D_0044AAB8[4] = record->hook_state.indirect->parameter_x;
            D_0044AAF8[4] = record->hook_state.indirect->parameter_y;
            break;

        case 11:
            memcpy_001256A0(D_0044AC40[1], record->hook_state.indirect, 0x10);
            D_0044AAB8[5] = record->hook_state.indirect->parameter_x;
            D_0044AAF8[5] = record->hook_state.indirect->parameter_y;
            break;

        case 12:
            memcpy_001256A0(D_0044AC40[2], record->hook_state.indirect, 0x10);
            D_0044AAB8[6] = record->hook_state.indirect->parameter_x;
            D_0044AAF8[6] = record->hook_state.indirect->parameter_y;
            break;

        case 13:
            memcpy_001256A0(D_0044AC40[3], record->hook_state.indirect, 0x10);
            D_0044AAB8[7] = record->hook_state.indirect->parameter_x;
            D_0044AAF8[7] = record->hook_state.indirect->parameter_y;
            break;
        }
    }
}
