#include "m2c_prelude.h"
#include "vector4.h"
extern s32 g_file_drive_state;
extern f32 D_004280AC;
extern f32 D_004280B0;
extern void func_00137930(s32, Vector4 *, s32, u64, u64);
extern void func_00138610(Vector4 *);
extern void flush_render_packet_batch(void);
void func_00266E60(void)
{
    Vector4 position;
    Vector4 color = {0.15f, 0.0f, 0.0f, 0.85f};
    switch (g_file_drive_state) {
    case 0:
        return;
    case 1:
    case 2:
    case 3:
        func_00137930(0x900, &color, -1, 0x44, 0);
        position.position.x = 0.0f;
        position.position.y = 0.0f;
        position.position.z = 0.0f;
        position.position.w = 1.0f;
        func_00138610(&position);
        position.position.x = D_004280AC;
        position.position.y = D_004280B0;
        func_00138610(&position);
        flush_render_packet_batch();
    }
}
