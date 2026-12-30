/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/story/str_select.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long s64;      /* 64-bit on the EE with Metrowerks (long is 64 bits wide) */
typedef unsigned long u64;
typedef float f32;

#ifndef NULL
#define NULL ((void *)0)
#endif

#endif

#define INCLUDE_ASM(FOLDER, NAME)
#define INCLUDE_RODATA(FOLDER, NAME)
#define INCLUDE_PAD(BYTES)
#define SYSCALL_STUB(NAME, NUM)


#endif

#ifndef MENU_MENU_H
#define MENU_MENU_H


/* A task of the game's scheduler, as the menus see it (created by register_tcb, which copies the name into
   name[] with strncpy(.., 15), sets prio, the two callbacks and links the task into the list sorted by prio). The
   menus keep their work area in data.work and count frames down in data.wait. */
typedef struct TaskData {
    void *work;     /* 0x30 */
    s32 wait;       /* 0x34 */
} TaskData;

typedef struct Task {
    char name[16];              /* 0x00 */
    s32 f10;                    /* 0x10 */
    s32 f14;                    /* 0x14 */
    s32 prio;                   /* 0x18 */
    void (*func)(struct Task *);  /* 0x1C: called every frame */
    void (*func2)(struct Task *); /* 0x20 */
    struct Task *prev;          /* 0x24 */
    struct Task *next;          /* 0x28 */
    s32 f2C;                    /* 0x2C */
    TaskData data;              /* 0x30 */
} Task;

typedef void (*TaskFunc)(Task *);

/* Sets the function a task runs from the next frame on. As an expression: the label of the ?: is not padded to
   8 bytes, while the same test written as an if statement pads it (the original never does). */
#define TASK_SET_FUNC(t, f) ((t)->func = ((f) == NULL) ? NULL : (f))

/* The scheduler (sys area; not named yet). */
extern Task *register_tcb(TaskFunc func, TaskFunc func2, s32 prio, s32 f10, s32 f14, char *name);
extern void retire_tcb_record(Task *task);

/* The heap: alloc(size, flags, source file, line) and free. */
extern void *allocate_pool_block(s32 size, s32 flags, char *file, s32 line);
extern void release_pool_block(void *p);

#endif


typedef struct Vec4 {
    f32 x, y, z, w;
} Vec4 __attribute__((aligned(16)));

/* A data file being read_old_0010A8A8 (queue_file_read_by_id): state 3 once loaded, 0x54 the pointer to its contents. */
typedef struct StrSelectFile {
    char pad0[4];
    s16 state;          /* 0x04 */
    char pad6[0x54 - 6];
    void *data;         /* 0x54 */
} StrSelectFile;

/* The model file's header: 0x14 points to the list of its objects. */
typedef struct StrSelectModel {
    char pad0[0x14];
    s32 *obj;           /* 0x14 */
    char pad18[4];
    s32 *f1C;           /* 0x1C */
} StrSelectModel;

typedef struct StrSelectGlobal {
    StrSelectFile *file[2];
    Task *task;
} StrSelectGlobal;

/* What func_old_0027DAF0 fills in: the level, the seven stats and the experience. */
typedef struct StrSelectInfo {
    s8 level;
    s8 stats[7];
    s32 exp;
} StrSelectInfo;

typedef struct StrSelectWork {
    StrSelectModel *model;  /* 0x00 */
    void *tex;          /* 0x04 */
    s32 f8;             /* 0x08 */
    Task *task;         /* 0x0C */
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28[7];
    f32 f44;
    f32 f48;
    f32 f4C;
    char pad50;
    u8 f51;
    u8 f52;
    char pad53;
    f32 f54;
    u8 f58[7];
    u8 f5F;
    u32 f60;
    u32 f64;
} StrSelectWork;

typedef struct PadState {
    u16 f0;
    char pad2[0xB8 - 2];
} PadState;

extern StrSelectGlobal *g_mode_reset_word_0042853C;
extern char D_00426F68[];
extern char D_00426F78[];
extern char D_00426F88[];
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern f32 D_004960CC[];
extern s16 D_004960B4[];
extern s8 D_0046A5D6[];
extern PadState D_0058664E[];
extern s32 *D_old_00455760[];
extern s16 D_old_005C9F00[];
extern s8 D_004C6F10[];
extern char D_0049C020[];
extern Vec4 D_old_00457E80;
extern Vec4 D_old_00457E90;
extern Vec4 D_old_00457EA0;

