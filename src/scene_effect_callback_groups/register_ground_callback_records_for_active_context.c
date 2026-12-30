typedef signed int s32;
typedef unsigned char u8;
typedef signed char s8;
extern s32 D_004D27D4[];
extern s32 D_004D27E0[];
extern char D_00420F00[];
extern void func_001F6850(void);
extern void func_001F69E0(void);
extern u8 *register_priority_ordered_record(s32, void *, void *, void (*)(void), void (*)(void));
typedef struct Inner { u8 pad[0x10]; s32 count; u8 pad14[8]; s8 *arr; } Inner;
typedef struct {
    s8 pad_0[0x4];
    u8 *unk_4;
} S_ctx;

void register_ground_callback_records_for_active_context(void)
{
    S_ctx *ctx;
    s32 i;
    u8 *entry;
    s32 offset;
    u8 *nested;
    u8 *record;
    s32 flags;
    Inner *v;
    s32 k;
    s8 *q;
    ctx = (S_ctx *)(*D_004D27D4 + *D_004D27E0 * 0x24);
    i = 0;
    if (i < *((s32 *)(ctx->unk_4 + 0x80))) {
        offset = 0;
        do {
            entry = *((u8 **)(*D_004D27D4 + *D_004D27E0 * 0x24 + 0xC)) + offset;
            nested = *((u8 **)(entry + 4));
            {
                s32 j;
                u8 *p;
                j = 0;
                if (j < *((s32 *)(nested + 4))) {
                    p = nested;
                    do {
                        *((s32 *)(p + 8)) = 0;
                        j++;
                        p += 8;
                    } while (j < *((s32 *)(nested + 4)));
                }
            }
            record =
                register_priority_ordered_record(0x80000000, D_00420F00, entry, func_001F6850, func_001F69E0);
            *((s32 *)(record + 0x20)) &= ~0x10;
            *((s32 *)(record + 0x20)) |= 0x10;
            v = *(*((Inner ***)(*(*((u8 ***)(entry + 4))) + 0x1C)));
            flags = 0;
            if (v != 0) {
                k = 0;
                if (k < v->count) {
                    q = v->arr;
                    do {
                        if (*q == 0x58)
                            flags |= 0x200;
                        k++;
                        q += 0x20;
                    } while (k < v->count);
                }
            }
            *((s32 *)(record + 0x20)) &= ~flags;
            *((s32 *)(record + 0x20)) |= flags;
            i++;
            offset += 0x20;
        } while (i < *((s32 *)(ctx->unk_4 + 0x80)));
    }
}
