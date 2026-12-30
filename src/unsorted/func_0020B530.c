#include "m2c_prelude.h"

typedef struct Record Record;
struct Record {
    Record *next;
    Record *previous;
    u32 flags;
};
typedef struct RecordList {
    Record *first;
    u8 unknown_04[0x3C];
    Record end;
} RecordList;
extern s32 D_004D3460[];
extern RecordList D_0051DF00[];
extern Record D_0051DF40[];
extern void func_0020B650(Record *);

/* Releases the records of a group: those that share any of the given flags
 * (mode 0), or those that have all of them (mode 1). */
void func_0020B530(u32 flags, s32 mode)
{
    u32 kinds;
    u32 groups;
    Record *record;

    if (D_004D3460[0] == 0)
        return;
    kinds = flags & 0xFFFF;
    groups = flags & 0xFFFF0000;
    if (groups == 0)
        groups = 0xFFFF0000;
    switch (mode) {
    case 0:
        for (record = D_0051DF00->first; record != D_0051DF40; record = record->next) {
            if ((record->flags & groups) && (record->flags & kinds))
                func_0020B650(record);
        }
        break;
    case 1:
        for (record = D_0051DF00->first; record != D_0051DF40; record = record->next) {
            if ((record->flags & groups) && (record->flags & kinds) == kinds)
                func_0020B650(record);
        }
        break;
    }
}
