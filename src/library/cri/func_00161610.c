#include "common.h"

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    s8 unknown_02;
} Object;

typedef struct File {
    s32 offset;
    u32 size;
} File;

typedef struct Afs {
    u32 id;
    s32 count;
    File files[1];
} Afs;

void ADXERR_CallErrFunc1(const char *);
void adxt_stop(Object *);
void func_00153988(void);
void func_001539A0(void);
void func_0015F888(Object *, s32);
void func_00160FF0(Object *, s32);
s32 func_0016F060(void *, s32);

extern const char D_00419680[];
extern const char D_004196B0[];

#define SWAP32(value)                                                                                        \
    ((((u32)(value) >> 24) | ((value) << 24)) | ((((value) << 8) & 0xFF0000) | (((value) >> 8) & 0xFF00)))

void func_00161610(Object *arg0, Afs *arg1, s32 arg2)
{
    s32 stream;

    if (arg0 == 0 || arg1 == 0 || arg2 < 0) {
        ADXERR_CallErrFunc1(D_00419680);
        return;
    }
    adxt_stop(arg0);
    if (arg2 >= (s32)SWAP32(arg1->count) || arg2 < 0)
        return;
    func_00153988();
    stream = func_0016F060((u8 *)arg1 + SWAP32((arg2 + arg1->files)->offset), 0x40000000);
    if (stream == 0) {
        func_001539A0();
        ADXERR_CallErrFunc1(D_004196B0);
        return;
    }
    func_0015F888(arg0, stream);
    arg0->unknown_02 = 2;
    func_00160FF0(arg0, 0);
    func_001539A0();
}
