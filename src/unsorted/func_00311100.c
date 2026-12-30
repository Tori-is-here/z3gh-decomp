#include "m2c_prelude.h"

M2C_UNK release_file_work_reference();
extern u8 *g_mode_reset_word_0042855C;

typedef struct { u8 pad00[0x28]; s32 file[0x2C]; s32 data[8]; } FileSlots;
void func_00311100(void)
{
    FileSlots *work = (FileSlots *)g_mode_reset_word_0042855C;
    s32 i;
    release_file_work_reference(work->file[0]);
    release_file_work_reference(work->file[1]);
    work->data[0] = 0;
    work->data[1] = 0;
    release_file_work_reference(work->file[8]);
    work->data[2] = 0;
    for (i = 0; i < 2; i++) {
        release_file_work_reference(work->file[i + 33]);
        work->data[i + 3] = 0;
    }

    release_file_work_reference(work->file[35]);
    work->data[5] = 0;
    release_file_work_reference(work->file[36]);
    work->data[6] = 0;
    release_file_work_reference(work->file[37]);
    work->data[7] = 0;
    for (i = 0; i < 0x2C; i++) {
        work->file[i] = 0;
    }
}
