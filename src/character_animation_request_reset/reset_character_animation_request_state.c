#include "character_animation_state.h"

#include <stdint.h>

extern void func_0021A570(int32_t dispatch_index,
                         const void *request_record);
extern void func_00145710(void *request_state);

/* Target 0x001E3B60. Reset request flags and dispatch the deferred action
 * request unless the state already carries a negative request timer. */
void reset_character_animation_request_state(void *character_state)
{
  uint8_t *state = (uint8_t *) character_state;
  state[0x2001u] = 0;
  if ((*((const float *) ((const void *) (state + 0x184Cu)))) < 0.0f)
  {
    state[0x2002u] = 0;
    return;
    state[0x2001u] = 0;
    state[0x2002u] = 0;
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
    *((float *) ((void *) (state + 0x184Cu))) = -1.0f;
    request.character_context = *((const uint32_t *) ((const void *) (state + 0x1350u)));
    request.selector = (int32_t) (*((const int8_t *) ((const void *) (state + 0x200du))));
    request.request_kind = 2;
    func_0021A570(9, &request);
    func_00145710(state + 0x1a80u);
  }
}
