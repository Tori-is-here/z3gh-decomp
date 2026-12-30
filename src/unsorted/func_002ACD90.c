#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Meeting { void *unknown_00; s32 unknown_04; void *task; u8 unknown_0C[8]; s32 score; u8 unknown_18[0x28]; void *second_task; void *files[2]; s32 loaded[2]; void *nodes[2]; u8 unknown_5C[0x84]; f32 values[4]; s32 mode; s32 money; s32 unknown_F8; u8 unknown_FC[0x44]; s32 unknown_140; } Meeting;
extern Meeting *D_00428480;
extern s32 D_00428488;
extern s8 D_004C6F10[];
extern s32 D_004C6F08[];
typedef struct Save { u8 unknown_00000[0x2AEE8]; s32 money; } Save;
extern Save D_0049C020;
extern u8  D_0055FA60[], D_0055FA40[];
extern u8 *D_0055ECC4[];
extern void func_002891A0(void);
extern void collect_render_node_graph(void *, s32);
extern void release_file_work_reference(void *);
extern void retire_tcb_record(void *);
extern void func_00289E40(void);
extern void func_002B05F0(void *);
extern void release_pool_block(void *);
extern void func_002ACB00(void);
extern void func_0029F1A0(void *, s32);
static inline u8 *get_player(void)
{
    u8 *save = (u8 *)&D_0049C020;
    return save + *D_004C6F10 * 0x1210;
}
static inline void copy_place(u8 *target, u8 *source)
{
    s32 mode = *(s32 *)(source + 0x10);
    s32 *modes = (s32 *)target;
    vu_copy(target, source);
    modes[4] = mode;
}
static inline void add_money(s32 amount)
{
    Save *save = &D_0049C020;
    if ((u32)(*D_004C6F08 + amount) < 990000)
        save->money += amount;
    else
        save->money = 990000;
}
static inline void release_nodes(void)
{
    Meeting *meeting = D_00428480;
    if (meeting->nodes[0]) {
        collect_render_node_graph(meeting->nodes[0], 1);
        meeting->nodes[0] = 0;
    }
    if (meeting->nodes[1]) {
        collect_render_node_graph(meeting->nodes[1], 1);
        meeting->nodes[1] = 0;
    }
    if (meeting->loaded[0]) {
        release_file_work_reference(meeting->files[0]);
        meeting->loaded[0] = 0;
    }
    if (meeting->loaded[1]) {
        release_file_work_reference(meeting->files[1]);
        meeting->loaded[1] = 0;
    }
}
static inline void release_meeting(void)
{
    Meeting *meeting = D_00428480;
    if (meeting->task) {
        retire_tcb_record(meeting->task);
        meeting->task = 0;
    }
    if (D_00428480) {
        release_pool_block(D_00428480);
        D_00428480 = 0;
    }
}
void func_002ACD90(void)
{
    Meeting *meeting = D_00428480;
    if (((meeting->score >> 16) & 0xFFFF) < 2000) {
        copy_place(D_0055FA60, get_player() + 0x1240);
    }
    if (D_00428488 > 0) {
        s32 level = *(s8 *)(get_player() + 0x1267);
        if (level + D_00428488 > 99)
            D_00428488 = 99 - level;
    }
    if (meeting->unknown_F8 > 0) {
        func_002891A0();
        meeting->unknown_F8 = 0;
    }
    if (meeting->money > 0) {
        add_money(meeting->money);
        meeting->money = 0;
        release_nodes();
        if (meeting->second_task) {
            retire_tcb_record(meeting->second_task);
            meeting->second_task = 0;
        }
        func_00289E40();
    }
    func_002B05F0(meeting->unknown_00);
    release_meeting();
    func_002ACB00();
    if (meeting->unknown_140 != -1) {
        func_0029F1A0(meeting->values, meeting->mode);
        meeting->unknown_140 = -1;
    } else if (*D_0055ECC4) {
        func_0029F1A0(D_0055FA40, *(s32 *)(*D_0055ECC4 + 0x11D0));
    }
}
