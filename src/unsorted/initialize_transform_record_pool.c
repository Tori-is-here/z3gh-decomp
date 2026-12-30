#include "m2c_prelude.h"

typedef struct Record { u8 bytes[0x50]; } Record;
extern Record D_00434760[];
extern Record *D_00435160[];
extern Record *D_00427F2C;
extern Record *D_00427F30;
extern s32 D_00427F28;
extern s32 D_00427F34;

void initialize_transform_record_pool(void)
{
    s32 i;
    D_00427F2C = 0;
    D_00427F30 = 0;
    for (i = 0; i < 0x20; ++i) {
        Record *record = (Record *)((u8 *)D_00434760 + (i * 0x50));
        *(Record **)((u8 *)D_00435160 + (i * 4)) = record;
    }
    D_00427F28 = 0;
    D_00427F34 = 0;
}
