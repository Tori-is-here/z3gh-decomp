#include "m2c_prelude.h"
#include "task_callback.h"

void func_00134600(s32, s32);
void func_002FB130(void *);
s16 func_002FF810(s32);
void func_002FF820(s32);
void append_render_queue_record(s32);
void flush_render_queue_records(void);
void set_resource_translation_context(s32, s32);
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void *D_0042854C;
extern void func_002FBD40();

typedef struct {
  u8 pad0[4];
  s32 recs[0x44];
  s32 f114;
  u8 pad118[0x14];
  u16 ids[0x24];
  u8 f174;
} Obj;

void func_002FBC10(void *arg0)
{
    Obj *o = *((Obj **)(((s8 *)arg0) + 0x30));
    void *s0 = D_0042854C;
    s32 i;
    s32 a;
    flush_render_queue_records();
    func_00134600(0, 0);
    a = *((s32 *)(((s8 *)s0) + 0x10));
    D_004282F8 = a;
    D_00428300 = 0x5000;
    D_004282FC = 0;
    set_resource_translation_context(a, 0x5000);
    D_00427EB8 = 0;
    func_002FB130(o);
    if (o->f174 < 5) {
        for (i = 0; i < 0x24; i++) {
            if (o->ids[i] != 0xFFFF) {
                append_render_queue_record(o->recs[i]);
            }
        }
    }
    flush_render_queue_records();
    func_00134600(0, 0);
    if (func_002FF810(o->f114) != 4) {
        return;
    }
    func_002FF820(o->f114);
    o->f114 = 0;
    set_task_callback(arg0, func_002FBD40);
}
