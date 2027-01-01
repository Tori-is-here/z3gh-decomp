#include "common.h"

extern void *D_003DEAE4[];

s32 func_0019F420(void *);

s32 func_0019F398(void *arg0)
{
    s32 i;
    s32 result;

    if (arg0 == NULL) {
        result = 0;
        for (i = 0; i < 8; i++) {
            if (D_003DEAE4[i] != NULL) {
                s32 error = func_0019F420(D_003DEAE4[i]);
                if (error != 0)
                    result = error;
            }
        }
        return result;
    }
    return func_0019F420(arg0);
}
