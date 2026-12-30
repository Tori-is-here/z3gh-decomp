#include "m2c_prelude.h"

typedef struct Name { s16 minor, major; } Name;
typedef struct Entry { Name *parts[16]; u16 marks; u8 unknown_42[4]; u16 flags; } Entry;
s32 func_0031E1F0(Entry *a, Entry *b)
{
    s32 i;

    if (a->flags & 2) {
        if (!(b->flags & 2))
            return 1;
    } else if (b->flags & 2) {
        return -1;
    }
    for (i = 0; i < 16; i++) {
        Name *x = a->parts[i];
        Name *y;

        if (!x && !b->parts[i])
            return 0;
        if (!x)
            return -1;
        y = b->parts[i];
        if (!y)
            return 1;
        if (a->marks & (1 << i))
            return -1;
        if (b->marks & (1 << i))
            return 1;
        if (x->major < y->major)
            return -1;
        if (x->major > y->major)
            return 1;
        if ((a->flags & 1) && !(b->flags & 1))
            return 1;
        if (!(a->flags & 1) && (b->flags & 1))
            return -1;
        if (x->minor < y->minor)
            return -1;
        if (x->minor > y->minor)
            return 1;
    }
    return 0;
}
