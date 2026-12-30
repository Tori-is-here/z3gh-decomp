typedef struct { float x, y, z, w; } Vec4;
typedef unsigned __int128 Block;
typedef struct { Block b, c; } Pair;
typedef struct { Vec4 a; Pair pair; Vec4 d, e; } RenderStateRecord;
extern RenderStateRecord *D_004282C0;
extern unsigned int D_004282C8;
void push_render_state_record(const RenderStateRecord *source)
{
    RenderStateRecord *current;
    if (!source) source = D_004282C0;
    current = D_004282C0;
    D_004282C0 = current + 1;
    current[1].a = source->a;
    current[1].pair = source->pair;
    current[1].d = source->d;
    current[1].e = source->e;
    D_004282C8++;
}
