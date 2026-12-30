#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"
extern void func_00137320(s32, s32, Vector4 *, s32, u64, u64);
extern void func_00138610(Vector4 *);
extern void flush_render_packet_batch(void);
typedef struct Object { u8 unknown_00[0x34]; f32 alpha; } Object;
typedef struct Mode { u8 unknown_00[0x40]; Object *object; } Mode;
extern Mode *D_00428554;
void func_00309FC0(f32 y, f32 left, f32 right)
{
    if (y >= -5.0f && y <= 805.0f) {
        if (left > right) {
            f32 old = right;
            right = left;
            left = old;
        }
        if (right >= -5.0f && left <= 605.0f) {
            Vector4 position;
            vu_clear(&position);
            position.position.x = y - 2.5f;
            position.position.y = left;
            {
            Vector4 color = {0.0f, 0.0f, 0.0f, 1.0f};
            color.v[3] = D_00428554->object->alpha;
            func_00137320(1, 0x910, &color, -1, 0x44, 0);
            func_00138610(&position);
            position.position.x += 5.0f;
            func_00138610(&position);
            position.position.y = right;
            position.position.x -= 5.0f;
            func_00138610(&position);
            position.position.x += 5.0f;
            func_00138610(&position);
            }
            flush_render_packet_batch();
        }
    }
}
