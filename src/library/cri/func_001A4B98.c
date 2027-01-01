/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sfxzmv_SetTagGrp: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00360000.c, MIT); ee-gcc 2.96 -O2 -G0 */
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
extern Sint8 D_0041F570[];
extern Sint8 D_0041F578[];
extern Sint8 D_0041F580[];
void func_001A4B98(SfxZmvTagState *state)
{
    SjChunk input;
    SjChunk found;
    SjTagRec *header = &state->header;
    SjTagRec *frame = &state->frame;
    SjTagRec *source = &state->input;
    Sint8 *data = source->ck.data;
    if (data == 0) {
        header->ck.len = 0;
        header->set = 1;
        header->ck.data = 0;
        frame->set = 1;
        frame->ck.data = 0;
        frame->ck.len = 0;
        return;
    }
    input.data = data;
    input.len = source->ck.len;
    func_00170710(&input, D_0041F570, D_0041F578, &found);
    header->ck.data = found.data;
    header->ck.len = found.len;
    header->set = 1;
    func_00170710(&input, D_0041F580, D_0041F578, &found);
    frame->set = 1;
    frame->ck.data = found.data;
    frame->ck.len = found.len;
}
