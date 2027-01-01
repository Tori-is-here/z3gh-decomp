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
    void *decoder;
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

void adxt_stop(Adxt *);
void func_001500A0(s32, s32);
void func_001555F8(const char *, const char *);
void func_00155770(s32, s32, char *, s32);
void func_00159D00(s32, s32);
void func_00159DE0(s32, s32);
void func_00159DF8(s32, s32);
void func_00159E10(s32, s32);
void func_00159E58(s32, s32);
void func_00159F40(s32, s32);
void func_00159F50(s32, s32);
s32 func_0015A218(void *);
void func_0015A270(void *, s32);
void func_0015B1D8(void *, void (*)(Adxt *), Adxt *);
void func_0015B1E8(void *, s32);
void func_0015B1F8(void *, s32);
void func_0015B208(void *, s32);
s32 func_0015B218(void *);
s32 func_0015B230(void *);
s32 func_0015B248(void *);
s32 func_0015B260(void *);
s32 func_0015B278(void *);
s32 func_0015B2A8(void *);
s32 func_0015B2D8(void *);
s32 func_0015B308(void *);
void func_0015B350(void *);
s32 func_0015B368(void *);
s32 func_0015B398(void *);
s32 func_0015B4D0(void *);
s32 func_0015E150(s32);
void func_0015E308(s32, void (*)(Adxt *), Adxt *);
void func_0015E318(s32, s32);
void func_0015F978(Adxt *, s32, s32, s32, s32);
void func_00160E68(Adxt *, s32, s32);
void func_00160E70(Adxt *, s32 *, s32 *);
void func_00161A60(Adxt *);

extern void (*D_003C79B0)(Adxt *, s32, s32, s32);
extern const char D_00419710[];

void adxt_eos_entry(Adxt *);
void func_00161780(Adxt *);
void func_00161C28(Adxt *);

void func_00161F10(Adxt *arg0)
{
    char text[32];
    void *decoder = arg0->decoder;
    s32 first;
    s32 second;
    s32 loops;
    s32 rate;
    s32 channels;
    s32 bits;
    s32 count;
    s32 sector = 2048;

    first = 0;
    second = 0;
    arg0->unknown_A8 = 0;
    if ((u8)arg0->mode < 2 && arg0->unknown_AC == 1) {
        if (func_0015E150(arg0->stream) == 2)
            return;
        if (arg0->ring != 0)
            arg0->ring->methods->reset(arg0->ring);
        func_0015F978(arg0, arg0->unknown_B4, arg0->unknown_B8, arg0->unknown_BC, arg0->unknown_C0);
        arg0->unknown_AC = 0;
    }
    if (func_0015A218(decoder) != 2)
        return;
    channels = func_0015B248(decoder);
    if (arg0->channels < channels) {
        func_00155770(channels, arg0->channels, text, 16);
        func_001555F8(D_00419710, text);
        adxt_stop(arg0);
        return;
    }
    rate = func_0015B230(decoder);
    loops = func_0015B2D8(decoder);
    if (loops > 0)
        arg0->unknown_48 = rate / arg0->rate * 3;
    else
        arg0->unknown_48 = rate / arg0->rate * 3 / 2;
    count = func_0015B278(decoder) * 2;
    arg0->unknown_48 = (arg0->unknown_48 + count) / count * count;
    func_0015A270(decoder, arg0->unknown_48);
    if (loops > 0) {
        if (arg0->mode == 2) {
            arg0->unknown_50 = 0;
        } else {
            s32 end = func_0015B368(decoder);
            arg0->unknown_50 = sector - end % sector;
            arg0->unknown_50 = arg0->unknown_50 % sector;
            arg0->unknown_8C = (end + sector - 1) / sector;
            func_0015E318(arg0->stream, arg0->unknown_8C);
            func_0015E308(arg0->stream, adxt_eos_entry, arg0);
        }
        func_0015B350(decoder);
        arg0->unknown_90 = func_0015B308(decoder);
        func_0015B1E8(decoder, arg0->unknown_90);
        func_0015B208(decoder, 0);
        func_0015B1F8(decoder, 0);
        func_0015B1D8(decoder, func_00161780, arg0);
    } else {
        if (arg0->stream != 0)
            func_0015E318(arg0->stream, 0x7FFFFFFF);
        func_0015B1E8(decoder, func_0015B2A8(decoder));
        func_0015B208(decoder, 0);
        func_0015B1F8(decoder, 0);
        func_0015B1D8(decoder, func_00161C28, arg0);
    }
    rate = func_0015B230(decoder);
    channels = func_0015B248(decoder);
    bits = func_0015B2A8(decoder);
    func_00159E58(arg0->output, func_0015B260(decoder));
    func_00159DF8(arg0->output, rate);
    func_00159DE0(arg0->output, channels);
    func_00159F40(arg0->output, bits);
    func_00159E10(arg0->output, arg0->volume + func_0015B398(arg0->decoder));
    func_00160E70(arg0, &first, &second);
    if (first != 0 || second != 0)
        func_00160E68(arg0, first, second);
    func_00161A60(arg0);
    if (arg0->unknown_74 != 0)
        func_001500A0(arg0->unknown_74, rate);
    if (func_0015B218(decoder) == 2)
        func_00159F50(arg0->output, func_0015B4D0(decoder));
    func_00159D00(arg0->output, 1);
    if (D_003C79B0 != 0)
        D_003C79B0(arg0, rate, channels, bits);
    arg0->state = 2;
}
