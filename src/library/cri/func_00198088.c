/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct MovieObject {
    u8 pad_0038[0x38];
    int field_0038;
    u8 pad_003c[0x1c70 - 0x3c];
    void *field_1c70;
    u8 pad_1c74[0x2040 - 0x1c74];
    void *field_2040;
} MovieObject;
extern int func_0019E0E8(MovieObject *, int);
extern int func_00198220(MovieObject *, void *);
extern void *func_00182530(void);
extern int func_00191D58(MovieObject *, int);
extern void func_00198600(void);
extern void func_00199F80(MovieObject *);
extern int func_0017FF40(void *, void (*)(void), MovieObject *);
extern void func_001987B0(void *);
extern int func_00182738(void *, int, int);
int func_00198088(MovieObject *movie)
{
    void *movie_data;
    void *movie_slot;
    int result;
    if (func_0019E0E8(movie, 5) == 0) {
        return 0;
    }
    movie_data = &movie->field_2040;
    movie->field_1c70 = movie_data;
    result = func_00198220(movie, movie_data);
    if (result != 0) {
        return result;
    }
    func_00199F80(movie);
    movie_slot = func_00182530();
    if (movie_slot == 0) {
        return func_00191D58(movie, (int)0xff000f0a);
    }
    if (func_0017FF40(movie_slot, func_00198600, movie) != 0) {
        func_001987B0(movie_slot);
        return func_00191D58(movie, (int)0xff000f0b);
    }
    func_00182738(movie_slot, 1, func_0019E0E8(movie, 0));
    func_00182738(movie_slot, 2, func_0019E0E8(movie, 1));
    func_00182738(movie_slot, 3, 0);
    func_00182738(movie_slot, 4, 0);
    func_00182738(movie_slot, 5, 0);
    func_00182738(movie_slot, 6, movie->field_0038);
    func_00182738(movie_slot, 7, 0x7fffffff);
    func_00182738(movie_slot, 8, 0);
    func_00182738(movie_slot, 9, 0);
    *(void **)movie_data = movie_slot;
    return 0;
}
