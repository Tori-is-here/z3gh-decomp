#include "m2c_prelude.h"

typedef void (*Callback)(void *);
extern Callback jtbl_004279E8[2];
void dispatch_async_read_cleanup_callback_mode(u8 *task)
{
    jtbl_004279E8[*(s16 *)(task + 0x72)](task + 0x20);
}
