#include "m2c_prelude.h"

typedef struct {
    s32 index;
    s32 bank;
} FileId;

extern const FileId D_00421AA0[];
extern void *D_00428288;
extern void *D_00428290;

extern void *queue_file_read_by_id(s32 id, s32, s32);

static inline void *load_files(const FileId *files, void **requests, s32 count)
{
    void *last = 0;
    s32 i;

    for (i = 0; i < count; i++) {
        void *request = queue_file_read_by_id(files[i].bank << 16 | files[i].index, 0, 0);

        if (request != 0) {
            requests[i] = request;
            last = request;
        }
    }
    return last;
}

void *func_0021D8D0(void)
{
    void *last = load_files(D_00421AA0, &D_00428288, 1);
    void *request;

    request = queue_file_read_by_id(0x10002, 0, 0);
    if (request != 0) {
        D_00428290 = request;
        last = request;
    }
    return last;
}
