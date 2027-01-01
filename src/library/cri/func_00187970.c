#include "common.h"

typedef struct Text {
    const char *text;
    s32 length;
} Text;

extern const char D_0041D738[];
extern const char D_0041D740[];
extern const char D_0041D748[];
extern const char D_0041D750[];
extern const char D_0041D788[];

void func_001876D0(Text *, const char *, const char *, s32 *);
void func_00187670(Text *, const char *, const char *, Text *);
void func_00187728(Text *, Text *, Text *);
s32 func_00187BA8(s32, s32, s32, s32);

void func_00187970(Text *arg0, s32 arg1, s32 arg2, s32 arg3, Text *arg4)
{
    Text rest;
    Text found;
    Text best;
    Text next;
    s32 base;
    s32 size;
    s32 offset;
    s32 extra;

    rest.text = arg0->text;
    rest.length = arg0->length;
    arg4->text = 0;
    arg4->length = 0;
    func_001876D0(arg0, D_0041D738, D_0041D740, &base);
    func_00187670(&rest, D_0041D788, D_0041D740, &found);
    if (found.text == 0)
        return;
    best = found;
    func_001876D0(&best, D_0041D748, D_0041D740, &size);
    func_00187728(arg0, &best, &rest);
    if (func_00187BA8(size + arg3, base, arg1, arg2) != 1)
        return;
    if (rest.length >= 16) {
        do {
            func_00187670(&rest, D_0041D788, D_0041D740, &found);
            if (found.text == 0)
                goto out;
            next = found;
            func_001876D0(&next, D_0041D748, D_0041D740, &offset);
            func_00187728(arg0, &next, &rest);
            if (func_00187BA8(offset + arg3, base, arg1, arg2) != 1)
                goto out;
            best = next;
            size = offset;
        } while (rest.length >= 16);
    }
out:
    func_001876D0(&best, D_0041D750, D_0041D740, &extra);
    if (func_00187BA8(size + extra + arg3, base, arg1, arg2) == 1)
        return;
    arg4->text = best.text;
    arg4->length = best.length;
}
