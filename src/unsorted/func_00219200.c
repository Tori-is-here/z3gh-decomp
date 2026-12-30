#include "m2c_prelude.h"

typedef struct {
    u8 pad0[0x10];
    s32 field10;
    s32 field14;
    s32 field18;
    s32 field1C;
} Args;
typedef struct {
    u8 pad0[0x10];
    void *field10;
    s32 field14;
    s32 field18;
    u8 pad1C[0xC];
    s16 field28;
    s16 field2A;
    s16 field2C;
    s16 field2E;
} Record;
s16 func_00218480(s32);
void *memset_00125858(void *, s32, s32);
void process_atr_track_records(Record *);
void *register_tcb(void (*)(), s32, s32, s32, s32, void *);
extern s32 D_004279D4;
extern s32 g_render_data_base;
extern u8 D_00421318[];
extern void func_00218E00();

void func_00219200(Args *arg0)
{
    void *new_var;
    int new_var2;
    Record sp40;
    void *temp_v0;
    s32 *temp_s0;
    s32 index;
    temp_v0 = register_tcb(func_00218E00, 0, 0x5A00, 0x400, 0x40002, D_00421318);
    if (temp_v0 != 0) {
        memset_00125858(&sp40, 0, 0x30);
        index = arg0->field10;
        new_var = (void *)(g_render_data_base + index * 0x2030 + 0x830);
        sp40.field2E = 0x400;
        sp40.field2C |= -0x8000;
        sp40.field10 = new_var;
        sp40.field18 = arg0->field14;
        sp40.field28 = 7;
        sp40.field2A = func_00218480(arg0->field10);
        process_atr_track_records(&sp40);
        temp_s0 = (s32 *)(((u8 *)temp_v0) + 0x30);
        new_var2 = arg0->field10 * 4;
        *((void **)(new_var2 + D_004279D4 + 0x188)) = temp_v0;
        memset_00125858(temp_s0, 0, 0x10);
        temp_s0[0] = arg0->field10;
        temp_s0[1] = arg0->field14;
        temp_s0[2] = arg0->field1C;
    }
}
