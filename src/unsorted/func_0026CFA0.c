#include "m2c_prelude.h"

void func_0026C1B0(void *);
void func_00294360(void);
void func_002BD700(void);
void func_002C84C0(s32);
void release_file_request(void *, s32);
void release_pool_block(void *);
void retire_tcb_record(void *);

typedef struct {
  void *f0;
  void *f4;
  void *f8;
  void *fC;
  void *f10; void *f14; void *f18;
} Obj;

extern Obj *g_mode_reset_word_00428388;

void func_0026CFA0(void)
{
    Obj *o = g_mode_reset_word_00428388;
    void *v;
    void *s;
    if (o != 0) {
        v = o->f18;
        if (v != 0) {
            s = *((void **)(((s8 *)v) + 0x30));
            func_002C84C0(*((s32 *)(((s8 *)s) + 0x58)));
            func_0026C1B0(s);
            release_pool_block(s);
            retire_tcb_record(o->f18);
        }
        if (o->fC != 0)
            release_pool_block(o->fC);
        if (o->f0 != 0)
            release_file_request(o->f0, 0);
        if (o->f10 != 0)
            release_pool_block(o->f10);
        if (o->f4 != 0) {
            release_file_request(o->f4, 0);
        }
        if (o->f14 != 0)
            release_pool_block(o->f14);
        if (o->f8 != 0)
            release_file_request(o->f8, 0);
        release_pool_block(o);
        g_mode_reset_word_00428388 = 0;
        func_002BD700();
        func_00294360();
    }
}
