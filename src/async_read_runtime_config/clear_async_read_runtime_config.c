#include "async_read_runtime_config.h"

#include <string.h>

/* Target 0x0021D300. Clear the 0x80-byte state selected by the async-read
 * runtime's global context pointer and return memset's destination. */
void *clear_async_read_runtime_config(void)
{
    return memset(g_async_read_runtime_config_pointer_00427A00, 0, 0x80u);
}

/* Target 0x0021D310. Reset the state, then install defaults in its two
 * adjacent 0x30-byte profiles. The remaining state bytes stay zero. */
void *initialize_async_read_runtime_config_defaults(void);
