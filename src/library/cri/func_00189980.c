#include "common.h"

typedef struct Interface Interface;
typedef struct Methods {
    void *unknown_00[3];
    void (*unknown_0C)(Interface *);
    void *unknown_10;
    void (*unknown_14)(Interface *);
} Methods;

struct Interface {
    Methods *methods;
};

typedef struct Object {
    u8 pad_00[0x190];
    Interface *unknown_190;
} Object;

void func_00189980(Object *arg0)
{
    Interface *interface = arg0->unknown_190;

    if (interface != NULL)
        interface->methods->unknown_14(interface);
}
