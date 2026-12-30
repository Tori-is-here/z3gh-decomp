#ifndef DBZ3_FORMAT_DISPATCH_REGISTRY_H
#define DBZ3_FORMAT_DISPATCH_REGISTRY_H

#include <stdbool.h>

/* Target 0x0012CCB0; runs the registered handler once and marks the block. */
bool dispatch_registered_resource_format(void *resource_block);

#endif
