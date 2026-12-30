#ifndef DBZ_AM_CDFS_H
#define DBZ_AM_CDFS_H

/* The file service ("amCdFs.c" in the executable's own assertion strings).
 * Built with the older compiler at -O1,p, like amMc.c and the controller code after it. */
#include "common.h"

#define FILE_PATH_SIZE 0x3A
#define CLOSING_FILE_COUNT 64

enum { FILE_REQUEST_READ, FILE_REQUEST_CATEGORY_PATH };

enum {
    FILE_STATUS_QUEUED,
    FILE_STATUS_BUSY = 2,
    FILE_STATUS_DONE = 3,
    FILE_STATUS_ERROR = 4
};

/* FileCategory.flags */
#define CATEGORY_LOADED 1
#define CATEGORY_LOADING 2

/* g_file_service_flags */
#define FILE_SERVICE_HOST 1
#define FILE_SERVICE_CD 2
#define FILE_SERVICE_DVD 4

/* A file that several requests can share. */
typedef struct FileWork {
    /* 0x00 */ s8 type;
    /* 0x01 */ s8 owns_buffer;
    /* 0x02 */ char path[FILE_PATH_SIZE];
    /* 0x3C */ s32 references;
    /* 0x40 */ s32 entry;
    /* 0x44 */ s32 size;
    /* 0x48 */ s32 sectors;
    /* 0x4C */ s32 offset;
    /* 0x50 */ u8 *buffer;
    /* 0x54 */ s32 status;
    /* 0x58 */ s32 unused_58;
} FileWork;

typedef struct FileRequest {
    /* 0x00 */ s8 type;
    /* 0x01 */ s8 owns_buffer;
    /* 0x02 */ s8 pool;
    /* 0x04 */ s16 status;
    /* 0x06 */ char path[FILE_PATH_SIZE];
    /* 0x40 */ FileWork *work; /* null when not shared, -1 when still wanted */
    /* 0x44 */ s32 id;   /* category in the high half, entry in the low half */
    /* 0x48 */ s32 size;
    /* 0x4C */ s32 sectors;
    /* 0x50 */ s32 offset; /* for a category path: release the request when done */
    /* 0x54 */ u8 *buffer;
    /* 0x58 */ struct FileRequest *next;
    /* 0x5C */ struct FileRequest *previous;
    /* 0x60 */ s32 unused_60;
} FileRequest;

typedef struct FileCategory {
    /* 0x00 */ s32 flags;
    /* 0x04 */ void *entries;
    /* 0x08 */ char path[FILE_PATH_SIZE];
    /* 0x42 */ char wanted_path[FILE_PATH_SIZE];
} FileCategory;

extern s32 g_file_queue_at_front;       /* 0x00428594 */
extern s32 g_file_drive_state;          /* 0x00428598 */
extern s32 g_file_buffer_pool;          /* 0x0042859C */
extern s32 g_file_service_flags;        /* 0x004285A0 */
extern s32 g_file_request_count;        /* 0x004285A4 */
extern FileRequest *g_file_requests;    /* 0x004285A8 */
extern FileRequest **g_file_request_stack; /* 0x004285AC */
extern s32 g_file_requests_used;        /* 0x004285B0 */
extern FileRequest *g_file_queue_first; /* 0x004285B4 */
extern FileRequest *g_file_queue_last;  /* 0x004285B8 */
extern s32 g_file_work_count;           /* 0x004285BC */
extern FileWork *g_file_works;          /* 0x004285C0 */
extern FileWork **g_file_work_stack;    /* 0x004285C4 */
extern s32 g_file_works_used;           /* 0x004285C8 */
extern s32 g_file_handle;               /* 0x004285CC */
extern s32 g_file_category_count;       /* 0x004285D0 */
extern FileCategory *g_file_categories; /* 0x004285D4 */
extern s32 g_closing_file_count;        /* 0x004285D8 */
extern s32 g_closing_file_handles[CLOSING_FILE_COUNT]; /* 0x00586170 */
extern u8 *g_closing_file_buffers[CLOSING_FILE_COUNT]; /* 0x00586270 */

FileRequest *take_free_file_request(void);
void return_file_request_to_pool(FileRequest *request);
void unlink_file_request(FileRequest *request);
FileWork *take_free_file_work_item(void);
void return_file_work_item_to_pool(FileWork *work);
FileWork *find_matching_file_work_item(FileRequest *request);
void release_file_work_reference(FileWork *work);
void process_next_file_request(void);
void initialize_file_request_pools(s32 reset_categories);
FileRequest *queue_file_category_path(s32 category, const char *path, s32 release_when_done);
void release_file_request(FileRequest *request, s32 mode);

void release_pool_block(void *block);
void *allocate_pool_block(s32 size, s32 pool, const char *file, s32 line);
void *calloc_001248A0(s32 alignment, s32 size);
void *memset(void *destination, int value, unsigned int size);
s32 strncmp_001287D8(const char *a, const char *b, s32 size);
char *strncpy_00128990(char *destination, const char *source, s32 size);
int printf_00126A60(const char *format, ...);

#endif
