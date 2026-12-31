#include "m2c_prelude.h"

typedef struct Query {
    s32 record;
    s32 value;
    s32 resource;
    f32 time;
    s32 mode;
    f32 weight;
} Query;

typedef struct Record {
    s32 value;
    u8 unknown_04[0x24];
} Record;

typedef s32 (*Handler)(Query *);

extern s32 func_002D75D0(Query *), func_002D76E0(Query *), func_002D76F0(Query *), func_002D7700(Query *);
extern s32 func_002D7710(Query *), func_002D7810(Query *), func_002D7820(Query *), func_002D7960(Query *);
extern Record D_00576764[];
extern void func_001EA470(s32, s32, f32, s32, f32, s32);

/* Shows one record of the story, through the handler of its kind. */
void func_002D7BB0(s32 record, s32 kind, s32 value)
{
    Handler table[10] = {
        func_002D7960,
        func_002D7820,
        func_002D7810,
        func_002D7710,
        func_002D7700,
        func_002D76F0,
        func_002D76E0,
        0,
        0,
        func_002D75D0,
    };
    Query query;
    Handler handler = table[kind];

    if (handler != 0) {
        query.record = record;
        query.value = value;
        if (handler(&query))
            func_001EA470(0, query.resource, query.time, query.mode, query.weight, D_00576764[record].value);
    } else {
        func_001EA470(0, kind, 0.0f, 0, 1.0f, 0);
    }
}
