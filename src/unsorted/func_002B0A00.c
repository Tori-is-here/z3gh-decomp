#include "m2c_prelude.h"
#include "vu_inline.h"

typedef union Code {
    s32 value;
    u16 half[2];
} Code;

typedef struct Event {
    s32 slot;
    u8 unknown_04[4];
    void *task;
    s32 status;
    s32 mode;
    Code code;
    void *file;
    u8 unknown_1C[0x50];
    void *first_file;
    void *second_file;
    u8 unknown_74[0x24];
    s32 unknown_98;
} Event;

extern u8 D_0049C020[];
extern u8 D_0055FA40[];
extern s32 D_0055FA50[];
extern s32 D_004C722C[];
extern Event *D_00428480;
extern void *D_004284A8;
extern s32 D_004284AC;
extern const char D_00426130[], D_00426140[], D_00426190[];
extern const u8 D_0040D8A0[];
extern void func_002A1060(void);
extern void func_002AF560(void);
extern void func_002AF670(s32);
extern s32 func_002AF7C0(s32);
extern void func_0029EF00(s32, s32);
extern void *queue_file_read_by_id(s32, void *, s32);
extern void *register_tcb(void (*)(void *), void *, u32, u32, u32, const char *);
extern void func_002AF4F0(void *);
extern void func_002AF280(void *);
extern void func_002AE1B0(void *);
extern void func_002ED860(u32, s32);
extern void func_002A8C70(void);
extern void func_002A8C40(void);
extern s32 claim_tcb_callback_slot(s32, s32, s32);
extern void set_tcb_callback_slot_word_44(s32, u32);
extern void set_tcb_callback_slot_word_48(s32, u32);
extern void set_tcb_callback_slot_word_4c(s32, u32);
extern void set_tcb_callback_slot_word_50(s32, u32);
extern void set_tcb_callback_slot_word_54(s32, u32);
extern void func_002B0830(s32);

static inline u8 *get_player(void)
{
    u8 *save = D_0049C020;

    return save + (s8)save[0x2AEF0] * 0x1210;
}

static inline void restore_place(void)
{
    u8 *player = get_player() + 0x80;

    vu_copy(D_0055FA40, player + 0x11C0);
    D_0055FA50[0] = *(s32 *)(player + 0x11D0);
    D_004C722C[0] = 0;
}

static inline void start_movie(void)
{
    D_004284AC = 0;
    D_004284A8 = register_tcb(func_002AF4F0, 0, 0xA000, 0x4000, 0, D_00426130);
    func_002ED860(0x3000, 0);
}

static inline void start_menu(s32 code)
{
    Event *event;

    func_002AF560();
    event = D_00428480;
    event->code.value = code;
    switch (event->code.half[0]) {
    case 0:
    case 2:
    case 4:
        start_movie();
    case 1:
    case 5:
        event->first_file = queue_file_read_by_id(0x107A4, 0, 0);
        event->second_file = queue_file_read_by_id(0x107A5, 0, 0);
        event->task = register_tcb(func_002AF280, 0, 0xB000, 0x4000, 0, D_00426140);
        break;
    }
    event->unknown_98 = 0;
}

static inline void claim_slot(void)
{
    Event *event = D_00428480;

    event->slot = claim_tcb_callback_slot(0x1500, 1, 1);
    if (event->slot != -1) {
        set_tcb_callback_slot_word_44(event->slot, (u32)D_0040D8A0);
        set_tcb_callback_slot_word_48(event->slot, (u32)func_002A8C70);
        set_tcb_callback_slot_word_4c(event->slot, (u32)func_002A8C40);
        set_tcb_callback_slot_word_50(event->slot, 0);
        set_tcb_callback_slot_word_54(event->slot, 0);
    }
}

static inline void start_event(s32 file, s32 code)
{
    Event *event;

    func_002AF560();
    event = D_00428480;
    event->file = queue_file_read_by_id(file, 0, 1);
    event->code.value = code;
    event->status = 0;
    event->task = register_tcb(func_002AE1B0, 0, 0x2000, 0x4000, 0, D_00426190);
    claim_slot();
    event = D_00428480;
    func_002B0830(event->slot);
    event->mode = 0;
}

void func_002B0A00(s32 code)
{
    s32 file;
    s32 kind;

    restore_place();
    kind = (code >> 16) & 0xFFFF;
    if (kind != 0x4000) {
        if (kind < 2000) {
            func_002A1060();
            func_002AF670(code);
            if (code == 0x660007)
                get_player()[0x1266] = 0;
        }
    } else {
        start_menu(code);
        return;
    }
    file = func_002AF7C0(kind);
    if (kind != 3000)
        func_0029EF00(code, code | 0x8000);
    start_event(file, code);
}
