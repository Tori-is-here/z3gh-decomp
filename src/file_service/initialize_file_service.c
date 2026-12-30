#include "am_cdfs.h"

typedef struct {
    const char *root;
    s32 options;
    s32 unused[2];
} HostFileConfig;

typedef struct {
    const char *root;
    s32 options[4];
} DiscFileConfig;

typedef struct {
    const char *path;
    s32 path_size;
    void *buffer;
    s32 buffer_size;
} FileCacheConfig;

extern const char D_00427780[]; /* "Setup host file system\n" */
extern const char D_00427798[]; /* "" */
extern const char D_004277A0[]; /* "Setup DVD file system\n" */
extern const char D_004277C0[]; /* "Setup CD file system\n" */
extern FileCacheConfig D_00584BC0;
extern u8 D_00584C00[0x1568];
extern void func_0015EBA0(DiscFileConfig *config);
extern void func_0015ECD0(FileCacheConfig *config);
extern void func_0015EF68(HostFileConfig *config);
extern void func_0015F080(FileCacheConfig *config);
extern void func_00157690(void);

/* Sets up the storage behind the file service and allocates its pools. */
void initialize_file_service(s32 unused_0, s32 unused_1, s32 flags, const char *cache_list,
                             s32 request_count, s32 work_count, s32 category_count, s32 *entry_counts)
{
    s32 i;

    g_file_service_flags = flags;
    if (flags & FILE_SERVICE_HOST) {
        HostFileConfig host;

        printf_00126A60(D_00427780);
        memset(&host, 0, sizeof(host));
        host.root = D_00427798;
        host.options = 0;
        func_0015EF68(&host);
        if (!(flags & (FILE_SERVICE_CD | FILE_SERVICE_DVD))) {
            memset(&D_00584BC0, 0, sizeof(D_00584BC0));
            D_00584BC0.path = cache_list;
            D_00584BC0.path_size = 0x80;
            D_00584BC0.buffer_size = 0x6F5;
            D_00584BC0.buffer = D_00584C00;
            func_0015F080(&D_00584BC0);
        }
    }
    if (flags & (FILE_SERVICE_CD | FILE_SERVICE_DVD)) {
        DiscFileConfig disc;

        if (flags & FILE_SERVICE_DVD)
            printf_00126A60(D_004277A0);
        else
            printf_00126A60(D_004277C0);
        memset(&disc, 0, sizeof(disc));
        disc.root = D_00427798;
        disc.options[0] = 0;
        func_0015EBA0(&disc);
        memset(&D_00584BC0, 0, sizeof(D_00584BC0));
        D_00584BC0.path = cache_list;
        D_00584BC0.path_size = 0x80;
        D_00584BC0.buffer_size = sizeof(D_00584C00);
        D_00584BC0.buffer = D_00584C00;
        func_0015ECD0(&D_00584BC0);
    }

    if (request_count <= 0)
        request_count = 1;
    g_file_requests = calloc_001248A0(0x40, request_count * sizeof(FileRequest));
    g_file_request_stack = calloc_001248A0(0x40, request_count * sizeof(FileRequest *));
    g_file_request_count = request_count;
    if (work_count <= 0)
        work_count = 1;
    g_file_works = calloc_001248A0(0x40, work_count * sizeof(FileWork));
    g_file_work_stack = calloc_001248A0(0x40, work_count * sizeof(FileWork *));
    g_file_work_count = work_count;
    if (category_count <= 0)
        category_count = 1;
    g_file_categories = calloc_001248A0(0x40, category_count * sizeof(FileCategory));
    g_file_category_count = category_count;
    for (i = 0; i < category_count; i++) {
        g_file_categories[i].flags = 0;
        if (entry_counts[i] <= 0)
            entry_counts[i] = 1;
        g_file_categories[i].entries = calloc_001248A0(0x40, ((entry_counts[i] + 1) * 2 + 0x11A) & ~3);
        g_file_categories[i].path[0] = 0;
        g_file_categories[i].wanted_path[0] = 0;
    }

    func_00157690();
    initialize_file_request_pools(0);
    g_closing_file_count = 0;
    memset(g_closing_file_handles, 0, sizeof(g_closing_file_handles));
    memset(g_closing_file_buffers, 0, sizeof(g_closing_file_buffers));
}
