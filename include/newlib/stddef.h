/* Stand-in for the compiler's own <stddef.h>, written for this project (ee-gcc 2.96, PlayStation 2). */
#ifndef _STDDEF_H
#define _STDDEF_H
#ifndef _SIZE_T_DEFINED
#define _SIZE_T_DEFINED
typedef unsigned int size_t;
#endif
typedef int ptrdiff_t;
#ifndef __WCHAR_T_DEFINED
#define __WCHAR_T_DEFINED
typedef int wchar_t;
#endif
typedef unsigned int wint_t;
#undef NULL
#define NULL ((void *)0)
#define offsetof(t,m) ((size_t)&((t *)0)->m)
#endif
