/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_0015EFB0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    char *data;
    int len;
} Ck_FCD8;
struct Sj_FCD8;
typedef struct {
    char pad[0x18];
    void (*get_chunk)(struct Sj_FCD8 *, int, int, Ck_FCD8 *);
    void (*unget_chunk)(struct Sj_FCD8 *, int, Ck_FCD8 *);
    void (*put_chunk)(struct Sj_FCD8 *, int, Ck_FCD8 *);
} Vt_FCD8;
typedef struct Sj_FCD8 {
    Vt_FCD8 *interface;
} Sj_FCD8;
typedef struct {
    char pad[0x14];
    Sj_FCD8 *input_sj;
} Obj_FCD8;
void *memset(void *, int, unsigned int);
void func_001704D0(Ck_FCD8 *, int, Ck_FCD8 *, Ck_FCD8 *);
int func_00161158(Obj_FCD8 *handle, int channels, int samples)
{
    int block_bytes;
    int requested_bytes;
    Sj_FCD8 *sj;
    int first_bytes;
    int second_bytes;
    Ck_FCD8 chunk;
    Ck_FCD8 remainder;
    sj = handle->input_sj;
    if (handle->input_sj == 0) {
        return 0;
    }
    block_bytes = channels * 18;
    requested_bytes = (samples / 32) * block_bytes;
    sj->interface->get_chunk(sj, 0, requested_bytes, &chunk);
    second_bytes = (chunk.len / block_bytes) * block_bytes;
    first_bytes = second_bytes;
    memset(chunk.data, 0, first_bytes);
    func_001704D0(&chunk, first_bytes, &chunk, &remainder);
    sj->interface->put_chunk(sj, 1, &chunk);
    sj->interface->unget_chunk(sj, 0, &remainder);
    sj->interface->get_chunk(sj, 0, requested_bytes - first_bytes, &chunk);
    second_bytes = (chunk.len / block_bytes) * block_bytes;
    memset(chunk.data, 0, second_bytes);
    func_001704D0(&chunk, second_bytes, &chunk, &remainder);
    sj->interface->put_chunk(sj, 1, &chunk);
    sj->interface->unget_chunk(sj, 0, &remainder);
    return ((first_bytes + second_bytes) / block_bytes) * 32;
}
