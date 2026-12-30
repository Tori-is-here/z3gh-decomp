#ifndef DBZ_AM_MC_H
#define DBZ_AM_MC_H

/* The memory card service ("amMc.c" in the executable's own assertion strings). */
#include "common.h"

#define CARD_TYPE_PS2 2
#define CARD_STATUS_BUSY 1
#define CARD_STATUS_DONE 2
#define CARD_STATUS_ERROR 3
#define CARD_POLL_COUNT 20

enum {
    CARD_OP_GET_INFO = 1,
    CARD_OP_OPEN = 2,
    CARD_OP_CLOSE = 3,
    CARD_OP_READ = 5,
    CARD_OP_WRITE = 6,
    CARD_OP_MKDIR = 0xB,
    CARD_OP_GET_DIR = 0xD,
    CARD_OP_DELETE = 0xF,
    CARD_OP_FORMAT = 0x10
};

typedef struct {
    /* 0x0 */ s32 type;
    /* 0x4 */ s32 formatted;
    /* 0x8 */ s32 free;
    /* 0xC */ s32 result;
} CardInfo;

typedef struct {
    s16 words[4];
} CardTime;

typedef struct {
    s8 text[0x20];
} CardName;

typedef struct {
    /* 0x00 */ CardTime created;
    /* 0x08 */ CardTime modified;
    /* 0x10 */ u32 size;
    /* 0x14 */ u16 attributes;
    /* 0x16 */ u16 reserved_16;
    /* 0x18 */ u32 reserved_18;
    /* 0x1C */ u32 application;
    /* 0x20 */ CardName name;
} CardEntry;

typedef void (*CardCallback)(s32 command, s32 result);

extern s32 g_card_service_state;    /* 0x004285DC */
extern s32 g_card_port_slots[2];    /* 0x004285E0 */
extern s32 g_card_port;             /* 0x004285E8 */
extern s32 g_card_slot;             /* 0x004285EC */
extern s32 g_card_operation;        /* 0x004285F0: what the game asked for */
extern s32 g_card_step;             /* 0x004285F4: the library call now running */
extern s32 g_card_status;           /* 0x004285F8 */
extern s32 g_card_result;           /* 0x004285FC */
extern s32 g_card_info_mode;        /* 0x00428600 */
extern s32 g_card_info_retries;     /* 0x00428604 */
extern s32 g_card_info_poll;        /* 0x00428608 */
extern void *g_card_list;           /* 0x00428640 */
extern s32 g_card_list_count;       /* 0x00428644 */
extern s32 g_card_owns_buffer;      /* 0x00428648 */
extern void *g_card_buffer;         /* 0x0042864C */
extern u32 g_card_buffer_size;      /* 0x00428650 */
extern s32 g_card_file;             /* 0x00428654 */
extern u32 g_card_transferred;      /* 0x00428658 */
extern CardCallback g_card_callback; /* 0x0042865C: ends the running step */
extern CardCallback g_card_next;     /* 0x00428660: starts the step after it */
extern CardInfo g_card_polls[CARD_POLL_COUNT]; /* 0x00586370 */
extern char g_card_path[];           /* 0x005864B0 */
extern CardEntry g_card_entry;       /* 0x00586540 */
extern CardInfo g_card_info[2][4];   /* 0x00586580 */

/* memory card library calls (libmc) */
s32 func_00119C08(void);
s32 func_0011A018(s32 port, s32 slot, const char *path, s32 mode);
s32 func_0011A140(s32 port, s32 slot, const char *path);
s32 func_0011A178(s32 file);
s32 func_0011A3C8(s32 file, void *buffer, s32 size);
s32 func_0011A4E0(s32 file, void *buffer, u32 size);
s32 func_0011A658(s32 mode, s32 *command, s32 *result);
s32 func_0011A778(s32 port, s32 slot, s32 *type, s32 *free, s32 *formatted);
s32 func_0011A968(s32 port, s32 slot, const char *path, u32 mode, s32 count, void *table);
s32 func_0011AC88(s32 port, s32 slot);
s32 func_0011AD58(s32 port, s32 slot, const char *path);

s32 func_0031F3C0(s32 port, s32 slot, s32 mode);
s32 func_0031F500(s32 port, s32 slot, const char *path, void *table, s32 count);
void func_0031FA80(s32 command, s32 result);
void func_0031FD70(s32 command, s32 result);
void func_0031FDF0(s32 command, s32 result);
void func_0031FE70(s32 command, s32 result);
void func_0031FEF0(s32 command, s32 result);
void func_0031FF70(s32 command, s32 result);
void func_0031FFF0(s32 command, s32 result);
void func_00320120(s32 command, s32 result);
void func_003201A0(s32 command, s32 result);
void func_00320220(s32 command, s32 result);
void func_00320300(s32 command, s32 result);
void func_00320490(s32 command, s32 result);
void func_00320590(s32 command, s32 result);
void func_00320630(s32 command, s32 result);
void func_003206B0(s32 command, s32 result);

void release_pool_block(void *block);
void *allocate_pool_block(s32 size, s32 pool, const char *file, s32 line);
void *memset(void *destination, int value, unsigned int size);
char *strcpy_001283D8(char *destination, const char *source);
int printf_00126A60(const char *format, ...);

#endif
