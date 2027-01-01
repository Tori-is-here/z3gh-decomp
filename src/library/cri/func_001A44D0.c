/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_0035FC88: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0035fc88.c, MIT); ee-gcc 2.96 -O2 -G0 */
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
extern Sint8 *func_00170710(SjChunk *ck, Sint8 *tag, Sint8 *endtag, SjChunk *tagck);
typedef struct SfxZmvTagState {
    char unk00[0x08];
    SjTagRec input;
    char unk14[0x04];
    SjTagRec header;
    char unk24[0x04];
    SjTagRec frame;
} SfxZmvTagState;
extern void func_001A4B70(SfxZmvTagState *state, Sint8 *data, Sint32 len);
typedef struct {
    char pad0[0x14];
    SjTagRec rec;
    char pad20[4];
    SfxZmvTagState *sfxz;
} TagHn;
extern Sint8 D_0041F560[];
extern Sint8 D_0041F568[];
void func_001A44D0(TagHn *hn, Sint8 *data, Sint32 len)
{
    SjTagRec *rec = &hn->rec;
    SjChunk ck;
    SjChunk tag;
    SfxZmvTagState *sfxz;
    rec->ck.data = data;
    rec->ck.len = len;
    sfxz = hn->sfxz;
    ck.data = data;
    ck.len = len;
    if (func_00170710(&ck, D_0041F560, D_0041F568, &tag) == 0)
        func_001A4B70(sfxz, 0, 0);
    else
        func_001A4B70(sfxz, tag.data, tag.len);
    rec->set = 1;
}
