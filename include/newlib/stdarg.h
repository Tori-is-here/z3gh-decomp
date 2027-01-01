/* Stand-in for the compiler's own <stdarg.h>, written for this project (ee-gcc 2.96, PlayStation 2). */
#ifndef _STDARG_H
#define _STDARG_H
typedef __builtin_va_list __gnuc_va_list;
typedef __gnuc_va_list va_list;
#define va_start(v,l) __builtin_stdarg_start((v),l)
#define va_end __builtin_va_end
#define va_arg __builtin_va_arg
#endif
