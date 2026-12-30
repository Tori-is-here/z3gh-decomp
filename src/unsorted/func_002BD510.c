/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/menu/mn_help.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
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
#define TASK_SET_FUNC(t, f) ((t)->func = ((f) == NULL) ? NULL : (f))
#endif
typedef struct HelpWork {
    f32 scroll;          
    f32 scrollMax;       
    f32 alpha;           
    s32 fC;              
    s32 f10;             
    s32 f14;             
} HelpWork;
extern void func_002BCB20(void);
extern void func_002BD060(HelpWork *);
extern s32 func_00230260(s32);
void func_002BD4A0(Task *t);
void func_002BD510(Task *t);
void func_002BD510(Task *t)
{
    HelpWork *w;
    f32 a;
    w = t->data.work;
    w->alpha += 0.1f;
    if (!(w->alpha <= 0.8f)) {
        w->alpha = 0.8f;
    }
    func_002BD060(w);
    func_002BCB20();
    if (func_00230260(w->fC) != 0xFF) {
        return;
    }
    w->alpha = 0.8f;
    TASK_SET_FUNC(t, func_002BD4A0);
}
