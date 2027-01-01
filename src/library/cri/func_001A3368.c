#include "common.h"

extern const char D_0041F1C8[];

typedef struct Node {
    s32 unknown_00;
    s32 type;
} Node;

s32 func_001A4698(Node *);
void func_001A3A68(Node *, s32, s32);
s32 func_001A3558(Node *, s32, s32, s32);
s32 func_001A3620(Node *, s32, s32);
s32 func_001A4390(Node *, s32, const char *);

s32 func_001A3368(Node *arg0, s32 arg1, s32 arg2)
{
    switch (arg0->type) {
    case 0x11:
        if (func_001A4698(arg0) != 1)
            return func_001A3558(arg0, arg1, arg2, 0);
        func_001A3A68(arg0, arg1, 0x15);
        return func_001A3558(arg0, arg1, arg2, 1);
    case 0x1001:
        func_001A3A68(arg0, arg1, 0x15);
        return func_001A3558(arg0, arg1, arg2, 1);
    case 0x31:
        func_001A3A68(arg0, arg1, 2);
        return func_001A3558(arg0, arg1, arg2, 1);
    case 0x41:
        func_001A3A68(arg0, arg1, 3);
        return func_001A3558(arg0, arg1, arg2, 1);
    case 0x21:
        func_001A3A68(arg0, arg1, 1);
        return func_001A3620(arg0, arg1, arg2);
    case 0x51:
    case 0x101:
    default:
        return func_001A4390(arg0, arg1, D_0041F1C8);
    }
}
