#include "common.h"

typedef struct Port {
    void *unknown_00;
    s32 *buffer;
    s32 target;
    s32 id;
    s32 pad_10[3];
} Port;

typedef struct Transfer {
    void *source;
    s32 target;
    s32 size;
    s32 mode;
} Transfer;

extern Port D_00430610[][4];
extern s32 D_003A4704;
extern const char D_00415070[];

s32 sceSifDmaStat(s32);
void func_0010AB58(void *, void *);
s32 sceSifSetDma(Transfer *, s32);
void format_deci2_debug_output(const char *, ...);

s32 func_00116840(s32 port, s32 slot)
{
    Transfer transfer[16];
    s32 *buffer = D_00430610[port][slot].buffer;
    s32 id;
    s32 target;
    s32 count;

    if (D_00430610[port][slot].id != 0 && sceSifDmaStat(D_00430610[port][slot].id) >= 0) {
        if (D_003A4704 != 0) {
            format_deci2_debug_output(D_00415070);
        }
        return 0;
    }
    count = buffer[0] + 1;
    target = D_00430610[port][slot].target + (count & 1) * 32;
    buffer[0] = count;
    func_0010AB58(buffer, (u8 *)buffer + 31);
    transfer[0].target = target;
    transfer[0].source = buffer;
    transfer[0].size = 32;
    transfer[0].mode = 0;
    id = sceSifSetDma(transfer, 1);
    if (id == 0) {
        if (D_003A4704 != 0) {
            format_deci2_debug_output(D_00415070);
        }
        return 0;
    }
    D_00430610[port][slot].id = id;
    return 1;
}
