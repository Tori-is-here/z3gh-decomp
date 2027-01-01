#include "m2c_prelude.h"

extern void (*D_00421D70[])(void *);

/* Calls the function for an action with the data it works on. */
void dispatch_character_action_callback(s32 action, void *data)
{
    D_00421D70[action](data);
}
