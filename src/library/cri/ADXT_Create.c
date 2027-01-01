#include "common.h"

typedef struct Ring Ring;
typedef struct RingMethods {
    u8 unknown_00[0x14];
    void (*reset)(Ring *);
} RingMethods;

struct Ring {
    RingMethods *methods;
};

typedef struct Adxt {
    s8 used;
    s8 state;
    s8 mode;
    s8 channels;
    s32 decoder;
    s32 stream;
    s32 output;
    Ring *ring;
    s32 unknown_14;
    Ring *rings[2];
    u8 *work;
    s32 work_size;
    s32 extra;
    u8 *samples;
    s32 sample_count;
    s32 stride;
    s32 rate;
    s16 unknown_3C;
    s16 unknown_3E;
    s16 volume;
    s16 pan[2];
    s16 unknown_46;
    s32 unknown_48;
    u8 unknown_4C[4];
    s32 unknown_50;
    s32 unknown_54;
    s32 unknown_58;
    s32 unknown_5C;
    s16 unknown_60;
    s32 unknown_64;
    s16 unknown_68;
    s16 unknown_6A;
    s8 unknown_6C;
    s8 unknown_6D;
    u8 unknown_6E[4];
    s8 unknown_72;
    s32 unknown_74;
    u8 unknown_78[0x10];
    s32 unknown_88;
    s32 unknown_8C;
    s32 unknown_90;
    s32 unknown_94;
    u8 unknown_98[0x10];
    s32 unknown_A8;
    s8 unknown_AC;
    u8 *unknown_B0;
    s32 unknown_B4;
    s32 unknown_B8;
    s32 unknown_BC;
    s32 unknown_C0;
} Adxt;

void ADXERR_CallErrFunc1(const char *);
void ADXT_Destroy(Adxt *);
void func_00153988(void);
void func_001539A0(void);
s32 func_00159C80(Ring **, s32);
s32 func_0015A038(Ring *, s32, Ring **);
s32 func_0015DF68(Ring *, s32);
void func_00160FF0(Adxt *, s32);
s32 func_0016ACF8(Ring *);
void func_0016AE50(s32, s32);
Ring *func_0016F5A0(u8 *, s32, s32);
void *memset(void *, s32, u32);

extern Adxt D_003BB418[];
extern s32 D_003C7964;
extern const char D_00418E68[];
extern const char D_00418E90[];

Adxt *ADXT_Create(s32 arg0, u8 *arg1, s32 arg2)
{
    s32 i;
    s32 slot;
    Adxt *adxt;
    u8 *samples = (u8 *)(((u32)arg1 + 63) & ~63);
    s32 size = arg2 - (samples - arg1);

    if (arg0 < 0 || !arg1 || arg2 < 0) {
        ADXERR_CallErrFunc1(D_00418E68);
        return 0;
    }
    for (slot = 0; slot < 16; slot++) {
        if (!D_003BB418[slot].used)
            break;
    }

    if (slot == 16) {
        ADXERR_CallErrFunc1(D_00418E90);
        return 0;
    }
    adxt = &D_003BB418[slot];
    memset(adxt, 0, sizeof(Adxt));
    adxt->channels = arg0;
    adxt->work = samples + arg0 * 0x40C0;
    adxt->samples = samples;
    adxt->work_size = (size - arg0 * 0x40C0 - 0x124) / 2048 * 2048;
    adxt->extra = 0x24;
    adxt->sample_count = 0x2000;
    adxt->unknown_14 = 0;
    adxt->unknown_B0 = adxt->extra + adxt->work_size + adxt->work;
    adxt->stride = 0x2060;
    adxt->ring = func_0016F5A0(adxt->work, adxt->work_size, adxt->extra);
    if (!adxt->ring) {
        ADXT_Destroy(adxt);
        return 0;
    }
    adxt->stream = func_0015DF68(adxt->ring, 0);
    if (!adxt->stream) {
        ADXT_Destroy(adxt);
        return 0;
    }
    for (i = 0; i < arg0; i++) {
        adxt->rings[i] = func_0016F5A0(adxt->samples + adxt->stride * (i * 2), adxt->sample_count * 2,
                                       (adxt->stride - adxt->sample_count) * 2);
        if (!adxt->rings[i]) {
            ADXT_Destroy(adxt);
            return 0;
        }
    }

    adxt->decoder = func_0015A038(adxt->ring, arg0, adxt->rings);
    if (!adxt->decoder) {
        ADXT_Destroy(adxt);
        return 0;
    }
    adxt->output = func_00159C80(adxt->rings, arg0);
    if (!adxt->output) {
        ADXT_Destroy(adxt);
        return 0;
    }
    adxt->unknown_94 = func_0016ACF8(adxt->ring);
    if (!adxt->unknown_94) {
        ADXT_Destroy(adxt);
        return 0;
    }
    func_0016AE50(adxt->unknown_94, adxt->stream);
    func_00153988();
    adxt->rate = D_003C7964;
    adxt->unknown_3C = adxt->work_size / 2048;
    adxt->unknown_3E = adxt->unknown_3C * 0.85f;
    adxt->volume = 0;
    for (i = 0; i < arg0; i++)
        adxt->pan[i] = -128;

    adxt->unknown_46 = 0;
    adxt->unknown_6C = 1;
    adxt->unknown_54 = 0;
    adxt->unknown_58 = 0;
    adxt->unknown_5C = 0;
    adxt->unknown_60 = 0;
    adxt->unknown_64 = 0;
    adxt->unknown_68 = 0;
    adxt->unknown_6A = 0;
    adxt->unknown_6D = 1;
    adxt->unknown_72 = 0;
    adxt->unknown_88 = 0;
    func_00160FF0(adxt, 0);
    adxt->used = 1;
    func_001539A0();
    return adxt;
}
