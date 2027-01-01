#include "common.h"

typedef struct Short {
    char text[2];
} Short;

extern char D_003C9F60[];
extern const Short D_0041AC90;

void func_00128160(char *, const char *);
u32 strlen_001284F0(const char *);

void func_00168F58(const char *arg0)
{
    char last;

    if (arg0 == NULL) {
        D_003C9F60[0] = 0;
        return;
    }
    if (arg0[0] != '/' && arg0[0] != '\\')
        *(Short *)D_003C9F60 = D_0041AC90;
    else
        D_003C9F60[0] = 0;
    func_00128160(D_003C9F60, arg0);
    last = arg0[strlen_001284F0(arg0) - 1];
    if (last == '/' || last == '\\')
        D_003C9F60[strlen_001284F0(D_003C9F60) - 1] = 0;
}
