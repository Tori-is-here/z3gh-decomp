#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Record { f32 position[4]; u8 unknown_0010[0x30]; f32 matrix[16]; u8 unknown_0080[0x20C0]; } Record;
extern Record D_0051E750[];
extern void save_vu_matrix_and_load_optional(const void *);
void func_00210C20(s32 index, f32 (*positions)[4], s32 number)
{
    Record *record = &D_0051E750[index];
    vu_copy(record->position, positions[number]);
    save_vu_matrix_and_load_optional(record->matrix);
    vu_load_position(record->position);
    vu_store_transform(record->matrix);
    vu_restore_transform();
}
