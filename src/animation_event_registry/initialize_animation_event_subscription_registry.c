#include "m2c_prelude.h"
M2C_UNK memset_00125858();
extern s32 D_00428264, D_00428268, D_0042826C;
extern char D_005403A0[], D_005403C0[], D_005403E0[];
extern char *D_005403BC, *D_old_0058A918;
extern char *D_005405E0[];
void initialize_animation_event_subscription_registry(void)
{
    int i;
    memset_00125858(D_005403A0, 0, 0x20);
    memset_00125858(D_005403C0, 0, 0x20);
    memset_00125858(D_005403E0, 0, 0x200);
    memset_00125858(D_005405E0, 0, 0x40);
    *((char **)(D_005403A0 + 0x1c)) = D_005403C0;
    *((char **)(D_005403C0 + 0x18)) = D_005403A0;
    for (i = 0; i < 16; i++)
        D_005405E0[i] = D_005403E0 + i * 0x20;

    D_00428264 = 0;
    D_00428268 = 0;
    D_0042826C = 0;
}
