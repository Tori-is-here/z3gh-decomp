#include "common.h"

typedef struct Stream {
    struct Methods *methods;
} Stream;

typedef struct Methods {
    u8 pad_00[0x24];
    s32 (*unknown_24)(Stream *, s32);
} Methods;

typedef struct Object {
    u8 pad_00;
    s8 unknown_01;
    u8 pad_02[0xA];
    s32 unknown_0C;
} Object;

s32 func_0016EEB8(s32, s32);
Stream *func_0016EE78(s32, s32);
s32 func_00170AC0(s32, s32);
void format_deci2_debug_output(const char *, ...);

extern const char D_00418E10[];
extern const char D_00418E30[];
extern const char D_00418E50[];

void func_0015F158(Object *arg0)
{
    s32 file = arg0->unknown_0C;
    s32 pool = func_0016EEB8(file, 0);
    Stream *stream = func_0016EE78(file, 0);
    s32 a = stream->methods->unknown_24(stream, 1);
    s32 b = stream->methods->unknown_24(stream, 0);
    s32 c = func_00170AC0(pool, 1);
    s32 d = func_00170AC0(pool, 0);

    format_deci2_debug_output(D_00418E10, a, b, a + b);
    format_deci2_debug_output(D_00418E30, c, d, c + d);
    c += b;
    format_deci2_debug_output(D_00418E50, arg0->unknown_01, (a + d) + c);
}
