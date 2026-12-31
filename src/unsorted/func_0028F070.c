#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Four { s16 a; s16 b; s16 c; s16 d; } Four;
typedef struct Name { s8 characters[32]; } Name;
typedef struct Entry { Four first; Four second; s32 unknown_10; u16 unknown_14; u16 unknown_16; s32 unknown_18; s32 unknown_1C; Name name; } Entry;
typedef struct Save { u8 unknown_0000[0xD6C0]; } Save;
extern s32 g_card_status, g_card_result, D_004283EC;
extern s32 D_004283D8[2];
extern u8 D_0055EA80[];
extern Entry D_0055EA40[];
extern Save D_00543C90[];
extern const char D_00422EA0[];
extern s32 func_0031F3C0(s32, s32, s32);
extern Entry *func_0028E230(void *, s32, void *);
extern s32 func_0031F720(s32, s32, const char *, void *, s32, s32);
extern void func_0028F570(void);
extern void func_0028F380(void);
extern void func_0028EB50(void);
typedef struct Task { u8 unknown_00[0x1C]; TaskCallback callback; } Task;
static inline void set_callback(Task *task, TaskCallback callback)
{
    task->callback = (callback == 0) ? 0 : callback;
}
void func_0028F070(void *task)
{
    Entry *entry;

    switch (g_card_status) {
    case 2:
    case 3:
        break;
    default:
        return;
    }
    if (D_004283D8[D_004283EC] & 0x8000) {
        D_004283EC ^= 1;
        set_callback(task, func_0028F570);
        if (D_004283D8[D_004283EC] & 0x8000)
            D_004283EC ^= 1;
        else if (func_0031F3C0(D_004283EC, 0, 0) == 0)
            set_task_callback(task, func_0028F380);
        else
            D_004283EC ^= 1;
        return;
    }
    entry = func_0028E230(D_0055EA80, g_card_result, 0);
    switch (g_card_result) {
    case -2:
        D_004283D8[D_004283EC] = 5;
        goto next;
    default:
    case -3:
        if (g_card_result < 0) {
            D_004283D8[D_004283EC] = 1;
            goto next;
        }
        break;
    case -6:
    case -5:
    case -4:
    case -1:
    case 0:
        break;
    }
    if (entry) {
        D_0055EA40[0].first = entry->first;
        D_0055EA40[0].second = entry->second;
        D_0055EA40[0].unknown_10 = entry->unknown_10;
        D_0055EA40[0].unknown_14 = entry->unknown_14;
        D_0055EA40[0].unknown_16 = entry->unknown_16;
        D_0055EA40[0].unknown_18 = entry->unknown_18;
        D_0055EA40[0].unknown_1C = entry->unknown_1C;
        D_0055EA40[0].name = entry->name;
        if (func_0031F720(D_004283EC, 0, D_00422EA0, &D_00543C90[D_004283EC], 0, sizeof(Save)) == 0) {
            D_004283D8[D_004283EC] = 3;
            set_callback(task, func_0028EB50);
            return;
        }
    } else {
        D_004283D8[D_004283EC] = 5;
    }
next:
    D_004283EC ^= 1;
    set_callback(task, func_0028F570);
}
