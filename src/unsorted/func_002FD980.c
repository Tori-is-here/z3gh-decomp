#include "task_callback.h"
/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/menu/mn_InputPass.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef MENU_MENU_H
#define MENU_MENU_H
typedef struct TaskData {
    void *work;      
    s32 wait;        
} TaskData;
typedef struct Task {
    char name[16];               
    s32 f10;                     
    s32 f14;                     
    s32 prio;                    
    void (*func)(struct Task *);   
    void (*func2)(struct Task *);  
    struct Task *prev;           
    struct Task *next;           
    s32 f2C;                     
    TaskData data;               
} Task;
typedef void (*TaskFunc)(Task *);
#endif
extern s16 func_002FF810();
extern void func_002FF820();
extern void append_render_queue_record();
extern s32 D_004282F8;
extern s32 D_00428300;
extern s32 D_004282FC;
extern s32 D_00427EB8;
extern void func_002FD6A0();
extern void func_00134600(s32, s32);
extern void set_resource_translation_context(s32, s32);
extern void flush_render_queue_records(void);
extern void *D_0042854C;
extern void *build_render_node_from_source(f32, void *);
extern s32 func_002FF800();
extern void func_002FDB70(Task *);
void func_002FD6A0(u8 *task);
void func_002FD860(u8 *task);
void func_002FD980(Task *a0)
{
    u8 *s3;
    s32 s2;
    u16 *s1;
    u8 *s0;
    s32 v;
    s3 = *((u8 **)(((u8 *)a0) + 0x30));
    s0 = D_0042854C;
    flush_render_queue_records();
    func_00134600(0, 0);
    v = *((s32 *)(s0 + 0x10));
    D_004282F8 = v;
    D_00428300 = 0x5000;
    D_004282FC = 0;
    set_resource_translation_context(v, 0x5000);
    D_00427EB8 = 0;
    func_002FD6A0(s3);
    if (*(s3 + 0x60) < 5) {
        s2 = 0;
        s1 = (u16 *)s3;
        s0 = s3;
        do {
            if (*((s16 *)(((u8 *)s1) + 0x50)) != 0xFFFF) {
                append_render_queue_record(*((s32 *)(s0 + 0x4)));
            }
            s2++;
            s1 = s1 + 1;
            s0 = s0 + 4;
        } while (s2 < 0x8);
    }
    flush_render_queue_records();
    func_00134600(0, 0);
    if (func_002FF810(*((s32 *)(s3 + 0x3C))) != 4) {
        return;
    }
    if (func_002FF800(*((s32 *)(s3 + 0x3C))) != 0) {
        set_task_callback(a0, func_002FDB70);
    } else {
        *(s3 + 0x61) = 1;
        *((f32 *)(s3 + 0x40)) = 20.0f;
        *(s3 + 0x60) = 5;
        s0 = D_0042854C;
        v = *((s32 *)(s0 + 0x10));
        D_004282F8 = v;
        D_00428300 = 0x5000;
        D_004282FC = 0;
        set_resource_translation_context(v, 0x5000);
        D_00427EB8 = 0;
        if (*((void **)s3) != 0) {
            collect_render_node_graph(*((void **)s3), 1);
        }
        *((void **)s3) = build_render_node_from_source(0.0f, *((void **)(*((u8 **)(*((u8 **)(s0 + 0xC)) + 0x14)) + 0xC)));
        if (*((void **)(s3 + 0x28)) != 0) {
            collect_render_node_graph(*((void **)(s3 + 0x28)), 1);
            *((void **)(s3 + 0x28)) = 0;
        }
        if (*((void **)(s3 + 0x2C)) != 0) {
            collect_render_node_graph(*((void **)(s3 + 0x2C)), 1);
            *((void **)(s3 + 0x2C)) = 0;
        }
        set_task_callback(a0, func_002FD860);
    }
    func_002FF820(*((s32 *)(s3 + 0x3C)));
    *((s32 *)(s3 + 0x3C)) = 0;
}
