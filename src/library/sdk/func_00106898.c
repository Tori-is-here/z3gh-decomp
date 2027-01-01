/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_00104BE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    char pad[0x878];
    int f878;
} Dec6898;
typedef struct {
    void (*f[11])(Dec6898 *);
} Tab6898;
extern Tab6898 D_00414720;
void func_00106C08(Dec6898 *);
void func_00106C00(Dec6898 *);
void func_00106AA0(Dec6898 *, int);
unsigned int func_00104810(Dec6898 *, int);
unsigned int func_00104728(Dec6898 *, int);
void func_00106898(Dec6898 *dec)
{
    Tab6898 ext = D_00414720;
    unsigned int code;
    unsigned int id;

    func_00106C08(dec);
    while (func_00104810(dec, 24) != 1 && !dec->f878)
        func_00106AA0(dec, 8);
    while ((code = func_00104810(dec, 32)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            func_00106C00(dec);
            id = func_00104728(dec, 4);
            id = id > 10 ? 0 : id;
            ext.f[id](dec);
            func_00106C08(dec);
            while (func_00104810(dec, 24) != 1 && !dec->f878)
                func_00106AA0(dec, 8);
        } else {
            func_00106C00(dec);
            func_00106C08(dec);
            while (func_00104810(dec, 24) != 1 && !dec->f878)
                func_00106AA0(dec, 8);
        }
    }
}
