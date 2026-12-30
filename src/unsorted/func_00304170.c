#include "m2c_prelude.h"

typedef struct {
    u8 reserved[0x30];
    u8 *render_state;
} RenderCallbackContext;

extern void func_003039A0(u8 *state);

void func_00304170(RenderCallbackContext *context)
{
    func_003039A0(context->render_state);
}
