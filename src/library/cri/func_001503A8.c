#include "common.h"

#define READ32(p) (p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24))
#define READ16(p) (p[0] | (p[1] << 8))
#define SWAP16(x) (((x) >> 8) | (((x) << 8) & 0xFF00))
#define SWAP32A(x) ((((x) >> 24) & 0xFF) | (((x) >> 8) & 0xFF00) | (((x) << 8) & 0xFF0000) | ((x) << 24))
#define SWAP32B(x) ((((u32)(x) >> 24) | ((x) << 24)) | ((((x) << 8) & 0xFF0000) | (((x) >> 8) & 0xFF00)))

u8 *func_001503A8(u8 *arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4)
{
    u8 *data = 0;
    s32 has_format = 0;
    s32 has_data = 0;
    u8 *end;
    s32 id;
    s32 size;
    s32 kind;
    s32 value;
    u16 half;
    u16 exponent;

    id = READ32(arg0);
    arg0 += 4;
    size = READ32(arg0);
    arg0 += 4;
    size = SWAP32A(size);
    kind = READ32(arg0);
    arg0 += 4;
    if (id != 0x4D524F46)
        return 0;
    if (kind != 0x46464941)
        return 0;
    end = arg0 + size - 4;
    while (arg0 < end) {
        id = READ32(arg0);
        arg0 += 4;
        size = READ32(arg0);
        arg0 += 4;
        size = SWAP32A(size);
        switch (id) {
        case 0x4D4D4F43:
            if (has_format)
                break;
            if (size < 18)
                return 0;
            has_format = 1;
            half = READ16(arg0);
            arg0 += 2;
            *arg2 = SWAP16(half);
            value = READ32(arg0);
            arg0 += 4;
            *arg4 = SWAP32B(value);
            half = READ16(arg0);
            arg0 += 2;
            *arg3 = SWAP16(half);
            exponent = READ16(arg0);
            arg0 += 2;
            half = READ16(arg0);
            arg0 += 8;
            *arg1 = (u16)SWAP16(half) >> (16398 - (u16)SWAP16(exponent));
            if (has_data != 0)
                return data;
            break;
        case 0x444E5353:
            if (has_data)
                break;
            {
                u32 offset;
                has_data = 1;
                offset = READ32(arg0);
                arg0 += 4;
                offset = SWAP32B(offset);
                data = arg0 + offset;
                if (has_format != 0)
                    return data;
            }
            break;
        default:
            arg0 += (size + 1) & ~1;
            break;
        }
    }
    return data;
}
