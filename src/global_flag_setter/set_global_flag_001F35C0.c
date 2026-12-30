#include <stdint.h>

/* Shared word at 0x004281E8; its subsystem meaning remains unresolved. */
extern volatile uint32_t global_flag_004281E8;

/* Address 0x001F35C0. */
void set_global_flag_001F35C0(void)
{
    global_flag_004281E8 = 1;
}
