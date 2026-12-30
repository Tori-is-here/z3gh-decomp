#include "m2c_prelude.h"
#include "vector4.h"
typedef struct Position { f32 x; f32 y; f32 z; f32 w; } Position;
extern void set_resource_translation_context(u8 *, s32);
extern void func_00135140(s32, u32, Vector4 *, s32, u64, u64);
extern void func_001369C0(const void *, const void *);
extern void flush_render_packet_batch(void);
typedef struct Files { s32 unknown_00; u8 *textures; u8 unknown_08[0x27C]; f32 alpha; } Files;
extern u8 D_00422DF1[][2];
void func_0028AFF0(Files *files, s16 index)
{
    Position position = {0.0f, 0.0f, 0.0f, 1.0f};
    Position coordinate = {0.0f, 0.0f, 1.0f, 0.0f};
    Vector4 color = {1.0f, 1.0f, 1.0f, 0.0f};
    color.color.a = files->alpha;
    set_resource_translation_context(files->textures, 0x7000);
    func_00135140(1, 0x101924, &color, D_00422DF1[index][0], 0x44, 5);
    position.x = 250.0f;
    position.y = 250.0f;
    coordinate.x = 0.005859375f;
    coordinate.y = 0.005859375f;
    func_001369C0(&position, &coordinate);
    position.x = -250.0f;
    coordinate.x = 0.5859375f;
    func_001369C0(&position, &coordinate);
    position.x = 250.0f;
    position.y = -250.0f;
    coordinate.x = 0.005859375f;
    coordinate.y = 0.5859375f;
    func_001369C0(&position, &coordinate);
    position.x = -250.0f;
    coordinate.x = 0.5859375f;
    func_001369C0(&position, &coordinate);
    flush_render_packet_batch();
}
