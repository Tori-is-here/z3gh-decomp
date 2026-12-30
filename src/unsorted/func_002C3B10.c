#include "m2c_prelude.h"
typedef struct Tcb Tcb;
typedef void (*TcbCallback)(Tcb *);
struct Tcb {u8 pad00[0x1C];TcbCallback callback;};
typedef struct RenderNode RenderNode;
typedef struct LifecycleCommand {s8 slot;u8 mode;s16 resource,parameter,next;} LifecycleCommand;
typedef union CommandQuad {u128 alignment;LifecycleCommand entry[2];} CommandQuad;
typedef struct CommandList {LifecycleCommand entry[3];} CommandList;
extern const CommandQuad D_old_00455E10;
extern const CommandList D_old_00455E20;
extern s8 D_0046A5D6[];
extern u8 D_0058664E[],D_00586652[],D_005866B2[];
extern u8 *g_mode_reset_word_004284DC;
extern f32 D_004960D0[];
extern void func_002C3840(Tcb *);
extern void collect_render_node_graph(RenderNode *,s32);
extern void retire_tcb_record(Tcb *);
extern void func_002952A0(void *,void *,void *,void *,const void *,s32,s32,s32);
extern void func_00145040(s32,s32,s32,s32);
extern void func_00145200(s32,s32,f32);
extern void func_002BD7D0(u64,u8);
#define NODE_AT(off) (*(RenderNode **)(g_mode_reset_word_004284DC+(off)))
#define TASK_AT(off) (*(Tcb **)(g_mode_reset_word_004284DC+(off)))
#define COUNT_AT(p,off) (*(s32 *)((p)+(off)))
static inline void discard_node(s32 offset) {
    RenderNode *node=NODE_AT(offset);
    if(node!=0) {collect_render_node_graph(node,1);NODE_AT(offset)=0;}
}
static inline void discard_task(s32 offset) {
    Tcb *task=TASK_AT(offset);
    if(task!=0) {retire_tcb_record(task);TASK_AT(offset)=0;}
}
static inline void load_commands(const void *command) {
    u8 *state=g_mode_reset_word_004284DC;
    func_002952A0(state+0x38,state+0x14C,state+0x158,state+0x168,command,COUNT_AT(state,0x274),COUNT_AT(state,0x278),0x600000);
}
void func_002C3B10(Tcb *task)
{
    s16 first[8] = {29, 23, 94, -1, 255, 0, 0, 0};
    s16 second[12] = {28, 22, -32751, -1, 32, 25, -32749, -1, 255, 0, 0, 0};
    s32 *window_field;
    s32 window;
    s32 player = D_0046A5D6[0];
    s32 pad_offset = player * 0xB8;
    u16 flags = *((u16 *)(D_0058664E + pad_offset));
    s32 movement = *((u16 *)(D_00586652 + pad_offset)) | *((u16 *)(D_005866B2 + pad_offset));
    TcbCallback callback;
    window_field = (s32 *)(g_mode_reset_word_004284DC + 0x40C);
    window = *window_field;
    if ((flags & 1) != 0U) {
        func_002BD7D0(0x0004004000040000ULL, 1u << player);
        return;
    }
    if (flags & 0x1000) {
        window = 1;
        *window_field = window;
        goto close;
    }
    if (flags & 0x4000) {
    close:
        discard_node(0x1C4);

        discard_task(0xAC);
        if (window == 0) {
            discard_node(0x1D0);
            discard_task(0xBC);
        } else
            ((CommandList *)second)->entry[1].slot = -1;
        load_commands(second);
        if (COUNT_AT(g_mode_reset_word_004284DC, 0x40C) == 0) {
            func_00145200(0, 0, D_004960D0[0]);
            if (!(D_004960D0[0] <= 0.0f))
                func_00145040(0, 0, 3, 0);
        } else {
            func_00145200(0, 0, D_004960D0[0]);
            if (!(D_004960D0[0] <= 0.0f))
                func_00145040(0, 0, 5, 0);
        }
        callback = func_002C3840;
        task->callback = (callback == 0) ? (0) : (callback);
        return;
    }
    switch (movement & 0x50) {
    case 0x10:

    case 0x40:
        break;

    default:
        return;
    }

    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, 2, 0);
    window ^= 1;
    COUNT_AT(g_mode_reset_word_004284DC, 0x40C) = window;
    ((CommandQuad *)first)->entry[0].parameter = window + 0x5E;
    load_commands(first);
}