extern void set_resource_translation_context(s32, s32);
extern s32 build_render_node_from_source(s32, f32);
extern void func_old_0022C060(s32, f32);
extern void func_old_0022C7D0(s32, s32, f32);
extern void func_old_0022CD00(s32);
extern void flush_render_queue_records(void);
extern void func_old_0022D0E0(s32, s32);
extern void func_old_00136870(s32, s32, Vec4 *, s32, s32, s32);
extern void func_old_001363D0(s32, s32, Vec4 *, s32);
extern void func_old_00137B60(Vec4 *);
extern void flush_render_packet_batch(void);
extern f32 func_0012F140(s32);
extern f32 func_0012F190(s32);
extern void func_old_0027DAF0(s32, StrSelectInfo *);
extern s32 func_old_0027DAE0(s32);
extern s8 func_old_0027DAB0(s32);
extern s8 func_old_0027DAA0(s32);
extern void func_old_0027DB20(s32);
extern void FUN_old_002B5FD0(s64, s64);
extern void func_001F3620(s32, s32);
extern void func_001F3600(s32, s32);
extern void FUN_old_00299240(s32);
extern s32 FUN_old_001F04C0(s32);
extern void func_old_002A8CE0(s32, void *);
extern void cleanup_audio_routes(s32);
extern s32 func_0031C630(void);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern void set_audio_route_gain(s32, f32);
extern s32 request_audio_resource_on_route(s32, s32, s32);
extern void set_audio_route_state(s32, s32);
extern void release_file_request(void *, s32);
extern void relocate_resource_graph(void *);
extern void dispatch_registered_resource_format(void *);
extern void set_render_runtime_word_00231E00(s32);
extern void sample_render_track_c_from_segment_chain(s32, Vec4 *, s32, f32);
extern void func_002828A0(s32);
extern s32 func_00283360(s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_old_0027E040(void);
extern void func_old_0027E120(s32);
extern void func_old_0027E070(void);
extern void memset_00125858(void *, s32, s32);
extern void set_global_flag_001F35C0(void);
extern void *queue_file_read_by_id(s32, s32, s32);
extern void func_0031C640(void);
extern void func_old_0027E7E0(void);

#if 0
/* Helpers of the #if 0 attempts below (the stats of the selected character and the experience to the next level). */
inline s32 StrSelect_NextExp(s32 c, u8 lvl, s32 exp);

inline void StrSelect_GetStats(StrSelectWork *w);
#endif

void FUN_old_002EB890(StrSelectWork *w);

void func_002F5FD0(StrSelectWork *w);

#if 0
/* Not finished: the code is 0x24 bytes short; the 10000-split of f60/f64 is not right yet. */
void FUN_old_002EBBD0(StrSelectWork *w);
#endif
INCLUDE_ASM("asm/nonmatchings/story/str_select", FUN_old_002EBBD0);
void FUN_old_002EBBD0(StrSelectWork *w);

void FUN_old_002EBEA0(StrSelectWork *w);

void func_002F6460(Task *t);

void D_old_002EBFA0(Task *t);

#if 0
/* Matches but for the registers of the stats copy (StrSelect_GetStats: the original keeps the character id in $v1 and the copied bytes in $a0, this gives the opposite) and daddiu a1,zero,1/2 for the player mask (li here). */
void FUN_old_002EBFB0(Task *t);
#endif
INCLUDE_ASM("asm/nonmatchings/story/str_select", FUN_old_002EBFB0);
void FUN_old_002EBFB0(Task *t);

#if 0
/* Matches but for the registers of the stats copy (StrSelect_GetStats, same as FUN_old_002EBFB0). */
void func_002F6700(Task *t);
#endif
INCLUDE_ASM("asm/nonmatchings/story/str_select", func_002F6700);
void func_002F6700(Task *t);

/* Matches but for the frame size (0x60 here, 0x70 in the original: 16 more bytes of locals) and the registers of the D_0046A5D6 ternary (a1/t4 swapped). */
static inline u8 StrSelect_ToU8(int v) {
    return (u8)v;
}

// Found by the permuter (decomp-permuter), kept as it produced it; then pos as a 2-element array by hand (the
// original frame has 16 unused bytes after it).
void func_002F6840(Task *t)
{
  int new_var;
  StrSelectGlobal *g;
  TaskData *d;
  StrSelectWork *w;
  Vec4 pos[2];
  StrSelectFile **new_var2;
  w = t->data.work;
  g = g_mode_reset_word_0042853C;
  d = &t->data;
  if (d->wait != 0)
  {
    if (d->wait == 10)
    {
      cleanup_audio_routes(-1);
    }
    d->wait--;
    return;
  }
  new_var2 = g->file;
  if ((new_var2[1]->state == 3) && (func_0031C630() == 1))
  {
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    set_audio_route_gain(0, D_004960CC[0]);
    request_audio_resource_on_route(0, 0x210B1, 0);
    set_audio_route_state(0, 0);
    w->model = new_var2[0]->data;
    new_var2[0]->data = (void *) 0;
    release_file_request(new_var2[0], 0);
    g->file[0] = (void *) 0;
    w->tex = new_var2[1]->data;
    new_var2[1]->data = (void *) 0;
    release_file_request(g->file[1], 0);
    g->file[1] = (void *) 0;
    relocate_resource_graph(w->model);
    dispatch_registered_resource_format(w->tex);
    w->task = register_tcb(func_002F6460, 0, 0x3000, 8, 2, D_00426F68);
    if (D_004960B4[0] != 0)
    {
      set_render_runtime_word_00231E00(1);
    }
    else
    {
      set_render_runtime_word_00231E00(0);
    }
    {
      s32 v;
      s32 n;
      D_004282F8 = (v = (s32) w->tex);
      D_00428300 = (n = 0x2000);
      D_004282FC = 0;
      set_resource_translation_context(v, n);
      g_mode_render_context_reset_word_00427EB8 = 0;
    }
    w->f10 = build_render_node_from_source(w->model->obj[0], 0.0f);
    sample_render_track_c_from_segment_chain(w->model->f1C[9], pos, -1, 0.0f);
    w->f44 = pos[0].x;
    w->f48 = pos[0].y;
    w->f4C = 60.0f;
    func_002828A0(0);
    new_var = 1;
    w->f8 = func_00283360(StrSelect_ToU8((w->f52 != 0) ? (7) : (1)), StrSelect_ToU8((D_0046A5D6[0] != 0) ? (4) : (2)), new_var, -1, 0, 0, 0, 3);
    w->f54 = 60.0f;
    t->func = (!(func_002F6700 == ((void *) 0))) ? (func_002F6700) : ((void *) 0);
  }
}
void func_002F6840(Task *t);

void initialize_mode_runtime_and_clear_word_002F6AA0(void);

void FUN_old_002EC620(void);

void func_002F6B90(s32 mode);

void func_002F6C50(void);
