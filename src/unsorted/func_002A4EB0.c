#include "m2c_prelude.h"

/* Tells whether a loader has nothing left to wait for. */

typedef struct Request {
    u8 unknown_00[4];
    s16 state;
} Request;

typedef struct Loader {
    void *context;
    u8 unknown_004[0x29C];
    Request *request;
} Loader;

extern s32 is_character_resource_context_ready(void *);

static inline s32 is_done(Request *request)
{
    return request->state == 3;
}

s32 func_002A4EB0(Loader *loader)
{
    if (!loader)
        return 1;
    if (!loader->request)
        return 1;
    if (is_character_resource_context_ready(loader->context) && is_done(loader->request))
        return 1;
    return 0;
}
