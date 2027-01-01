#include "common.h"

typedef struct Time {
    s64 high;
    u16 low;
    s16 pad[3];
} Time;

extern volatile s32 D_003DF334;
extern s32 D_003DF338;
extern volatile s32 *D_0041F750[];
extern volatile Time D_0044AA78;
extern volatile Time D_0044AA88;
extern volatile Time *volatile D_0044AA98;
extern volatile s32 D_0044AA9C;

s64 func_001A62F0(void)
{
    s64 time;
    u32 count;

    if (D_003DF334 <= 0 || D_003DF338 == -1) {
        return 0;
    }
    D_0044AA9C++;
    if (D_0044AA9C == 1) {
        D_0044AA88 = D_0044AA78;
        D_0044AA98 = &D_0044AA88;
        count = *D_0041F750[D_003DF338] & 0xFFFF;
        if (count < D_0044AA78.low) {
            D_0044AA78.high += 0x10000;
        }
        D_0044AA78.low = count;
        time = D_0044AA78.high + count;
        D_0044AA98 = &D_0044AA78;
    } else {
        count = *D_0041F750[D_003DF338] & 0xFFFF;
        time = D_0044AA98->high + count;
        if (count < D_0044AA98->low) {
            time += 0x10000;
        }
    }
    D_0044AA9C--;
    return time;
}
