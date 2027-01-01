#include "common.h"

extern char *D_003DEB3C;
extern s32 D_003DEB38;
extern char *D_003DEB44;
extern char *D_003DEB48;

void *memset(void *, s32, u32);
char *strcpy_001283D8(char *, const char *);
u32 strlen_001284F0(const char *);

typedef struct Text {
    char text[274];
} Text;

extern const Text D_0041EE80;

void func_001A1040(void)
{
    Text text = D_0041EE80;

    if (D_003DEB3C) {
        memset(D_003DEB3C, 0, D_003DEB38);
        D_003DEB44 = D_003DEB3C;
        strcpy_001283D8(D_003DEB44, text.text);
        D_003DEB44 += strlen_001284F0(text.text);
        D_003DEB48 = D_003DEB44;
    }
}
