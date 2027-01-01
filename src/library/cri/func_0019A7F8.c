#include "common.h"

typedef struct Scan {
    s32 unknown_00;
    s32 start;
    s32 length;
    s32 total;
    u8 tail[3];
} Scan;

typedef struct Object {
    u8 pad_0000[0x1C70];
    struct Work *work;
} Object;

typedef struct Work {
    u8 pad_000[0xFC8];
    Scan scan;
} Work;

u8 *func_0017F308(const u8 *, s32, s32);

void func_0019A7F8(Object *arg0, const u8 *arg1, s32 arg2)
{
    u8 buffer[6];
    s32 i;
    Scan *scan = &arg0->work->scan;

    scan->total += scan->start;
    scan->start = scan->length;
    scan->length = 0;
    buffer[0] = scan->tail[0];
    buffer[1] = scan->tail[1];
    buffer[2] = scan->tail[2];
    buffer[3] = arg1[0];
    buffer[4] = arg1[1];
    buffer[5] = arg1[2];
    for (i = 0; i < (arg2 < 4 ? arg2 : 3); i++) {
        if (buffer[i] == 0 && buffer[i + 1] == 0 && buffer[i + 2] == 1 && buffer[i + 3] == 0) {
            scan->length++;
            break;
        }
    }
    if (arg2 < 3) {
        scan->tail[0] = buffer[arg2];
        scan->tail[1] = buffer[arg2 + 1];
        scan->tail[2] = buffer[arg2 + 2];
    } else {
        scan->tail[0] = arg1[arg2 - 3];
        scan->tail[1] = arg1[arg2 - 2];
        scan->tail[2] = arg1[arg2 - 1];
    }
    while (arg2 >= 4) {
        const u8 *next = func_0017F308(arg1, arg2, 4);
        if (next == NULL)
            break;
        scan->length++;
        next += 4;
        arg2 -= next - arg1;
        arg1 = next;
    }
}
