/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/kfiv_sifcmd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libkernl/sifcmd.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

/* derived name */
/* The 32-entry SIF command handler table, a
   handler function and the data pointer handed to it. */
typedef struct { /* field names derived */
    void (*fn)();
    void *data;
} SifCmdEntry;
/* derived name */
/* The SIF command data record (fields 3/4 and 5/6
   are what sceSifSetSysCmdBuffer and set_sif_rpc_user_handler_table swap). */
typedef struct { /* field names derived */
    int sendbuf; /* the uncached alias of cmdSendBuf, its address OR 0x20000000 */
    int ackbuf;  /* the same for cmdAckBuf */
    int iopbuf;  /* the IOP's buffer address, read from and written to a SIF register */
    SifCmdEntry *systbl;
    int nsys;
    SifCmdEntry *usrtbl;
    int nusr;
    int *sreg;
} SifCmdData;
#define cmdData D_00429618
/* derived name */
extern SifCmdData cmdData;
SifCmdEntry *set_sif_rpc_user_handler_table(SifCmdEntry *tbl, int n)
{
    SifCmdEntry *old = cmdData.usrtbl;
    cmdData.usrtbl = tbl;
    cmdData.nusr = n;
    return old;
}
