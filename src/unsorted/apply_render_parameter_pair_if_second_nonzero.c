#include "render_object_parameter.h"

extern void update_motion_parameter_sets(uint32_t object_address, uint32_t reset_mode);
extern void apply_motion_object_blend(uint32_t object_address,
                         float first_value,
                         float second_value);

void apply_render_parameter_pair_if_second_nonzero(uint32_t object_address, float first_value, float second_value)
{
  if (second_value != 0.0f)
  {
    update_motion_parameter_sets(object_address, 0);
    apply_motion_object_blend(object_address, first_value, second_value);
  }
}
