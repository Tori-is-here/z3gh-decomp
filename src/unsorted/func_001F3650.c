#include "m2c_prelude.h"

typedef struct FileRequest FileRequest;
typedef struct tcb_record tcb_record;
typedef void (*BootCallback)(tcb_record *);
struct tcb_record {
    u8 header[0x1c];
    BootCallback frame_callback;
};
extern const char D_00420D10[], D_00420D30[], D_00420D50[];
extern const char D_00420D88[], D_00420D98[];
extern u8 D_00496100[], D_0046A5B0[], D_0046A5B1[], D_0046A5D9[], D_0046A624[];
extern void *D_004281D0, *D_004281D4, *D_004281D8, *D_004281DC;
extern tcb_record *D_004281E0, *D_004281E4;
extern s32 global_flag_004281E8, g_fade_ready_004281EC, D_004281F0, D_004281F4;
extern f32 D_0042803C;
extern f32 D_004D3468[], D_004D346C[];
extern FileRequest *queue_file_category_path(s32, const char *, u32);
extern void *queue_file_read_by_id(u32, void *, s32);
extern tcb_record *register_tcb(BootCallback, BootCallback, u32, u32, u32, const char *);
extern void initialize_runtime_context(void *);
extern void initialize_fade_controller(void);
extern void initialize_transform_record_pool(void);
extern void func_001EAAF0(void);
extern void initialize_tcb_callback_slot_pool(s32, s32, s32, s32, s32, s32, s32);
extern s32 func_0020C8A0(void);
extern void allocate_render_graph_pools(s32, s32, s32, s32);
extern void initialize_character_motion_scale_tables(void);
extern void thunk_FUN_002F4400(void);
extern void func_002F4350(void);
extern void func_001F1DF0(void);
extern void func_001F1EA0(void);
extern void continue_game_mode_dispatch_after_001F1D00(u8 *);

extern char D_00420D70[];
void func_001F3650(u32 arg0, u32 arg1)
{
    tcb_record *system_task;
    queue_file_category_path(0, D_00420D10, 1);
    queue_file_category_path(1, D_00420D30, 1);
    queue_file_category_path(2, D_00420D50, 0);
    queue_file_category_path(3, D_00420D70, 1);
    D_004281D0 = queue_file_read_by_id(0x10004, D_00496100, 0);
    D_004281D4 = queue_file_read_by_id(0xF8F, 0, 0);
    D_004281D8 = queue_file_read_by_id(0xF90, 0, 0);
    D_004281DC = queue_file_read_by_id(0xF91, 0, 0);
    global_flag_004281E8 = 0;
    g_fade_ready_004281EC = 0;
    D_004281E0 = register_tcb((BootCallback)func_001F1DF0, (D_004281F4 = -1, (BootCallback)0),
                              (D_004281F0 = -1, 0), 0, 1, D_00420D88);
    initialize_runtime_context(D_0046A5B0);
    initialize_fade_controller();
    initialize_transform_record_pool();
    func_001EAAF0();
    initialize_tcb_callback_slot_pool(2, 0x20, 0x80, 0x80, 0x80, 0x100, 1);
    func_0020C8A0();
    *D_004D3468 = D_0042803C;
    *D_004D346C = D_0042803C / 60.0f;
    D_004281E4 = register_tcb((BootCallback)func_001F1EA0, 0, 0xfff0, 1, 0, D_00420D98);
    allocate_render_graph_pools(0x200, 0x200, 0x20, 0x200);
    initialize_character_motion_scale_tables();
    *D_0046A5D9 = 1;
    thunk_FUN_002F4400();
    *D_0046A624 = 0;
    func_002F4350();
    system_task = D_004281E0;
    *D_0046A5B0 = 0;
    *D_0046A5B1 = 0;
    global_flag_004281E8 = 0;
    *D_0046A5D9 = 0;
    system_task->frame_callback = (continue_game_mode_dispatch_after_001F1D00 == 0)
                                      ? (0)
                                      : ((BootCallback)continue_game_mode_dispatch_after_001F1D00);
}
