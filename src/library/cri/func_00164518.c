#include "common.h"

typedef union Param {
    s32 value;
    const void *pointer;
} Param;

typedef struct Request {
    Param words[5];
} Request;

typedef struct Device {
    u8 pad_00[0x44];
    s32 (*unknown_44)(void);
    u8 pad_48[0x18];
    s32 (*unknown_60)(Request *, s32, s32, s32);
} Device;

typedef struct Entry {
    Device *device;
    char name[12];
} Entry;

extern Entry D_00436AD0[];

u32 strlen_001284F0(const char *);
s32 strncmp_001287D8(const char *, const char *, u32);
s32 func_00164F38(const char *);

s32 func_00164518(const char *arg0)
{
    Request request;
    s32 i;
    s32 result = 0;
    u32 length = strlen_001284F0(arg0);

    for (i = 0; i < 32; i++) {
        if (strncmp_001287D8(arg0, D_00436AD0[i].name, length) == 0) {
            Device *device = D_00436AD0[i].device;
            if (func_00164F38(arg0) != 0) {
                if (device != NULL && device->unknown_60 != NULL) {
                    request.words[1].pointer = arg0;
                    result = device->unknown_60(&request, 4, 0, 0);
                    break;
                }
            } else {
                if (device != NULL && device->unknown_44 != NULL) {
                    result = device->unknown_44();
                    break;
                }
            }
        }
    }
    return result;
}
