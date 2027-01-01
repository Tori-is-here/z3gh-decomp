#include "m2c_prelude.h"

typedef struct Request {
    u8 unknown_00[0x14];
    s16 unknown_14;
    s16 type;
} Request;

extern void (*D_00421A44[])(Request *);

/* Starts an effect of type 5. */
void func_0021CE70(Request *request)
{
    request->unknown_14 = 0;
    request->type = 5;
    D_00421A44[0](request);
}
