#include "common.h"

typedef enum Mode { MODE_0, MODE_1, MODE_2, MODE_3 } Mode;
typedef struct Frame {
    u8 pad_00[0x40];
    s32 unknown_40;
    s32 unknown_44;
    s32 unknown_48;
    u8 pad_4C[8];
    s32 unknown_54;
} Frame;

typedef struct Info {
    s32 words[10];
    volatile s32 unknown_28;
    s32 unknown_2C;
} Info;

typedef struct Clock {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    void *unknown_0C;
} Clock;

typedef struct Header {
    u8 pad_00[0x18];
    s32 kind;
    u8 pad_1C[0x1C];
    Mode mode;
} Header;

typedef struct Area {
    s32 stream;
    u8 pad_004[0x84];
    s32 unknown_88;
    Header header;
    u8 pad_0C8[0x98];
    Frame *unknown_160;
    s32 unknown_164;
    u8 pad_168[0xDD0];
    u8 unknown_F38[4];
} Area;

typedef struct Counter {
    u8 pad_00[0xC];
    s32 unknown_0C;
    s32 unknown_10;
} Counter;

typedef struct Object {
    u8 pad_0000[0x38];
    s32 unknown_38;
    u8 pad_003C[0x910];
    Clock clock;
    u8 pad_095C[0x30];
    volatile Counter counter;
    u8 pad_09A0[0x12D0];
    s32 area;
    u8 pad_1C74[0x1584];
    u8 timers[8][32];
} Object;

s32 func_00197768(Object *, Header *, Info *, Frame **);
void func_00197F30(s32, void *);
void func_00197A68(Object *);
s64 func_001A62F0(void);
s32 func_0016FCD8(void *, s32, s32);
s32 func_0019A6A0(s32, void *, Info *, Object *);
void func_001A0070(void *, s64);
s32 func_00195968(Object *, s32, s32, s32);
void func_001958E8(Object *, s32);
void func_00198FE0(Frame *);
void func_00198E90(Object *, s32);
void func_00197B80(Object *, Frame *);
void func_00197D10(Object *, Frame *, void *);
void func_00199008(Frame *);
void func_00198FF0(Frame *);
void func_001826A0(s32, s32 *, s32 *);
void func_0019C288(Object *, s32, s32);

s32 func_001974E8(Object *arg0, void *arg1)
{
    Info info;
    Frame *output;
    Area *area = arg0->area;
    Counter *counter = &arg0->counter;
    Header *header = &area->header;
    s64 start;
    Clock *clock;
    s32 stream;
    s32 before;
    s32 used;
    s32 result;
    s32 status;
    Frame *frame;

    clock = &arg0->clock;
    stream = area->stream;
    if (func_00197768(arg0, header, &info, &output) != 0)
        return 0;
    func_00197F30(output->unknown_54, area->unknown_F38);
    func_00197A68(arg0);
    start = func_001A62F0();
    before = func_0016FCD8(arg1, 0, 1);
    result = func_0019A6A0(stream, arg1, &info, arg0);
    used = func_0016FCD8(arg1, 0, 1) - before;
    func_001A0070(arg0->timers[header->kind], func_001A62F0() - start);
    counter->unknown_0C += info.unknown_28;
    counter->unknown_10 += info.unknown_2C;
    status = func_00195968(arg0, result, used, 0xFF000F06);
    func_001958E8(arg0, used);
    if (status != 0) {
        func_00198FE0(output);
        return status;
    }
    if (used > 0) {
        func_00198E90(arg0, 0);
        func_00197B80(arg0, output);
        func_00197D10(arg0, output, arg1);
        frame = output;
        frame->unknown_48 = area->unknown_88;
        frame->unknown_40 = info.unknown_28;
        frame->unknown_44 = info.unknown_2C;
        if (header->mode != 3 && area->unknown_160 == 0)
            area->unknown_160 = frame;
        else
            area->unknown_160 = 0;
        area->unknown_164 = 0;
        if (area->unknown_160 == 0) {
            if (arg0->unknown_38 == 3 && (header->kind == 1 || header->kind == 2))
                func_00199008(frame);
            else
                func_00198FF0(frame);
            func_001826A0(stream, &clock->unknown_08, (s32 *)&clock->unknown_0C);
            *(s32 *)&area->pad_004[0x80] = 0;
        }
        func_0019C288(arg0, 1, header->kind);
    } else {
        if (area->unknown_160 == 0)
            func_00198FE0(output);
    }
    return 0;
}
