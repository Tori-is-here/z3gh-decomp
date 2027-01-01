/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010BE70.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef char *VaL_C048;
typedef int (*PutFn_C048)(void *, int *, int);
int func_0010BE70(PutFn_C048 put, void *arg, int *w, double d);
int func_0010C048(PutFn_C048 put, void *arg, int n, const unsigned char *fmt, VaL_C048 ap)
{
    char buf[32];
    char prefix[32];
    char *end;
    char *cp;
    char *start;
    const char *digits;
    int *pn;
    int flags;
    int width;
    int prec;
    int plen;
    int total;
    int size;
    int i;
    int t;
    int pad;
    int c;
    short ch;
    short z;
    long v;
    unsigned long u;
    char *s;
    float f;

    end = &buf[31];
    total = 0;
    c = *fmt;
    while ((ch = c) != 0) {
        z = (char)ch;
        pn = &n;
        flags = 0;
        width = 0;
        prec = 0;
        plen = 0;
        if (z != '%')
            goto lit;
    again:
        fmt++;
        c = *fmt;
        z = c;
        switch ((char)c) {
        case '-':
            flags |= 1;
            goto again;
        case '+':
            flags |= 2;
            goto again;
        case '0':
            flags |= 4;
            goto again;
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            i = 0;
            do {
                t = i * 10 - '0';
                i = t + (char)c;
                c = *++fmt;
            } while (c >= '0' && c <= '9');
            width = i;
        num:
            if (c == 0)
                goto next;
            fmt--;
            goto again;
        case '.':
            fmt++;
            flags |= 0x20;
            t = (char)*fmt;
            c = *fmt;
            if ((char)t == '*') {
                i = (*(int *)((ap += 8) - 8));
                prec = i < -1 ? -1 : i;
                goto again;
            }
            i = 0;
            while (c >= '0' && c <= '9') {
                t = i * 10 - '0';
                i = t + (char)c;
                c = *++fmt;
            }
            prec = i < -1 ? -1 : i;
            goto num;
        case ' ':
            flags |= 8;
            goto again;
        case '#':
            flags |= 0x10;
            goto again;
        case 'l':
            flags |= 0x40;
            goto again;
        case 'h':
            flags |= 0x80;
            goto again;
        case 'o':
            if (flags & 0x40)
                u = (*(unsigned long *)((ap += 8) - 8));
            else if (flags & 0x80)
                u = (*(unsigned short *)((ap += 8) - 8));
            else
                u = (*(unsigned int *)((ap += 8) - 8));
            cp = end;
            if (u == 0) {
                if (!(flags & 0x20) || prec != 0)
                    *cp-- = '0';
            } else {
                do {
                    *cp-- = (u & 7) + '0';
                    u >>= 3;
                } while (u);
                if (flags & 0x10)
                    *cp-- = '0';
            }
            start = cp + 1;
            size = end - cp;
            goto out;
        case 'x':
            digits = "0123456789abcdef";
            if (flags & 0x10) {
                prefix[0] = '0';
                prefix[1] = 'x';
                plen = 2;
            }
            goto hex;
        case 'X':
            digits = "0123456789ABCDEF";
            if (flags & 0x10) {
                prefix[0] = '0';
                prefix[1] = 'X';
                plen = 2;
            }
        hex:
            if (flags & 0x40)
                u = (*(unsigned long *)((ap += 8) - 8));
            else if (flags & 0x80)
                u = (*(unsigned short *)((ap += 8) - 8));
            else
                u = (*(unsigned int *)((ap += 8) - 8));
            cp = end;
            if (u == 0) {
                plen = 0;
                if (!(flags & 0x20) || prec != 0)
                    *cp-- = '0';
            } else {
                do {
                    *cp-- = digits[u & 0xF];
                    u >>= 4;
                } while (u);
            }
            start = cp + 1;
            size = end - cp;
            goto out;
        case 'd':
        case 'i':
            if (flags & 0x40)
                v = (*(long *)((ap += 8) - 8));
            else if (flags & 0x80)
                v = (*(short *)((ap += 8) - 8));
            else
                v = (*(int *)((ap += 8) - 8));
            cp = end;
            if (v >= 0) {
                if (flags & 2) {
                    prefix[0] = '+';
                    plen = 1;
                } else if (flags & 8) {
                    prefix[0] = ' ';
                    plen = 1;
                }
            } else {
                prefix[0] = '-';
                plen = 1;
            }
            if (v == 0) {
                if (!(flags & 0x20) || prec != 0)
                    *cp-- = '0';
            } else {
                if (v < 0)
                    v = -v;
                while (v) {
                    *cp-- = v % 10 + '0';
                    v /= 10;
                }
            }
            start = cp + 1;
            size = end - cp;
            goto out;
        case 'u':
            if (flags & 0x40)
                u = (*(unsigned long *)((ap += 8) - 8));
            else if (flags & 0x80)
                u = (*(unsigned short *)((ap += 8) - 8));
            else
                u = (*(unsigned int *)((ap += 8) - 8));
            cp = end;
            if (u == 0) {
                if (!(flags & 0x20) || prec != 0)
                    *cp-- = '0';
            } else {
                do {
                    *cp-- = u % 10 + '0';
                    u /= 10;
                } while (u);
            }
            start = cp + 1;
            size = end - cp;
            goto out;
        case 'e':
        case 'f':
            f = (*(double *)((ap += 8) - 8));
            if (f == 0) {
                total += put(arg, pn, '0');
                c = *fmt;
            } else {
                total += func_0010BE70(put, arg, pn, f);
                c = *fmt;
            }
            goto next;
        case 's':
            s = (*(char **)((ap += 8) - 8));
            if (s == 0) {
                put(arg, pn, '(');
                put(arg, pn, 'n');
                put(arg, pn, 'u');
                put(arg, pn, 'l');
                put(arg, pn, 'l');
                put(arg, pn, ')');
                c = *fmt;
                goto next;
            }
            cp = s;
            if (flags & 0x20) {
                for (i = 0; i < prec && *cp++; i++)
                    ;
                size = i;
            } else {
                for (size = 0; *cp; cp++)
                    size++;
            }
            start = s;
            goto out;
        case 'c':
            cp = end;
            v = (*(char *)((ap += 8) - 8));
            flags |= 0x100;
            prec = 1;
            *cp-- = v;
            start = cp + 1;
            size = end - cp;
            goto out;
        case 'p':
            u = (*(unsigned int *)((ap += 8) - 8));
            digits = "0123456789abcdef";
            cp = end;
            if (u == 0) {
                if (!(flags & 0x20) || prec != 0)
                    *cp-- = '0';
            } else {
                do {
                    *cp-- = digits[u & 0xF];
                    u >>= 4;
                } while (u);
            }
            prefix[0] = '0';
            prefix[1] = 'x';
            plen = 2;
            start = cp + 1;
            size = end - cp;
            goto out;
        default:
            if ((char)z == 0)
                goto next;
            cp = end;
            flags |= 0x100;
            prec = 1;
            *cp-- = (char)c;
            break;
        }
        size = end - cp;
        start = cp + 1;
    out:
        if (size < prec)
            prec -= size;
        else
            prec = 0;
        width = width - size - plen - prec;
        cp = start + size;
        if (flags & 0x100)
            pad = (flags & 4) && width > 0 ? '0' : ' ';
        else
            pad = (flags & 0x24) == 4 && width > 0 ? '0' : ' ';
        if (flags & 1) {
            for (i = 0; i < plen; i++)
                total += put(arg, pn, prefix[i]);
            for (i = 0; i < prec; i++)
                total += put(arg, pn, '0');
            while (start < cp)
                total += put(arg, pn, *start++);
            for (i = 0; i < width; i++)
                total += put(arg, pn, ' ');
            c = *fmt;
        } else if (flags & 4) {
            if (pad == '0') {
                for (i = 0; i < plen; i++)
                    total += put(arg, pn, prefix[i]);
                for (i = 0; i < width; i++)
                    total += put(arg, pn, pad);
            } else {
                for (i = 0; i < width; i++)
                    total += put(arg, pn, pad);
                for (i = 0; i < plen; i++)
                    total += put(arg, pn, prefix[i]);
            }
            for (i = 0; i < prec; i++)
                total += put(arg, pn, '0');
            while (start < cp)
                total += put(arg, pn, *start++);
            c = *fmt;
        } else {
            for (i = 0; i < width; i++)
                total += put(arg, pn, pad);
            for (i = 0; i < plen; i++)
                total += put(arg, pn, prefix[i]);
            for (i = 0; i < prec; i++)
                total += put(arg, pn, '0');
            while (start < cp)
                total += put(arg, pn, *start++);
            c = *fmt;
        }
        goto next;
    lit:
        if (z == 0)
            goto next;
        total += put(arg, pn, z);
        c = *fmt;
    next:
        if (c)
            fmt++;
        ch = *fmt;
        c = ch;
    }
    put(arg, &n, 0);
    return total;
}
