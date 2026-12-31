#include "m2c_prelude.h"
#include "task_callback.h"
#include "vu_inline.h"

typedef struct Task {
    u8 unknown_00[0x1C];
    void (*callback)(struct Task *);
} Task;

typedef struct Script {
    u8 unknown_000[0xC];
    s32 flags;
    u8 unknown_010[0x20];
    s32 count;
    s32 *cursor;
    u8 unknown_038[8];
    void *picture_task;
    void *picture_files[2];
    s32 unknown_04C;
    s32 unknown_050;
    s32 unknown_054;
    s32 unknown_058;
    s32 unknown_05C;
    f32 picture_time;
    s32 unknown_064;
    s32 picture_state;
    u8 unknown_06C[0x30];
    void *shop_task;
    s32 shop;
    s32 shop_count;
    s32 shop_items[7];
    s8 has_own_items;
    u8 unknown_0C5[3];
    void *file;
    s32 opcode;
    s32 argument;
    s32 position;
    s32 size;
    u8 unknown_0DC[4];
    f32 view[4];
    s32 view_time;
    s32 picture;
    s32 item_count;
    s32 unknown_0FC;
    s32 items[4];
    s32 is_new[4];
    s32 unknown_120;
    s32 price;
    u8 unknown_128[8];
    s32 effect;
    s32 unknown_134;
    s32 unknown_138;
    s32 unknown_13C;
    s32 unknown_140;
} Script;

typedef struct Progress {
    s32 values[0x470];
    f32 position[4];
    s32 place;
    u8 unknown_11D4[0x11];
    s8 unknown_11E5;
    s8 unknown_11E6;
    u8 unknown_11E7[9];
    s16 items[7];
    u8 unknown_11FE[0x12];
} Progress;

typedef struct Save {
    s32 flags[32];
    Progress progress[38];
    u8 unknown_2AEE0[0x39];
    u8 owned[0x263];
} Save;

typedef struct Action {
    u8 unknown_00[0xD];
    u8 limit;
    u8 unknown_0E[0x1A];
} Action;

typedef struct Place {
    f32 position[4];
    s32 number;
} Place;

extern Script *D_00428480;
extern Save D_0049C020;
extern volatile s8 D_004C6F10[];
extern u8 D_004C6F39[];
extern Action g_character_action_metadata_records[];
extern s16 D_0042279E[];
extern u64 D_00428490;
extern s32 D_00428488, D_00427CB0, D_00427CB4, D_00427CB8, D_00427CBC;
extern s32 D_0055FCC0[];
extern Place D_0055FA60;
extern s8 D_004284A0;
extern char D_0055FFA0[][16];
extern s8 D_00560130[];
extern const char D_00426120[], D_004261F8[];
extern s32 func_00271E40(s32, u64, u8 *);
extern s32 func_00289EF0(s32, s32, s32, s32);
extern void func_0029EC30(char *, s32);
extern void func_0029EE00(s32, s32);
extern void func_0029EE50(s32, s32);
extern void func_0029EEA0(s32, s32, s32, s32);
extern void func_0029EFB0(s32);
extern s32 func_0029F020(s32, s32, s32, f32 *, f32);
extern void func_0029F110(void);
extern void func_002A71B0(s32, s32);
extern void func_002A7D50(s32);
extern void func_002A7D70(s32);
extern void func_002A8430(Task *);
extern s32 func_002A85B0(void);
extern void func_002ACA20(Task *);
extern void func_002AD080(Task *);
extern void func_002AD250(Task *);
extern void *memset(void *, s32, u32);
extern void *queue_file_read_by_id(s32, s32, s32);
extern void *register_tcb(void *, s32, s32, s32, s32, const char *);
extern void set_scene_control_entry_values(s32, s32, s32);
extern char *strcpy_001283D8(char *, const char *);

static inline void show_picture(void)
{
    Script *script = D_00428480;

    if (script != 0) {
        script->picture_task = 0;
        script->unknown_04C = 0;
        script->unknown_050 = 0;
        script->unknown_054 = 0;
        script->unknown_058 = 0;
        script->unknown_05C = 0;
        script->picture_time = 10.0f;
        script->unknown_064 = 0;
        script->picture_state = 0;
    }
    script->picture_files[0] = queue_file_read_by_id(0x10755, 0, 1);
    script->picture_files[1] = queue_file_read_by_id(0x10756, 0, 1);
    script->picture_task = register_tcb(func_002A8430, 0, 0x9000, 0x4000, 0, D_00426120);
    script->picture_state = 1;
}

