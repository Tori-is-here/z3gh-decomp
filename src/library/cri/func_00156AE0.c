#include "common.h"

extern const char D_00417E98[];
extern const char D_00417EC0[];
extern const char D_00417EF0[];
extern const char D_00417F18[];

typedef struct Stream Stream;
typedef struct StreamTable {
    u8 pad_00[0xC];
    void (*release)(Stream *);
} StreamTable;

struct Stream {
    StreamTable *table;
};

typedef struct Object {
    s8 unknown_00;
    s8 state;
    s8 unknown_02;
    s8 pad_03;
    s32 unknown_04;
    Stream *stream;
    u8 pad_0C[0x18];
    void *buffer;
    s32 size;
} Object;

extern s32 D_003B9150;

void func_001559C8(s32, s32, void *, s32, void *);
void ADXERR_CallErrFunc1(const char *);
Stream *func_0016F5A0(void *, s32, s32);
void func_00153988(void);
void func_001539A0(void);
void func_001557F8(void *, s32);
s32 func_00156938(Object *, s32, Stream *);

s32 func_00156AE0(Object *arg0, s32 arg1, void *arg2)
{
    s32 size;
    s32 result;
    Stream *stream;

    func_001559C8(4, 0, arg0, arg1, arg2);
    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(D_00417E98);
        return -3;
    }
    if (arg1 < 0) {
        ADXERR_CallErrFunc1(D_00417EC0);
        return -3;
    }
    if (arg2 == NULL) {
        ADXERR_CallErrFunc1(D_00417EF0);
        return -3;
    }
    if (arg0->state == 2)
        return 0;
    if (arg0->stream != NULL) {
        ADXERR_CallErrFunc1(D_00417F18);
        return -1;
    }
    size = arg1 << 11;
    stream = func_0016F5A0(arg2, size, 0);
    if (stream == NULL)
        return -2;
    func_00153988();
    arg0->buffer = arg2;
    arg0->stream = stream;
    arg0->size = size;
    if (D_003B9150 == 1)
        func_001557F8(arg2, size);
    func_001539A0();
    result = func_00156938(arg0, arg1, arg0->stream);
    if (result <= 0) {
        func_00153988();
        if (arg0->stream != NULL) {
            arg0->stream->table->release(arg0->stream);
            arg0->stream = NULL;
        }
        func_001539A0();
    }
    arg0->unknown_02 = 0;
    func_001559C8(4, 1, arg0, arg1, arg2);
    return result;
}
