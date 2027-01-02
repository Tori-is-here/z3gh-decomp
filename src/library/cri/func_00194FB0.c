#include "common.h"

typedef enum Code { CODE_NONE = -1, CODE_0 } Code;

typedef struct Buffer {
    u8 *first;
    s32 first_size;
    u8 *second;
    s32 second_size;
} Buffer;

u8 *func_0017F308(u8 *, s32, s32);
void *memcpy(void *, const void *, u32);
Code func_0017F170(const u8 *);

/* Looks for a start code in a ring buffer's two parts, also where it runs over the end of the first part. */
u8 *func_00194FB0(Buffer *arg0, s32 arg1, Code *arg2)
{
    u8 *found;
    u8 *result;
    u8 buffer[16];
    s32 i;
    s32 head;
    s32 tail;
    Code code;

    *arg2 = 0;
    found = func_0017F308(arg0->first, arg0->first_size, arg1);
    if (found != 0) {
        *arg2 = func_0017F170(found);
        return found;
    }
    if (arg0->second_size == 0) {
        do {
            return found;
        } while (0);
    }
    head = arg0->first_size;
    if (head >= 4) {
        head = 3;
    }
    tail = arg0->second_size;
    if (tail >= 4) {
        tail = 3;
    }
    memcpy(buffer, arg0->first + arg0->first_size - head, head);
    memcpy(buffer + head, arg0->second, tail);
    for (i = 0; i < head + tail - 3; i++) {
        code = func_0017F170(buffer + i);
        if (code & arg1) {
            result = arg0->first + arg0->first_size - head + i;
            *arg2 = code;
            return result;
        }
    }
    found = func_0017F308(arg0->second, arg0->second_size, arg1);
    if (found == 0) {
        do {
            return found;
        } while (0);
    }
    *arg2 = func_0017F170(found);
    return found;
}