static inline void add_item(s32 number)
{
    Save *save = &D_0049C020;

    if (D_004C6F39[number] < g_character_action_metadata_records[number].limit) {
        save->owned[number]++;
        if (number >= 457 && number < 495)
            D_00428490 |= 1L << D_0042279E[number];
    }
}

static inline void set_view(Script *script, s32 x, f32 y, s32 z, s32 time)
{
    script->view[0] = x;
    script->view[1] = y;
    script->view[2] = z;
    script->view[3] = 1.0f;
    script->view_time = time;
    script->unknown_140 = 0;
}

static inline void set_place(f32 *position, s32 number)
{
    Place *place = &D_0055FA60;

    vu_copy(place->position, position);
    place->number = number;
}

static inline s32 is_flag_set(s32 number)
{
    s32 word = number / 16;
    s32 shift = number % 16;

    number = 3 << (shift * 2);
    return number & D_0049C020.flags[word];
}

static inline void add_name(const char *source, s32 value)
{
    memset(D_0055FFA0[D_004284A0], 0, 16);
    strcpy_001283D8(D_0055FFA0[D_004284A0], source);
    D_00560130[D_004284A0] = value;
    D_004284A0++;
}

static inline void copy_name(char *name, const char *source)
{
    s32 i;

    memset(name, 0, 16);
    for (i = 0; i < 16; i++) {
        if (source[i] == 0)
            break;
        name[i] = source[i];
    }
}

