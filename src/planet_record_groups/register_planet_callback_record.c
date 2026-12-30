/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/btb_draw.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct BtbObj BtbObj;
struct BtbObj {
    char pad0[0x10];
    s32 f10;
    char pad14[0x10];
    BtbObj *next;
    BtbObj *prev;
    char pad2C[0x0C];
    s32 f38;
};
void func_001F5130(char *a0);
void func_001F5280(BtbObj *o);
extern char *D_004D27CC[];
extern char *get_resource_header_entry(char *, s32);
extern char *create_ordered_resource_record_with_children(char *, s32, s32);
extern void *register_priority_ordered_record(u32, char *, s32, void *, void *);
extern void *initialize_resource_descriptor(void *, s32);
extern void func_0020C160(void *, void *);
void *register_priority_ordered_record(u32 p0, char *p1, s32 p2, void *p3, void *p4);
typedef struct { u8 b[16]; } __attribute__((aligned(16))) BtbVec16;
extern float D_00404360[4];
extern char D_00420ED8[];
extern void func_001F5130();
extern void func_001F5280();
void register_planet_callback_record(s32 p)
{
    char *r;
    s32 *s0;
    s32 s2;
    r = register_priority_ordered_record(0x85000000, D_00420ED8, 0, func_001F5130, func_001F5280);
    *((s32 *)(r + 0x20)) = *((s32 *)(r + 0x20)) & -0x401;
    *((s32 *)(r + 0x20)) = *((s32 *)(r + 0x20)) | 0x400;
    s0 = (s32 *)(r + 0x30);
    s2 = (s32)D_004D27CC[0];
    s0[1] = (s32)get_resource_header_entry((void *)s2, 0x7D);
    s0[0] = (s32)initialize_resource_descriptor(get_resource_header_entry((void *)s2, 0x7C), 0);
    s0[2] = (s32)create_ordered_resource_record_with_children(get_resource_header_entry((void *)s2, p + 0x6E), 0x2000001, 0);
    {
        float color[4];
        color[0] = D_00404360[0];
        color[1] = D_00404360[1];
        color[2] = D_00404360[2];
        color[3] = D_00404360[3];
        func_0020C160((void *)s0[2], color);
    }
}
