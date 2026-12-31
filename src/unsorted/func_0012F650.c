#include "m2c_prelude.h"
typedef char *va_list;

/* x, y and format arrive in registers; the other register arguments are saved in front of the stack
 * arguments. */
static inline s32 get_named_argument_count(void)
{
    s32 count = 3;

    return count;
}

#define va_start(list, last)                                                                                 \
    ((list) = (va_list)__builtin_next_arg(last) -                                                            \
              (get_named_argument_count() >= 8 ? 0 : (8 - get_named_argument_count()) * 8))
extern s32 func_0012CA90(char *, const char *, va_list);
extern void func_0012F5E0(s32, s32, char *);

void func_0012F650(s32 x, s32 y, const char *format, ...)
{
    char text[0x100];
    va_list arguments;

    va_start(arguments, format);
    func_0012CA90(text, format, arguments);
    func_0012F5E0(x, y, text);
}
