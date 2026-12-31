#include "m2c_prelude.h"
typedef struct File { s32 number; s32 group; } File;
extern const File D_00421AA0[];
extern u8 D_00428288[4];
extern void *queue_file_read_by_id(s32, void *, s32);
static inline void *as_pointer(void *address)
{
    return address;
}
static inline void *load_file(void **slot, const File *file)
{
    void *result = 0;
    void *request = queue_file_read_by_id(file->group << 16 | file->number, 0, 0);

    if (request) {
        *slot = request;
        result = request;
    }
    return result;
}
void *func_0021D960(void)
{
    return load_file(as_pointer(D_00428288), as_pointer((void *)D_00421AA0));
}
