/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sys/unk_old_00142AA0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed int s32;
typedef unsigned int u32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct SifClient { char pad[0x24]; s32 serve; } SifClient;
extern SifClient D_004363C0;
extern void *D_00427FA0;
extern s32 sceSifCallRpc(SifClient *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 sceSifCheckStatRpc(SifClient *);
extern void memcpy(void *, void *, s32);
s32 send_scaled_value_sif_rpc_operation_0x1d(s32 mode, float vol) {
    unsigned short v;
    while (sceSifCheckStatRpc(&D_004363C0) != 0) {}
    switch (mode) {
    case 0:
        v = (unsigned short)(u32)(16383.0f * vol) & 0x7FFF;
        v |= (unsigned short)((unsigned short)mode << 12);
        break;
    case 10:
        v = (unsigned short)(u32)(16383.0f * vol) & 0x7FFF;
        if (v > 0x7F) {
            v = 0x7F;
        } else if (v == 0) {
            v++;
        }
        v = (unsigned short)(~v + 1) & 0xFF;
        v |= (unsigned short)((unsigned short)mode << 12);
        break;
    case 8:
        v = (unsigned short)(u32)(16383.0f * vol) & 0x7FFF;
        if (v > 0x7F) {
            v = 0x7F;
        } else if (v == 0) {
            v++;
        }
        v |= (unsigned short)((unsigned short)mode << 12);
        break;
    }
    memcpy(D_00427FA0, &v, 2);
    return -(sceSifCallRpc(&D_004363C0, 0x1D, 3, D_00427FA0, 4, 0, 0, 0, 0) < 0);
}
