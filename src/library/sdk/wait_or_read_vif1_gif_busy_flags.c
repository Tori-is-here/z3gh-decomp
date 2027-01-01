#include "common.h"

extern const char D_004141F8[];
extern const char D_004142D8[];
extern const char D_00414308[];
extern const char D_00414338[];
extern const char D_00414360[];
extern const char D_00414228[];
extern const char D_00414238[];
extern const char D_00414248[];
extern const char D_00414258[];
extern const char D_00414268[];
extern const char D_00414278[];
extern const char D_00414288[];
extern const char D_00414298[];
extern const char D_004142A8[];
extern const char D_004142C0[];

void format_deci2_debug_output(const char *, ...);

#define REG(a) (*(volatile u32 *)(a))

#define dump()                                                                                               \
    format_deci2_debug_output(D_00414228, REG(0x10009000));                                                  \
    format_deci2_debug_output(D_00414238, REG(0x10009030));                                                  \
    format_deci2_debug_output(D_00414248, REG(0x10009010));                                                  \
    format_deci2_debug_output(D_00414258, REG(0x10009020));                                                  \
    format_deci2_debug_output(D_00414268, REG(0x1000A000));                                                  \
    format_deci2_debug_output(D_00414278, REG(0x1000A030));                                                  \
    format_deci2_debug_output(D_00414288, REG(0x1000A010));                                                  \
    format_deci2_debug_output(D_00414298, REG(0x1000A020));                                                  \
    format_deci2_debug_output(D_004142A8, REG(0x10003C00));                                                  \
    format_deci2_debug_output(D_004142C0, REG(0x10003020));

s32 wait_or_read_vif1_gif_busy_flags(s32 arg0)
{
    u32 count = 0;
    u32 status;

    if (arg0 == 0) {
        while (REG(0x10009000) & 0x100) {
            if (count++ > 0x1000000) {
                format_deci2_debug_output(D_004141F8);
                dump();
                return -1;
            }
        }
        while (REG(0x1000A000) & 0x100) {
            if (count++ > 0x1000000) {
                format_deci2_debug_output(D_004142D8);
                dump();
                return -1;
            }
        }
        while (REG(0x10003C00) & 0x1F000003) {
            if (count++ > 0x1000000) {
                format_deci2_debug_output(D_00414308);
                dump();
                return -1;
            }
        }
        __asm__ volatile("cfc2 %0, $vi29" : "=r"(status));
        while (status & 0x100) {
            if (count++ > 0x1000000) {
                format_deci2_debug_output(D_00414338);
                dump();
                return -1;
            }
            __asm__ volatile("cfc2 %0, $vi29" : "=r"(status));
        }
        while (REG(0x10003020) & 0xC00) {
            if (count++ > 0x1000000) {
                format_deci2_debug_output(D_00414360);
                dump();
                return -1;
            }
        }
        return 0;
    } else {
        s32 result = 0;
        if (REG(0x10009000) & 0x100)
            result = 1;
        if (REG(0x1000A000) & 0x100)
            result |= 2;
        if (REG(0x10003C00) & 0x1F000003)
            result |= 4;
        __asm__ volatile("cfc2 %0, $vi29" : "=r"(status));
        if (status & 0x100)
            result |= 8;
        if (REG(0x10003020) & 0xC00)
            result |= 16;
        return result;
    }
}
