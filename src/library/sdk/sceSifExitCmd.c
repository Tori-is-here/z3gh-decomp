/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/kfiv_sifcmd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libkernl/sifcmd.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

/* derived name */
#define cmdDmacId D_00429614
#define cmd_inited D_003A3028
extern int cmdDmacId;
/* sifcmd.o's .data: set once sceSifInitCmd has run, cleared by sceSifExitCmd */
extern int cmd_inited;
void sceSifExitCmd(void)
{
    DisableDmac(5);
    RemoveDmacHandler(5, cmdDmacId);
    cmd_inited = 0;
}
