#ifndef DBZ_FIELD_H
#define DBZ_FIELD_H

#include "common.h"

/* A member of a structure whose layout is not known yet: `type` at byte `offset` of what `p` points to.
 * The compiler keeps the offset in the load or store, as it does for a real structure member. With plain
 * pointer arithmetic it may compute the address first. Offset 0 needs a plain cast. */
#define FIELD(p, type, offset) (((struct { s8 before[offset]; type value; } *)(p))->value)

#endif
