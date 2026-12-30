#include "character_cloth_render.h"
#include "character_cloth_component.h"
#include "render_state_helpers.h"
#include "vu_matrix_state.h"
#include <stdint.h>

extern unsigned char g_mode_vu_render_state_context_003A7000[];
extern void set_render_dispatch_mode(int32_t enabled);
extern void func_00135140(int32_t a0, uint32_t a1, int32_t a2,
                         uint32_t a3, uint64_t a4, int32_t a5);
extern void emit_render_packet_state(int32_t continuation);
extern void func_00136DC0(const void *upper_vertex, const void *lower_vertex);
extern void flush_render_packet_batch(void);

typedef struct ClothGridLayout {
    uint8_t pad00[0x54];
    const uint8_t *vertex_records;
    uint8_t pad58[0x14];
    int16_t vertex_columns;
    int16_t vertex_rows;
} ClothGridLayout;

void draw_character_cloth_grid(const CharacterClothRenderData *input)
{
    const ClothGridLayout *cloth = (const ClothGridLayout *)input;
    int32_t width, rows, column, row;
    if (cloth == 0) return;
    push_vu_register_state(g_mode_vu_render_state_context_003A7000);
    width = cloth->vertex_columns;
    rows = cloth->vertex_rows;
    set_render_dispatch_mode(1);
    for (row = 0; row < rows - 1; ++row) {
        if (row != 0) {
            emit_render_packet_state(-1);
        } else {
            func_00135140(1, 0x00800200, 0, -1, 0, 0);
        }
        for (column = 0; column < width; ++column) {
            func_00136DC0(
                cloth->vertex_records + ((column + cloth->vertex_columns * row) << 7),
                cloth->vertex_records + ((column + cloth->vertex_columns * (row + 1)) << 7));
        }
    }
    flush_render_packet_batch();
    set_render_dispatch_mode(0);
    pop_vu_register_states(1u);
}
