#include "common.h"

extern char D_003B8808[];
extern void (*D_003B8800)(s32, const char *);
extern s32 D_003B8804;

char *strncpy_00128990(char *, const char *, u32);
char *func_00128628(char *, const char *, u32);
void func_001714F0(const char *);

void func_001555F8(const char *arg0, const char *arg1)
{
    strncpy_00128990(D_003B8808, arg0, 255);
    func_00128628(D_003B8808, arg1, 255);
    if (D_003B8800 != NULL)
        D_003B8800(D_003B8804, D_003B8808);
    func_001714F0(D_003B8808);
}
