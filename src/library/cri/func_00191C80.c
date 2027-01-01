#include "common.h"

typedef struct Library {
    s32 unknown_00[3];
    s32 unknown_0C;
    s32 unknown_10[4];
} Library;

extern Library D_003DEA90;
extern void *D_003DEAE4[];

s32 func_0019C370(void *);
void func_0019E508(Library *);
void func_0018E8B8(s32 *);
s32 func_001A0148(s32 *);
void func_00192008(void);
void func_00191FE8(void);
void func_00191FB0(void);

s32 func_00191C80(void)
{
    s32 i;
    s32 result = 0;
    s32 error;

    for (i = 0; i < 8; i++) {
        if (D_003DEAE4[i] != NULL)
            result = func_0019C370(D_003DEAE4[i]);
    }
    func_0019E508(&D_003DEA90);
    func_0018E8B8(&D_003DEA90.unknown_0C);
    error = func_001A0148(D_003DEA90.unknown_10);
    func_00192008();
    func_00191FE8();
    func_00191FB0();
    if (error != 0)
        return error;
    return result;
}
