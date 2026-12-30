#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Request {
    u8 unknown_00[4];
    s16 state;
    u8 unknown_06[0x4E];
    u8 *data;
} Request;
typedef struct Task {
    u8 unknown_00[0x30];
    u8 *data;
} Task;
extern Request **g_mode_reset_word_0042852C;
extern void release_file_request(Request *, s32);
extern s32 dispatch_registered_resource_format(u8 *);
extern s32 call_sif_rpc_operation_0x21(s32);
extern s32 call_sif_rpc_operation_0x14(s32);
extern void cleanup_audio_routes(s32);
extern void begin_fade_decrement(s32, s32);
extern void func_002F22C0(Task *);

static inline s16 request_state(Request **request)
{
    return (*request)->state;
}

static inline void register_data(Request **request, Task *task)
{
    release_file_request(*request, 0);
    *request = 0;
    {
        s32 data = (u32)task + 0x30;

        dispatch_registered_resource_format(*(u8 **)data);
    }
    call_sif_rpc_operation_0x21(-1);
}

void func_002F22E0(Task *task)
{
    Request **request = g_mode_reset_word_0042852C;
    u8 **data = (u8 **)((u32)task + 0x30);

    if (request_state(request) == 3) {
        *data = (*request)->data;
        (*request)->data = 0;
        register_data(request, task);
        call_sif_rpc_operation_0x14(0);
        cleanup_audio_routes(-1);
        begin_fade_decrement(-1, 0);
        set_task_callback(task, func_002F22C0);
    }
}
