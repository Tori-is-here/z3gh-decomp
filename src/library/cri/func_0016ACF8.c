#include "common.h"

typedef struct Stream {
    struct Methods *methods;
} Stream;

typedef struct Methods {
    u8 pad_00[0x24];
    s32 (*unknown_24)(Stream *, s32);
} Methods;

typedef struct Row {
    s32 unknown_00[6];
    s32 unknown_18;
    s32 unknown_1C;
} Row;

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    u8 pad_02[6];
    Stream *stream;
    u8 pad_0C[8];
    s32 unknown_14;
    s32 unknown_18;
    u8 pad_1C[0x1C];
    Row rows[16];
} Object;

void func_0016B640(const char *);
void func_0016B5E0(s32 *);
Object *func_0016AC98(void);
void func_0016B600(s32 *);

extern const char D_0041B368[];
extern const char D_0041B398[];

Object *func_0016ACF8(Stream *arg0)
{
    s32 lock;
    Object *object;
    s32 i;

    if (arg0 == NULL) {
        func_0016B640(D_0041B368);
        return NULL;
    }
    func_0016B5E0(&lock);
    object = func_0016AC98();
    if (object == NULL) {
        func_0016B640(D_0041B398);
    } else {
        object->unknown_01 = 0;
        object->stream = arg0;
        object->unknown_18 = arg0->methods->unknown_24(arg0, 0) + arg0->methods->unknown_24(arg0, 1);
        object->unknown_14 = object->unknown_18 * 8 / 10;
        for (i = 0; i < 16; i++)
            object->rows[i].unknown_18 = 0;
        object->unknown_00 = 1;
    }
    func_0016B600(&lock);
    return object;
}
