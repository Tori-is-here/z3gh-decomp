#include "m2c_prelude.h"
// 3.0.1b95|-O4,p|func_002FDB70

#include "task_callback.h"

typedef struct Node Node;

typedef struct Board {
    Node *background;
    Node *letters[8];
    u8 unknown_24[4];
    Node *panel;
    Node *cursor;
    u8 unknown_30[0xC];
    void *dialog;
    f32 timer;
    f32 x;
    f32 y;
    u16 key;
    u16 count;
    s16 text[8];
    u8 state;
    u8 is_done;
    u8 is_full;
} Board;

typedef struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x10];
    Board *board;
} Task;

typedef struct Models {
    u8 unknown_00[0x14];
    void **sources;
} Models;

typedef struct Resources {
    u8 unknown_00[0xC];
    Models *models;
    u8 *data;
} Resources;

typedef struct Pad {
    u16 buttons;
    u8 unknown_02[0xB6];
} Pad;

typedef struct Stick {
    s8 value;
    u8 unknown_01[0xB7];
} Stick;

extern Resources *D_0042854C;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern s8 D_0046A5D6[];
extern Pad D_0058664C[], D_0058664E[], D_00586652[];
extern Stick D_005866AA[], D_005866AB[];
extern f32 D_004960D0[];
extern void flush_render_queue_records(void);
extern void func_00134600(s32, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void func_002FD6A0(Board *);
extern void append_render_queue_record(Node *);
extern void func_002BD7D0(u64, u8);
extern void func_00145200(s32, s32, f32);
extern void func_00145040(s32, s32, s32, s32);
extern s32 func_00122108(s32);
extern void func_002FD1C0(Board *, s16);
extern void func_002FD440(Board *);
extern void *func_002FF8B0(s32);
extern void func_002FD980(void *);
extern void func_002FD860(void *);
extern void collect_render_node_graph(Node *, s32);
extern Node *build_render_node_from_source(void *, f32);

static inline s32 is_held(s32 mask)
{
    return D_0058664C[*(s8 *)D_0046A5D6].buttons & mask;
}

static inline s32 is_pressed(s32 mask)
{
    return D_0058664E[*(s8 *)D_0046A5D6].buttons & mask;
}

static inline s32 is_repeated(s32 mask)
{
    return D_00586652[*(s8 *)D_0046A5D6].buttons & mask;
}

static inline void select_resources(u8 *data)
{
    D_004282F8 = data;
    D_00428300 = 0x5000;
    D_004282FC = 0;
    set_resource_translation_context(data, 0x5000);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline void draw(Board *board)
{
    Resources *resources = D_0042854C;
    s32 i;

    flush_render_queue_records();
    func_00134600(0, 0);
    select_resources(resources->data);
    func_002FD6A0(board);
    if (board->state < 5) {
        for (i = 0; i < 8; i++) {
            if (board->text[i] != 0xFFFF)
                append_render_queue_record(board->letters[i]);
        }
    }
    flush_render_queue_records();
    func_00134600(0, 0);
}

static inline f32 get_step(const s8 *value)
{
    return func_00122108(*value) > 4 ? 0.0625f * *value : 0.0f;
}

static inline void finish(Task *task, Board *board)
{
    Resources *resources = D_0042854C;

    select_resources(resources->data);
    if (board->background != NULL)
        collect_render_node_graph(board->background, 1);
    board->background = build_render_node_from_source(resources->models->sources[3], 0.0f);
    if (board->panel != NULL) {
        collect_render_node_graph(board->panel, 1);
        board->panel = NULL;
    }
    if (board->cursor != NULL) {
        collect_render_node_graph(board->cursor, 1);
        board->cursor = NULL;
    }
    set_task_callback(task, func_002FD860);
}

static inline void place_row(Board *board, s32 row)
{
    board->y = 15.0f + (5.0f + 30.0f * row);
}

static inline void place_column(Board *board, s32 column)
{
    board->x = 15.0f + (8.0f + 30.0f * column);
}

static inline void shift(Board *board)
{
    board->x -= 7.0f;
    board->y += 7.0f;
}

static inline void update_key(Board *board)
{
    if (board->x < 8.0f || !(board->x <= 473.0f) || board->y < 5.0f || !(board->y < 155.0f)) {
        board->key = 0xFFFF;
        return;
    }
    if (board->x < 397.0f) {
        s16 x = board->x - 8.0f;
        s16 column = x / 30;
        s16 y = board->y - 5.0f;
        s16 row = y / 30;

        board->key = column + row * 13;
    } else {
        s16 y = board->y - 5.0f;
        s16 row = y / 30;

        board->key = row + 0x100;
    }
}

static inline void open_dialog(Task *task)
{
    Board *board = task->board;

    board->dialog = func_002FF8B0(6);
    set_task_callback(task, func_002FD980);
}

/* The screen for typing in a text of up to 8 letters: moves the cursor with the stick or the buttons, adds
 * and removes letters, and hands the finished text on or leaves. */
void func_002FDB70(Task *task)
{
    Board *board = task->board;
    u16 key = board->key;

    draw(board);
    if (is_pressed(1)) {
        func_002BD7D0(0x0100004200000002, 1 << *(s8 *)D_0046A5D6);
        return;
    }
    if (board->state == 2) {
        if (is_pressed(0x4000)) {
            board->state = 3;
            if (board->key < 0x40) {
                play_sound(3);
                board->text[board->count] = board->key;
                func_002FD1C0(board, board->count);
                if (board->count <= 6)
                    board->count++;
                else
                    board->is_full = 1;
            } else if (board->key == 0x102) {
                if (board->count > 0) {
                    play_sound(2);
                    board->count--;
                }
            } else if (board->key == 0x103) {
                if (board->count <= 6 && board->text[board->count] != 0xFFFF) {
                    play_sound(2);
                    board->count++;
                }
            }
        }
    } else if (!(is_held(0x4008))) {
        board->state = 2;
        if (board->is_full != 0) {
            board->is_full = 0;
            board->x = 434.5f;
            board->y = 140.0f;
        }
        if (board->key == 0x104) {
            play_sound(3);
            open_dialog(task);
            return;
        }
    }
    if (board->state != 3) {
        s32 pad = *(s8 *)D_0046A5D6;

        board->x += get_step(&D_005866AA[pad].value);
        board->y += get_step(&D_005866AB[pad].value);
        if (board->x < 0.0f)
            board->x = 0.0f;
        else if (board->x > 480.0f)
            board->x = 480.0f;
        if (board->y < 0.0f)
            board->y = 0.0f;
        else if (board->y > 160.0f)
            board->y = 160.0f;
        if (is_repeated(0xF0)) {
            s32 column = (board->x - 8.0f) / 30.0f;
            s32 row = (board->y - 5.0f) / 30.0f;

            if (is_repeated(0x80)) {
                if (column <= 0 || !(board->x <= 473.0f))
                    board->x = 434.5f;
                else if (column <= 12)
                    place_column(board, column - 1);
                else
                    board->x = 383.0f;
                if (row > 4)
                    row = 4;
                place_row(board, row);
                shift(board);
            } else if (is_repeated(0x20)) {
                if (!(board->x <= 397.0f) || board->x < 8.0f)
                    board->x = 23.0f;
                else if (column <= 11)
                    place_column(board, column + 1);
                else
                    board->x = 434.5f;
                if (row > 4)
                    row = 4;
                place_row(board, row);
                shift(board);
            }
            if (is_repeated(0x10)) {
                if (row > 0 && row <= 4)
                    row--;
                else
                    row = 4;
                place_row(board, row);
                if (column <= 12)
                    place_column(board, column);
                else
                    board->x = 434.5f;
                shift(board);
            } else if (is_repeated(0x40)) {
                if (!(board->y < 5.0f) && row <= 3)
                    row++;
                else
                    row = 0;
                place_row(board, row);
                if (column <= 12)
                    place_column(board, column);
                else
                    board->x = 434.5f;
                shift(board);
            }
        }
        update_key(board);
        if (is_repeated(0xC00)) {
            if (is_repeated(0x800)) {
                if (board->count <= 6 && board->text[board->count] != 0xFFFF) {
                    board->count++;
                    play_sound(2);
                }
            } else if (board->count > 0) {
                board->count--;
                play_sound(2);
            }
        }
        if (is_pressed(8)) {
            board->state = 3;
            board->x = 434.5f;
            board->y = 140.0f;
            board->key = 0x104;
            func_002FD440(board);
        } else if (is_pressed(0x1000)) {
            play_sound(5);
            board->is_done = 0;
            board->timer = 20.0f;
            board->state = 5;
            finish(task, board);
        }
    }
    if (key != board->key && board->key != 0xFFFF)
        play_sound(2);
}
