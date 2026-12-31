#include "m2c_prelude.h"
#include "common.h"

typedef struct S0 {
    u8 pad0[0x30];
    u8 f30;
    u8 f31;
    u8 f32;
    u8 f33;
    u8 f34;
    u8 f35;
    s16 f36;
    s32 f38;
    s32 f3C;
    u8 pad1[0x10];
    s32 f50;
} S0;
typedef struct tcb_record tcb_record;
typedef void (*TcbCallback)(tcb_record *);
typedef void (*McCallback)();
struct tcb_record {
    char name[16];
    u32 match_mask;
    u32 match_value;
    u32 priority;
    TcbCallback frame_callback;
};
typedef struct {
    u8 status;
    u8 second;
    u8 minute;
    u8 hour;
    u8 reserved;
    u8 day;
    u8 month;
    u8 year;
} Clock;
extern s32 func_0031F3C0(s32, s32, s32);
extern void func_001F2510(u8 *);
extern void func_001F2650();
extern void func_001F2B90(u8 *, u8 *);
extern void func_0028DFB0(s32);
extern u32 advance_pseudorandom_state(s32);
extern void *allocate_pool_block(u32 size, int allocation_class, char *source_name, u32 source_tag);
extern void initialize_runtime_context(void *);
extern tcb_record *register_tcb(TcbCallback, TcbCallback, u32, u32, u32, const char *);
extern s32 func_00119B48(Clock *);
extern char D_00422FC8[];
extern const char D_00423078[];
extern const char D_00423068[];
extern const char D_00423058[];
extern u32 D_00427C58;
extern s32 D_004283D0;
extern s32 D_004283D8;
extern s32 D_004283DC;
extern Clock D_004283E0;
extern u8 D_004283E1;
extern u8 D_004283E2;
extern u8 D_004283E3;
extern u8 D_004283E5;
extern u8 D_004283E6;
extern u8 D_004283E7;
extern s32 D_004283E8;
extern s32 D_004283EC;
extern s32 D_004283F4;
extern s32 D_004283FC;
extern s32 D_00428400;
extern s32 D_00428404;
extern s32 D_00428408;
extern u8 *D_00428410;
extern u8 *D_00428424;
extern s32 D_00428428;
extern s32 D_00428420;
extern s32 D_0042842C;
extern s32 D_00428430;
extern f32 D_00428434;
extern tcb_record *D_0042843C;
extern tcb_record *D_00428440;
extern McCallback D_00428444;
extern S0 *D_00428450;
extern u8 D_0046A5B0[];
extern s8 D_0046A5D7[];
extern u128 D_0046A630[];
extern void func_0028E970(u8 *);
extern void func_0028EAE0(u8 *);
extern void func_0028F570(u8 *);
extern void func_0028FAD0(u8 *);
extern void func_0028FC50(u8 *);
extern void func_002911E0(tcb_record *);
extern void func_002912F0(u8 *);
extern void func_00293860(tcb_record *);
extern void func_00294200(void *);
extern void func_00294320(void);
static inline void set_callback(tcb_record *task, TcbCallback callback)
{
    task->frame_callback = callback == 0 ? 0 : callback;
}

