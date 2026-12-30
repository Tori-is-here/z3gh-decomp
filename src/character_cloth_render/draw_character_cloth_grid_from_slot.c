#include "character_cloth_render.h"
#include "character_cloth_component.h"
#include "render_state_helpers.h"
#include "vu_matrix_state.h"

#include <stdint.h>

/* These helpers manage the target's graphics/primitive state. Their exact
 * engine-level names remain unknown, so their original addresses are kept. */
extern void set_render_dispatch_mode(int32_t enabled);
extern void func_00135140(int32_t a0, uint32_t a1, int32_t a2,
                         uint32_t a3, uint64_t a4, int32_t a5);
extern void emit_render_packet_state(int32_t continuation);
extern void func_00136DC0(const void *upper_vertex, const void *lower_vertex);
extern void func_00136710(const void *vertex, const void *normal,
                         const void *texture_coordinate);
extern void flush_render_packet_batch(void);
extern void set_resource_translation_context(const void *resource_header,
                                             uint32_t relocated_base);
extern void FUN_old_001339B0(const void *render_parameter_block);
extern void set_global_float_quad(float x, float y, float z, float w);

/* Target 0x001D25B0 (2004 release). Draws the base cloth surface and conditionally performs
 * a second state-controlled draw. The state words are retained as values;
 * their GS protocol-level names remain unresolved. */
void draw_character_cloth_component(CharacterClothComponent *component);

/* Target 0x001D2650. This is a separate configured surface path from the
 * simpler 0x001D2510 renderer. The two render words stay opaque because their
 * full GS protocol meaning is not established. */
void draw_character_cloth_grid_configured_surface(
    const CharacterClothRenderData *cloth);

/* Target 0x001D2510. The vertex records are transformed and emitted in
 * adjacent row pairs; width/height are signed halfwords from the descriptor. */
void draw_character_cloth_grid(const CharacterClothRenderData *cloth);

/* Target 0x001D34E0. This small caller adapter receives a pointer slot and
 * forwards its pointee to the cloth-grid renderer when the slot exists. */
void draw_character_cloth_grid_from_slot(const CharacterClothRenderData *const *cloth_slot)
{
    if (cloth_slot != 0) {
        draw_character_cloth_grid(*cloth_slot);
    }
}
