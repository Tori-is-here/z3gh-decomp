#include "types.h"

extern u8 D_00432240[0x700];

void func_0014EEF0(void);
void func_001483B0(void);
void func_0031DE80(void);
void func_0031F340(void);
void func_003208A0(void);
void func_0012FCD0(void);
void func_00131C40(void);
void func_001461A0(void);
void func_001446D0(void);
void func_0012F520(s32);
void func_0012F6F0(void);

/* Called by the startup code at 0x00100008. Never returns. */
void main(void) {
    func_0014EEF0();
    for (;;) {
        func_001483B0();
        memset(D_00432240, 0, sizeof(D_00432240));
        func_0031DE80();
        func_0031F340();
        func_003208A0();
        func_0012FCD0();
        func_00131C40();
        func_001461A0();
        func_001446D0();
        func_0012F520(0x20);
        func_0012F6F0();
    }
}
