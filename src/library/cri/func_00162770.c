#include "common.h"

typedef struct Stream {
    struct Methods *methods;
} Stream;

typedef struct Methods {
    u8 pad_00[0x14];
    void (*unknown_14)(Stream *);
} Methods;

typedef struct Object {
    u8 pad_00[0x3];
    s8 unknown_03;
    void *unknown_04;
    void *unknown_08;
    void *unknown_0C;
    u8 pad_10[0x4];
    Stream *unknown_14;
    Stream *unknown_18;
} Object;

void func_00153988(void);
void func_00159D00(void *, s32);
void func_00159D18(void *, s32);
void func_0015A310(void *);
void func_001539A0(void);
void func_0015E2B8(void *);
void func_0015E158(void *, s32);
void func_0015E1C8(void *);
void func_0015F888(Object *, Stream *);

void func_00162770(Object *arg0)
{
    s32 i;

    func_00153988();
    func_00159D00(arg0->unknown_0C, 0);
    func_00159D18(arg0->unknown_0C, 0);
    func_0015A310(arg0->unknown_04);
    func_001539A0();
    if (arg0->unknown_08 != NULL) {
        func_0015E2B8(arg0->unknown_08);
        arg0->unknown_14->methods->unknown_14(arg0->unknown_14);
    }
    func_00153988();
    for (i = 0; i < arg0->unknown_03; i++)
        (&arg0->unknown_18)[i]->methods->unknown_14((&arg0->unknown_18)[i]);
    if (arg0->unknown_08 != NULL) {
        func_0015E158(arg0->unknown_08, 0);
        func_0015E1C8(arg0->unknown_08);
    }
    func_0015F888(arg0, arg0->unknown_14);
    func_001539A0();
}
