#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct tcb_record tcb_record;
typedef struct FileHandle FileHandle;
typedef struct FileRequest {
    s8 kind, owns_buffer;
    u8 pad02[2];
    s16 state;
    char path[0x3A];
    s32 work_option;
    u8 pad44[0x10];
    void *destination;
    struct FileRequest *newer, *older;
    u32 reserved60;
} FileRequest;

typedef struct {
  FileRequest *graph;
  FileRequest *format;
  tcb_record *owner;
} Pending;

u8 * allocate_pool_block();
M2C_UNK memset_00125858();
void *queue_file_read_by_id(u32, void *, s32);
extern M2C_UNK D_00427700[];
extern Pending *g_mode_reset_word_00428578;
extern void func_0031AD20(tcb_record *);

typedef struct {
    u8 *unk_0;
    s16 unk_4;
} S_data;

void func_0031AF70(tcb_record *record)
{
    u8 *temp_v0_2;
    S_data *data = ((u8 *)record) + 0x30;
    temp_v0_2 = ((u8 *)record) + 0x30;
    if (data->unk_4 == 0) {
        *((s16 *)(temp_v0_2 + 4)) = ((S_data *)(((u8 *)record) + 0x30))->unk_4 + 1;
        return;
    }
    temp_v0_2 = (g_mode_reset_word_00428578 = allocate_pool_block(0xC, 0, D_00427700, 0xd9));
    ((Pending *)temp_v0_2)->graph = queue_file_read_by_id(0x107F8, 0, 0);
    ((Pending *)temp_v0_2)->format = queue_file_read_by_id(0x107F9, 0, 0);
    ((Pending *)temp_v0_2)->owner = record;
    temp_v0_2 = allocate_pool_block(0x20, 0, D_00427700, 0xe8);
    data->unk_0 = temp_v0_2;
    memset_00125858(temp_v0_2, 0, 0x20);
    *((TaskCallback *)(((u8 *)record) + 0x1C)) = checked_callback(func_0031AD20);
}
