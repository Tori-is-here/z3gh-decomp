/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* SFXZ_SetTagInf: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0035ffd8.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef signed char Sint8;
typedef int Sint32;
typedef struct SjChunk {
    Sint8 *data;
    Sint32 len;
} SjChunk;
typedef struct SjTagRec {
    int set;
    SjChunk ck;
} SjTagRec;
typedef struct SfxZmvTagState {
    char unk00[0x08];
    SjTagRec input;
    char unk14[0x04];
    SjTagRec header;
    char unk24[0x04];
    SjTagRec frame;
} SfxZmvTagState;
extern void func_001A4B98(SfxZmvTagState *state);
void func_001A4B70(SfxZmvTagState *state, Sint8 *data, Sint32 len)
{
    SjTagRec *input;
    input = &state->input;
    input->set = 1;
    input->ck.data = data;
    input->ck.len = len;
    func_001A4B98(state);
}
