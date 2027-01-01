#include "common.h"

typedef struct Entry {
    s32 key;
    char name[12];
} Entry;

extern Entry D_00436AD0[];

u32 strlen_001284F0(const char *);
void func_00163598(const char *);
void *func_00163500(const char *);
void *memcpy(void *, const void *, u32);

s32 func_00163428(const char *arg0, s32 (*arg1)(void))
{
    s32 key;
    s32 i;

    func_00163598(arg0);
    key = arg1();
    i = 0;
    if (func_00163500(arg0) != 0)
        return key;
    while (i < 32 && D_00436AD0[i].name[0] != 0) {
        i++;
    }
    if (i == 32)
        return 0;
    D_00436AD0[i].key = key;
    memcpy(D_00436AD0[i].name, arg0, strlen_001284F0(arg0) + 1);
    return key;
}
