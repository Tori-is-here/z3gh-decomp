#include "common.h"

typedef struct Name {
    s32 file;
    s32 unknown_04;
} Name;

typedef struct Table {
    u8 *data;
    u32 count;
    s32 unknown_08;
    s32 stride;
} Table;

void format_deci2_debug_output(const char *, ...);
void func_001661B8(s32);
s32 func_00166530(s32);
void func_00169FC8(const char *, char *);
void func_0016A908(void);

extern Table D_003CA500;
extern s32 D_003CA514;
extern const char D_0041B248[];
extern const char D_0041B270[];
extern const char D_0041B290[];

s32 func_0016A6D8(void)
{
    char name[256];
    s32 count;
    Name *entries = D_003CA500.data;
    u32 i;
    s32 closed = 0;

    if (!entries)
        return 0;
    count = D_003CA500.count;
    for (i = 0; count > i; i++) {
        const char *text = D_003CA500.unknown_08 * 8 + (D_003CA500.stride + 1) * i + (const char *)entries;
        func_00169FC8(text, name);
        if (*text) {
            s32 result;
            func_001661B8(0x6900);
            result = func_00166530(entries[i].file);
            func_001661B8(0x6901);
            if (result < 0) {
                if (D_003CA514 != 2)
                    format_deci2_debug_output(D_0041B248, name);
            } else {
                closed++;
                if (D_003CA514 != 2)
                    format_deci2_debug_output(D_0041B270, name);
            }
        }
    }

    if (D_003CA514 != 2)
        format_deci2_debug_output(D_0041B290, closed);
    func_0016A908();
    return 1;
}
