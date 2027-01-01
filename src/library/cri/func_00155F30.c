#include "common.h"

typedef struct Work {
    struct Work *next;
    s32 size;
    s32 count;
    u16 total;
    s8 unknown_0E;
    s8 is_wide;
    char name[256];
    s32 position;
    s32 length;
    union {
        struct {
            s32 sectors;
            s32 sizes[1];
        } wide;
        struct {
            u16 sectors;
            u16 sizes[1];
        } narrow;
    } table;
} Work;
typedef struct File {
    s8 unknown_00;
    s8 state;
} File;
extern s32 D_003B9284;
extern s32 D_003B927C;
extern Work *D_003B8D50[];
extern File *D_003B9280;
extern u8 *D_003B9288;
extern s32 D_003B928C;
extern const char D_00417C78[];
extern const char D_00417CB0[];
extern const char D_00417CB8[];
extern const char D_00417CF0[];
extern const char D_00417D28[];
static inline s32 read_byte(const u8 *p) { return *p; }
#define LE16(p) ((p)[0] | ((p)[1] << 8))
#define LE32(p)                                                                                              \
    (read_byte(p) | (read_byte((p) + 1) << 8) | (read_byte((p) + 2) << 16) | (read_byte((p) + 3) << 24))
void ADXERR_CallErrFunc1(const char *);
s32 ADXF_GetStat(File *);
s32 memcmp(const void *, const void *, unsigned int);
s32 func_001559A0(s32);
void func_00156820(File *);
s32 func_00156C70(File *, s32, u8 *);
void func_00155F30(void)
{
    func_00156820(D_003B9280);
    D_003B9280 = 0;
    D_003B9284 = -1;
    D_003B927C = 0;
    D_003B928C = 0;
}
s32 func_00156000(s32 arg0)
{
    Work *work;
    u16 *narrow_sectors = 0;
    s32 *wide_sizes = 0;
    u16 *narrow_sizes = 0;
    s32 *wide_sectors = 0;
    s32 i;
    s32 end;
    s32 state;
    s32 size;
    if (arg0 != D_003B9284) {
        ADXERR_CallErrFunc1(D_00417C78);
        return -3;
    }
    state = ADXF_GetStat(D_003B9280);
    if (state != 3)
        return state;
    work = D_003B8D50[arg0];
    if (work->is_wide == 1) {
        wide_sectors = &work->table.wide.sectors;
        wide_sizes = work->table.wide.sizes;
    } else {
        narrow_sizes = work->table.narrow.sizes;
        narrow_sectors = &work->table.narrow.sectors;
    }
    if (work->count == 0) {
        if (memcmp(D_003B9288, D_00417CB0, 3) != 0) {
            ADXERR_CallErrFunc1(D_00417CB8);
            func_00155F30();
            return 4;
        }
        i = 1;
        if (LE32(D_003B9288 + 4) > 0x10000) {
            ADXERR_CallErrFunc1(D_00417CF0);
            func_00155F30();
            return 4;
        }
        work->count = work->total = LE16(D_003B9288 + 4);
        if (work->is_wide == 1)
            work->size = work->count * 4 + 288;
        else {
            u32 bytes = work->count * 2 + 284;
            work->size = bytes / 4 * 4;
        }
        if (work->is_wide == 1)
            *wide_sectors = LE32(D_003B9288 + 8) / 2048;
        else
            *narrow_sectors = LE32(D_003B9288 + 8) / 2048;
        i = 3;
    } else
        i = 1;
    end = D_003B928C * 512;
    for (; i < end; i += 2) {
        if (work->is_wide == 1) {
            size = func_001559A0(LE32(D_003B9288 + i * 4));
            wide_sizes[D_003B927C++] = size;
        } else {
            size = func_001559A0(LE32(D_003B9288 + i * 4));
            if (size & 0xFFFF0000) {
                ADXERR_CallErrFunc1(D_00417D28);
                func_00155F30();
                return 4;
            }
            narrow_sizes[D_003B927C++] = size;
        }
        if (D_003B927C >= work->count) {
            func_00155F30();
            state = 3;
            break;
        }
    }
    if (i >= end) {
        if (func_00156C70(D_003B9280, D_003B928C, D_003B9288) < 0) {
            state = 4;
            func_00155F30();
        } else
            state = D_003B9280->state;
    }
    return state;
}
