#include "character_animation_state.h"

#include <stdint.h>

extern void func_0021A570(int32_t dispatch_index,
                         const void *request_record);
extern void func_001EA470(int32_t mode, int32_t command,
                         uint32_t selection_mask, void *request_state,
                         float offset, float scale);

/* Target 0x001E3BD0. Queue the selected animation action only while the
 * request timer is negative, then initialize its associated mode-1 state. */
void request_character_animation_event_action(void *character_state)
{
  uint8_t *state = (uint8_t *) character_state;
  if (!((*((const float *) ((const void *) (state + 0x184Cu)))) < 0.0f))
  {
    return;
  }
  {
    struct ActionRequestRecord
    {
      uint8_t unknown_prefix[0x0c];
      int32_t request_kind;
      uint32_t character_context;
      int32_t selector;
      uint8_t unknown_suffix[0x14];
    } request;
    *((float *) ((void *) (state + 0x184Cu))) = *((const float *) ((const void *) (state + 0xcb8u)));
    request.character_context = *((const uint32_t *) ((const void *) (state + 0x1350u)));
    request.selector = (int32_t) (*((const int8_t *) ((const void *) (state + 0x200du))));
    request.request_kind = 1;
    func_0021A570(9, &request);
    func_001EA470(1, 0x20, 0, state + 0x1a80u, 0.0f, 1.0f);
  }
}