/* Runs the next command of a story script. */
void func_002AD510(Task *task)
{
    s32 first;
    Progress *progress;
    s32 second;
    Script *script;
    Save *save;
    s32 opcode;
    s32 i;
    s32 j;

    script = D_00428480;
    save = &D_0049C020;
    progress = &save->progress[D_004C6F10[0]];
    if (script->position >= script->count) {
        script->flags |= 2;
        set_task_callback(task, func_002AD080);
        return;
    }
    script->cursor++;
    opcode = script->cursor[0];
    first = script->cursor[1];
    second = script->cursor[2];
    script->cursor += 2;
    script->position++;
    switch (opcode) {
    case 0x11:
        D_00428488 = second;
        return;
    case 0x12:
        script->picture = second;
        func_00289EF0(0x8000, 0, 0x11402000, 0);
        show_picture();
        return;
    case 0x26:
        func_002A7D70(second);
        script->price = func_002A85B0();
        func_002A7D50(-script->price);
        return;
    case 0x27: {
        s32 index = D_004C6F10[0];
        Progress *current = &save->progress[index];

        current->unknown_11E5 = 1;
    }
        return;
    case 0x28: {
        s32 index = D_004C6F10[0];
        Progress *current = &save->progress[index];

        current->unknown_11E6 = 1;
    }
        return;
    case 0x35:
        script->items[script->item_count] = second;
        if (save->owned[script->items[script->item_count]] >= first) {
            script->items[script->item_count] = -1;
            break;
        }
    case 0x13:
        script->items[script->item_count] = second;
        if (save->owned[script->items[script->item_count]] == 0)
            script->is_new[script->item_count] = 1;
        add_item(script->items[script->item_count]);
        script->item_count++;
        return;
    case 0x2B:
        script->items[script->item_count] = second;
        script->items[script->item_count] =
            func_00271E40(script->items[script->item_count], D_00428490, save->owned);
        if (script->items[script->item_count] > 0) {
            if (save->owned[script->items[script->item_count]] == 0)
                script->is_new[script->item_count] = 1;
            add_item(script->items[script->item_count]);
        }
        script->item_count++;
        return;
    case 0x29:
        script->shop = first;
        script->shop_count = 0;
        script->has_own_items = 1;
        script->shop_task = register_tcb(func_002ACA20, 0, 0x1000, 0x4000, 0, D_004261F8);
        for (i = 0; i < 7; i++) {
            script->shop_items[i] = (script->cursor[i] & 0xFFF) | 0x1000;
            if (script->shop_items[i] != -1)
                script->shop_count++;
        }
        script->cursor += 6;
        return;
    case 0x2A:
        script->shop = first;
        script->shop_count = 0;
        script->has_own_items = 0;
        script->shop_task = register_tcb(func_002ACA20, 0, 0x1000, 0x4000, 0, D_004261F8);
        for (j = 0; j < 7; j++) {
            script->shop_items[j] = progress->items[j];
            if (script->shop_items[j] != -1)
                script->shop_count++;
        }
        return;
    case 0x14:
        D_00427CB0 = second;
        return;
    case 0x32:
        D_00427CB8 = 0x40000004;
        return;
    case 0x15:
        D_00427CBC = second;
        return;
    case 0xF:
        D_0055FCC0[0] = second;
        return;
    case 0x2C:
        set_view(script, second, 400.0f, script->cursor[1], script->cursor[2]);
        script->cursor += 2;
        return;
    case 0x33:
        script->unknown_134 = second;
        return;
    case 0x2D:
        script->unknown_138 = second;
        return;
    case 0x2E:
        script->unknown_13C = second;
        return;
    case 0x2F:
        script->effect = second;
        if (script->effect >= 3)
            script->effect = 0;
        return;
    case 0x36:
        set_place(progress->position, progress->place);
        return;
    case 0x18: {
        s32 kind = script->cursor[1];
        s32 frames = script->cursor[2];
        f32 position[4] = {0};
        f32 angle;

        position[0] = script->cursor[3];
        position[1] = script->cursor[4];
        position[2] = script->cursor[5];
        angle = script->cursor[6];
        script->cursor += 6;
        func_0029F020(second, kind, frames, position, angle);
        return;
    }
    case 0x30: {
        s32 kind = script->cursor[1];
        s32 frames = script->cursor[2];
        f32 position[4] = {0};
        f32 angle;
        f32 flag;

        position[0] = script->cursor[3];
        position[1] = script->cursor[4];
        position[2] = script->cursor[5];
        angle = script->cursor[6];
        flag = script->cursor[7];
        script->cursor += 7;
        if (is_flag_set(flag))
            func_0029F020(second, kind, frames, position, angle);
        return;
    }
    case 0x34:
        D_00427CB4 = second;
        return;
    case 0x16:
        func_0029F110();
        return;
    case 0x17:
        func_0029EFB0(second);
        func_0029EFB0(second | 0x8000);
        return;
    case 0x31: {
        s32 value = script->cursor[1];
        s32 index;
        Progress *current;

        script->cursor++;
        index = D_004C6F10[0];
        current = &save->progress[index];
        current->values[second] = value;
        return;
    }
    case 0x1F: {
        s32 number = script->cursor[1];
        s32 kind = script->cursor[2];
        s32 value = script->cursor[3];

        script->cursor += 3;
        func_0029EEA0(second, (number & 0x1F) * 4 + 0x20000000, kind, value);
        return;
    }
    case 0x22:
        func_0029EE50(second, script->cursor[1]);
        script->cursor++;
        return;
    case 0x23: {
        s32 value = script->cursor[1];

        script->cursor++;
        func_0029EE00(second, value);
        return;
    }
    case 0x24: {
        s32 value = script->cursor[1];
        s32 other = script->cursor[2];

        script->cursor += 2;
        set_scene_control_entry_values(second, value, other);
        return;
    }
    case 0x1D: {
        const char *source = (const char *)script->cursor;
        char name[16];
        s32 value;

        memset(name, 0, 16);
        strcpy_001283D8(name, source);
        value = script->cursor[4];
        script->cursor += 4;
        add_name(name, value);
        return;
    }
    case 0x1E: {
        const char *source = (const char *)script->cursor;
        char name[16];
        s32 value;

        copy_name(name, source);
        value = script->cursor[4];
        script->cursor += 4;
        func_0029EC30(name, value);
        return;
    }
    case 0xD:
    case 0xE:
        func_002A71B0(first, second);
        return;
    case 0:
    case 9:
        return;
    case 3: {
        s32 size = script->cursor[0];

        script->cursor++;
        second = script->cursor[1];
        script->size = size;
    }
    default:
        script->file = queue_file_read_by_id(second, 0, 1);
        script->opcode = opcode;
        script->argument = first;
        set_task_callback(task, func_002AD250);
        return;
    }
}