s32 func_002943F0(s32 mode, s32 descriptor, s32 slot, u8 *buffer, s32 page_a, s32 page_b, s32 page_c,
                  void *profile_key, s32 options)
{
    if (D_00427C58 != (u32)-1) {
        return 0;
    }
    switch (mode) {
    case 0:
        if ((u64)D_0046A630[0] != 0) {
            D_0042843C = register_tcb((TcbCallback)func_00294200, 0, 0xE000, 1, 0x10000, D_00423078);
            D_00428440 = register_tcb((TcbCallback)func_00294320, 0, 0xDFFF, 1, 0x10000, D_00423068);
            func_0028DFB0(0);
            D_00428444 = &func_002912F0;
            D_004283F4 = 1;
        } else {
            if (func_0031F3C0(0, 0, 1) != 0) {
                return 0;
            }
            D_00428450 = (S0 *)allocate_pool_block(0xD6C0, 0, D_00422FC8, 0x21C);
            initialize_runtime_context(D_0046A5B0);
            func_001F2B90((u8 *)D_00428450, D_0046A5B0);
            D_00428450->f30 = (u8)D_004283E7;
            D_00428450->f31 = (u8)D_004283E6;
            D_00428450->f32 = (u8)D_004283E5;
            D_00428450->f33 = (u8)D_004283E3;
            D_00428450->f34 = (u8)D_004283E2;
            D_00428450->f35 = (u8)D_004283E1;
            D_00428450->f36 = advance_pseudorandom_state(D_004283E1 & 0x1F);
            D_00428450->f38 = advance_pseudorandom_state(D_004283E2 & 0x1F);
            D_00428450->f3C = advance_pseudorandom_state(D_004283E5 & 0x1F);
            D_00428450->f50 = 0;
            func_001F2650(D_00428450, &D_004283E0);
            func_001F2510((u8 *)D_00428450);
            buffer = (u8 *)D_00428450;
            D_00428404 = 0;
            D_00428408 = 0;
            D_0042843C = register_tcb((TcbCallback)func_002911E0, 0, 0xE000, 1, 0x10000, D_00423078);
            D_00428440 = register_tcb((TcbCallback)func_00294320, 0, 0xDFFF, 1, 0x10000, D_00423068);
            func_0028DFB0(0x20);
        }
        D_00428400 = 0;
        D_004283D0 = 0;
        D_004283EC = 0;
        D_00428420 = 0;
        break;

    case 3:
        func_00119B48(&D_004283E0);

    case 1:
        if ((u64)D_0046A630[0] != 0) {
            D_0042843C = register_tcb((TcbCallback)func_00294200, 0, 0xE000, 1, 0x10000, D_00423078);
            D_00428440 = register_tcb((TcbCallback)func_00294320, 0, 0xDFFF, 1, 0x10000, D_00423068);
            func_0028DFB0(1);
            D_00428444 = &func_0028FC50;
            D_004283F4 = 1;
        } else {
            if (func_0031F3C0(0, 0, 1) != 0) {
                return 0;
            }
            D_0042843C = register_tcb((TcbCallback)func_0028FAD0, 0, 0xE000, 1, 0x10000, D_00423078);
            D_00428440 = register_tcb((TcbCallback)func_00294320, 0, 0xDFFF, 1, 0x10000, D_00423068);
            func_0028DFB0(0x20);
        }
        D_004283D0 = 0;
        D_004283EC = 0;
        break;

    case 7:
        D_004283DC = 0x8000;
        D_004283D8 = 0;
        D_0042843C = register_tcb((TcbCallback)func_0028EAE0, 0, 0xE000, 1, 0x10000, D_00423058);
        D_00428440 = register_tcb((TcbCallback)func_00294320, 0, 0xDFFF, 1, 0x10000, D_00423068);
        D_004283EC = 0;
        if (func_0031F3C0(0, 0, 1) == 0) {
            set_callback(D_0042843C, (TcbCallback)func_0028E970);
        }
        break;

    case 6:
        D_004283D8 = 0;
        D_004283DC = 0;
        D_0042843C = register_tcb((TcbCallback)func_0028F570, 0, 0xE000, 1, 0x10000, D_00423058);
        D_004283EC = slot;
        break;

    case 4:
        if (*D_0046A5D7 == -1) {
            return -1;
        }

    case 2:

    case 5:
        if (func_0031F3C0(slot, 0, 1) != 0) {
            return 0;
        }
        D_0042843C = register_tcb((TcbCallback)func_00294200, 0, 0xE000, 1, 0x10000, D_00423078);
        D_00428440 = register_tcb((TcbCallback)func_00294320, 0, 0xDFFF, 1, 0x10000, D_00423068);
        func_0028DFB0(0x20);
        D_004283EC = slot;
        D_00428408 = 0;
        D_00428444 = &func_00293860;
        D_00428404 = 0;
        D_004283D0 = 0;
        break;

    case 9:

    case 10:
        D_00428434 = 1.0f;

    case 8:
        if (func_0031F3C0(slot, 0, 1) != 0) {
            return 0;
        }
        func_00119B48(&D_004283E0);
        D_0042843C = register_tcb((TcbCallback)func_00293860, 0, 0xE000, 1, 0x10000, D_00423078);
        D_00428440 = register_tcb((TcbCallback)func_00294320, 0, 0xDFFF, 1, 0x10000, D_00423068);
        D_004283EC = slot;
        D_004283D0 = 0;
        if (mode == 8) {
            func_0028DFB0(0x20);
        } else {
            func_0028DFB0(0x1A);
        }
        break;
    }

    D_00427C58 = (u32)mode;
    D_00428410 = buffer;
    D_00428424 = profile_key;
    D_004283E8 = descriptor;
    D_00428428 = page_a;
    D_0042842C = page_b;
    D_00428430 = page_c;
    D_004283FC = options;
    return 1;
}
