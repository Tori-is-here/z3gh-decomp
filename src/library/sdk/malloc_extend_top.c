/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc/ico_mallocr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libc/stdlib/mallocr.c, MIT); compiled with ee-gcc 2.96 -O2 -G0. */
#include "common.h"

typedef struct {
    unsigned char *base;
    int size;
} Sbuf;
struct Reent;
typedef struct Glue {
    struct Glue *next;
    int niobs;
    struct Fil *iobs;
} Glue;
typedef struct Fil {
    unsigned char *p;
    int r;
    int w;
    short flags;
    short file;
    Sbuf bf;
    int lbfsize;
    void *cookie;
    int (*read)(void *cookie, char *buf, int n);
    int (*write)(void *cookie, const char *buf, int n);
    long (*seek)(void *cookie, long off, int whence);
    int (*close)(void *cookie);
    Sbuf ub;
    unsigned char *up;
    int ur;
    unsigned char ubuf[3];
    unsigned char nbuf[1];
    Sbuf lb;
    int blksize;
    int offset;
    struct Reent *data;
} Fil;
struct _Bigint {
    struct _Bigint *_next;
    int _k;
    int _maxwds;
    int _sign;
    int _wds;
    unsigned int _x[1];
};
typedef struct Reent {
    int err;
    Fil *in, *out, *errs;
    int inc;
    char emergency[25];
    int current_category;
    const char *current_locale;
    int sdidinit;
    void *cleanup;
    struct _Bigint *result;
    int result_k;
    struct _Bigint *p5s;
    struct _Bigint **freelist;
    int cvtlen;
    char *cvtbuf;
    unsigned int rand_next;
    char *strtok_last;
    char pad060[0x178];
    Glue glue;
    Fil sf[3];
} Reent;
void *_sbrk_r(Reent *ptr, int incr);
void _free_r(struct Reent *reent_ptr, void *mem);
typedef struct _Bigint _Bigint;
typedef unsigned int INTERNAL_SIZE_T;
struct malloc_chunk {
    INTERNAL_SIZE_T prev_size;
    INTERNAL_SIZE_T size;
    struct malloc_chunk *fd;
    struct malloc_chunk *bk;
};
typedef struct malloc_chunk *mchunkptr;
struct mallinfo {
    int arena;
    int ordblks;
    int smblks;
    int hblks;
    int hblkhd;
    int usmblks;
    int fsmblks;
    int uordblks;
    int fordblks;
    int keepcost;
};
extern struct malloc_chunk *D_003A6658[];
extern unsigned long D_003A6A68;
extern char *D_003A6A70;
extern struct mallinfo D_003A6A88;
typedef struct malloc_chunk *mbinptr;
extern mchunkptr D_003A6658[128 * 2 + 2];
extern unsigned long D_003A6A78;
extern unsigned long D_003A6A80;
void malloc_extend_top(Reent *reent_ptr, INTERNAL_SIZE_T nb)
{
    char *brk;
    INTERNAL_SIZE_T front_misalign;
    INTERNAL_SIZE_T correction;
    char *new_brk;
    INTERNAL_SIZE_T top_size;

    mchunkptr old_top = (((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd);
    INTERNAL_SIZE_T old_top_size = ((old_top)->size & ~(0x3));
    char *old_end = (char *)(((mchunkptr)(((char *)(old_top)) + (old_top_size))));

    INTERNAL_SIZE_T sbrk_size = nb + D_003A6A68 + (sizeof(struct malloc_chunk));
    unsigned long pagesz = (4096);

    if (D_003A6A70 != (char *)(-1))
        sbrk_size = (sbrk_size + (pagesz - 1)) & ~(pagesz - 1);

    brk = (char *)(_sbrk_r(reent_ptr, (sbrk_size)));

    if (brk == (char *)(-1) ||
        (brk < old_end &&
         old_top !=
             ((mchunkptr)(((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))))))
        return;

    D_003A6A88.arena += sbrk_size;

    if (brk == old_end) {
        top_size = sbrk_size + old_top_size;
        (((((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size =
             (top_size | 0x1));
    } else {
        if (D_003A6A70 == (char *)(-1))
            D_003A6A70 = brk;
        else
            D_003A6A88.arena += brk - (char *)old_end;

        front_misalign = (unsigned int)((void *)((char *)(brk) + 2 * (sizeof(INTERNAL_SIZE_T)))) & (16 - 1);
        if (front_misalign > 0) {
            correction = (16) - front_misalign;
            brk += correction;
        } else
            correction = 0;

        correction += pagesz - ((unsigned int)(brk + sbrk_size) & (pagesz - 1));

        new_brk = (char *)(_sbrk_r(reent_ptr, (correction)));
        if (new_brk == (char *)(-1))
            return;

        D_003A6A88.arena += correction;

        (((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd) =
            (mchunkptr)brk;
        top_size = new_brk - brk + correction;
        (((((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))->size =
             (top_size | 0x1));

        if (old_top !=
            ((mchunkptr)(((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))))) {
            if (old_top_size < (sizeof(struct malloc_chunk))) {
                (((((mbinptr)((char *)&(D_003A6658[2 * (0) + 2]) - 2 * (sizeof(INTERNAL_SIZE_T))))->fd))
                     ->size = (0x1));
                return;
            }

            old_top_size = (old_top_size - 3 * (sizeof(INTERNAL_SIZE_T))) & ~(16 - 1);
            ((old_top)->size = (((old_top)->size & 0x1) | (old_top_size)));
            ((mchunkptr)(((char *)(old_top)) + (old_top_size)))->size = (sizeof(INTERNAL_SIZE_T)) | 0x1;
            ((mchunkptr)(((char *)(old_top)) + (old_top_size + (sizeof(INTERNAL_SIZE_T)))))->size =
                (sizeof(INTERNAL_SIZE_T)) | 0x1;
            if (old_top_size >= (sizeof(struct malloc_chunk)))
                _free_r(reent_ptr, ((void *)((char *)(old_top) + 2 * (sizeof(INTERNAL_SIZE_T)))));
        }
    }

    if ((unsigned long)D_003A6A88.arena > (unsigned long)D_003A6A78)
        D_003A6A78 = D_003A6A88.arena;
    if ((unsigned long)(D_003A6A88.arena) > (unsigned long)D_003A6A80)
        D_003A6A80 = D_003A6A88.arena;
}
