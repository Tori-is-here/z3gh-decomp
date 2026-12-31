#include "m2c_prelude.h"
#include "vector4.h"

typedef unsigned __int128 Block;
typedef struct Pair {
    Block first;
    Block second;
} Pair;
typedef struct RenderStateRecord {
    Vector4 color;
    Pair pair;
    f32 values[8];
} RenderStateRecord;
extern RenderStateRecord *D_004282C0;

static inline void set_color(RenderStateRecord *record)
{
    Vector4 color = {{0.0f, 0.0f, 0.0f, 1.0f}};

    record->color = color;
}

static inline void set_two(RenderStateRecord *record)
{
    set_color(record);
    {
        s8 pair[32] = {0, 0, -128, 63, 0, 0, -128, 63, 0, 0, -128, 63, 0, 0, -128, 63};

        record->pair = *(Pair *)pair;
    }
}

void load_default_render_state_record(RenderStateRecord *record)
{
    if (record == 0)
        record = D_004282C0;
    set_two(record);
    {
        s8 vectors[32] = {0, 0, -128, 63, 0, 0, -128, 63, 0, 0, -128, 63, 0, 0, -128, 63};

        record->values[0] = ((f32 *)vectors)[0];
        record->values[1] = ((f32 *)vectors)[1];
        record->values[2] = ((f32 *)vectors)[2];
        record->values[3] = ((f32 *)vectors)[3];
        record->values[4] = ((f32 *)vectors)[4];
        record->values[5] = ((f32 *)vectors)[5];
        record->values[6] = ((f32 *)vectors)[6];
        record->values[7] = ((f32 *)vectors)[7];
    }
}
