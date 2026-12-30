#ifndef DBZB3_DIALOG_TABLES_H
#define DBZB3_DIALOG_TABLES_H

#include "common.h"

/* Parallel two-entry dialog tables, ordered by side. Retail callers
 * needing only a selection byte read the first byte of the EE halfword. */
extern s16 D_00578812[];
extern s16 D_00578816[];
extern s16 D_0057881A[];

#define DIALOG_SELECTION_BYTE(table, side) (*(const u8 *)&(table)[(side)])

#endif
