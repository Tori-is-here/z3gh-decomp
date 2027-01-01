#include "m2c_prelude.h"

typedef struct Request {
    u8 unknown_00[0x14];
    s16 unknown_14;
    s16 type;
} Request;

extern void (*D_00421A40[])(Request *);

/* Starts an effect of type 6. */
void func_0021CE50(Request *request)
{
    request->unknown_14 = 0;
    request->type = 6;
    D_00421A40[0](request);
}
