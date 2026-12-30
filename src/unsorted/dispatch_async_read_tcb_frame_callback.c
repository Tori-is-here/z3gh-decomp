#include "m2c_prelude.h"

typedef void (*Callback)(void *);
extern Callback jtbl_004279F8[2];
void dispatch_async_read_tcb_frame_callback(u8 *task)
{
    u8 *request = *(u8 **)(task + 0x30);
    jtbl_004279F8[*(s16 *)(request + 0x52)](request);
}
