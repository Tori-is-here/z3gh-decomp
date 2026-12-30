#include "m2c_prelude.h"

typedef struct Tcb Tcb;
typedef void (*TcbCallback)(Tcb *);
struct Tcb { u8 pad00[0x1C]; TcbCallback callback; };
typedef struct RenderNode RenderNode;
typedef union CommandQuad { u128 quad; s32 word[4]; } CommandQuad;
typedef struct LifecycleCommand { s8 slot; u8 mode; s16 resource, parameter, next; } LifecycleCommand;
typedef struct CommandList { LifecycleCommand entry[3]; } CommandList;

extern u8 *g_mode_reset_word_004284DC;
extern const CommandQuad D_old_00455E40;
extern const CommandList D_old_00455FD0;
extern s32 D_004C71A8[], D_004C722C[];
extern const char D_00426500[];
extern s32 func_00230260(RenderNode *);
extern void collect_render_node_graph(RenderNode *, s32);
extern void retire_tcb_record(Tcb *);
extern void func_002952A0(void *, void *, void *, void *, const void *, s32, s32, s32);
extern void func_00294F90(void *, f32, f32);
extern Tcb *register_tcb(TcbCallback, TcbCallback, u32, u32, u32, const char *);
extern void func_002C4100(Tcb *);
extern void func_002C2930(Tcb *);
extern void func_002C3650(Tcb *);
extern void func_002C3400(Tcb *);

#define NODE_AT(off) (*(RenderNode **)(g_mode_reset_word_004284DC + (off)))
#define TASK_AT(off) (*(Tcb **)(g_mode_reset_word_004284DC + (off)))
#define COUNT_AT(p, off) (*(s32 *)((p) + (off)))

static inline void discard_node(s32 offset)
{
    RenderNode *node = NODE_AT(offset);
    if (node != 0) {
        collect_render_node_graph(node, 1);
        NODE_AT(offset) = 0;
    }
}

static inline void discard_task(s32 offset)
{
    Tcb *task = TASK_AT(offset);
    if (task != 0) {
        retire_tcb_record(task);
        TASK_AT(offset) = 0;
    }
}

static inline void load_commands(const void *command)
{
    u8 *state = g_mode_reset_word_004284DC;
    func_002952A0(state + 0x38, state + 0x14C, state + 0x158, state + 0x168, command,
        COUNT_AT(state, 0x274), COUNT_AT(state, 0x278), 0x600000);
}

void func_002C3840(Tcb *task)
{
    TcbCallback callback;
    if (func_00230260(NODE_AT(0x1C0)) != 0xFF)
        return;
    discard_node(0x1C0);
    discard_task(0xA8);
    if (COUNT_AT(g_mode_reset_word_004284DC, 0x40C) != 0) {
        callback = func_002C4100;
        task->callback = (callback == 0) ? (0) : (callback);
    } else {
        {
            s16 first[8] = {3, 1, -32767, -1, 255, 0, 0, 0};
            load_commands(first);
            func_00294F90(*((void **)(g_mode_reset_word_004284DC + 0x44)), COUNT_AT(g_mode_reset_word_004284DC, 0x298), 0.0f);
            discard_node(0x1C8);
            discard_task(0x94);
            discard_node(0x1BC);
            discard_task(0x9C);
            discard_node(0x1B8);
            discard_task(0x90);
            if (D_004C722C[0] != 0) {
                {
                    s16 second[12] = {547, 28, -32768, -1, 548, 29, -32766, -1, 255, 0, 0, 0};
                    load_commands(second);
                    func_00294F90(*((void **)(g_mode_reset_word_004284DC + 0xC8)), D_004C71A8[0], 0.0f);
                    TASK_AT(0x148) = register_tcb(func_002C2930, 0, COUNT_AT(g_mode_reset_word_004284DC, 0x274) + 0x44, 2,
                                                  COUNT_AT(g_mode_reset_word_004284DC, 0x278), D_00426500);
                    if (func_002C3650 == 0)
                        callback = 0;
                    else
                        callback = func_002C3650;
                    task->callback = callback;
                }
            } else {
                callback = func_002C3400;
                task->callback = (callback == 0) ? (0) : (callback);
            }
        }
    }
}
