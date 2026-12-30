#include "m2c_prelude.h"

extern u8 *D_004284D0;
extern void release_file_work_reference(void *);
extern void release_file_request(void *, s32);
void func_002BCA70(void)
{
    if (D_004284D0 != 0) {
        if (*(void **)(D_004284D0 + 0x40) != 0) {
            release_file_work_reference(*(void **)(D_004284D0 + 0x40));
            *(void **)(D_004284D0 + 0x40) = 0;
        }
        release_file_request(D_004284D0, 0);
        D_004284D0 = 0;
    }
}
