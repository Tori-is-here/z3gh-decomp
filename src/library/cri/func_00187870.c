#include "common.h"

typedef struct Text {
    char *data;
    s32 size;
} Text;

void func_00187670(Text *, const char *, const char *, Text *);
void func_001876D0(Text *, const char *, const char *, s32 *);
s32 strcmp_00128290(const char *, const char *);
void func_00187728(Text *, Text *, Text *);

extern const char D_0041D740[];
extern const char D_0041D768[];
extern const char D_0041D770[];
extern const char D_0041D778[];
extern const char D_0041D780[];

void func_00187870(Text *arg0, s32 arg1, Text *arg2)
{
    Text rest;
    Text line;
    s32 value;

    rest.data = arg0->data;
    rest.size = arg0->size;
    arg2->data = NULL;
    arg2->size = 0;
    while (rest.size >= 16) {
        func_00187670(&rest, D_0041D778, D_0041D740, &line);
        if (line.data == NULL)
            return;
        func_001876D0(&line, D_0041D780, D_0041D740, &value);
        if (value == arg1) {
            arg2->data = line.data;
            arg2->size = line.size;
            return;
        }
        func_00187728(arg0, &line, &rest);
    }
}
