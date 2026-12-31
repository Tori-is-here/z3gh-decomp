#include "m2c_prelude.h"
#pragma inline_depth(6)
#include "task_callback.h"

typedef struct Profile {
    u8 unknown_000[0xBA1];
    s8 color;
    u8 unknown_BA2[0x1E];
} Profile;

typedef struct Settings {
    s8 players;
    u8 unknown_0001[0xF];
    Profile profiles[8];
    u8 unknown_5E10[0x440];
    s8 cursors[2];
    s8 rounds;
    s8 controller;
} Settings;

typedef struct Path {
    f32 position[3], target[3];
} Path;

typedef struct Node {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x10];
    Path path;
} Node;

typedef struct Fade {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x14];
    f32 value;
} Fade;

typedef struct Scene {
    u8 unknown_00[0x1C];
    void **timelines;
} Scene;

typedef struct Clip {
    s32 timeline;
    s32 unknown_04;
    s32 frame;
    u8 unknown_0C[0x24];
} Clip;

typedef struct Entry {
    s32 time;
    s8 state;
    s8 is_shown;
    s8 unknown_06;
    s8 round;
    s16 character;
    s16 player;
    f32 x, y;
} Entry;

typedef struct Board {
    void *files[2];
    u8 unknown_008[0x10];
    void *more_files[3];
    u8 unknown_024[0xC];
    Scene *scene;
    u8 unknown_034[0xC];
    Fade *fade;
    Node *node;
    s32 mode;
    u8 unknown_04C[4];
    f32 speed;
    f32 base_speed;
    u8 unknown_058[0xC];
    s16 mover;
    s16 last;
    s32 is_over;
    Entry *entry;
    Entry *winner;
    s32 icons[2];
    Clip clips[13];
    Entry entries[32];
} Board;

typedef struct State {
    s32 step;
    s32 length;
    s32 time;
} State;

typedef struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x10];
    State state;
    u8 unknown_3C[0xC];
    Entry *entry;
} Task;

typedef struct Move {
    s32 step;
    s32 length;
    f32 x, y;
    f32 speed;
    s32 direction;
    Entry *entry;
} Move;

typedef struct Rounds {
    s8 value : 8;
} Rounds;

extern Board *D_00428554;
extern Settings D_0057E940;
extern s8 D_00584B90[], D_00584B91[];
extern Rounds D_00584B92[];
extern s8 D_0046A5D6[];
extern s16 D_00422B30[];
extern u16 D_0058664C[][0x5C];
extern u16 D_00586704[];
extern f32 D_004960D0[], D_004960D4[];
extern f32 D_0042803C;
extern u32 D_00427FDC;
extern const char D_00427370[], D_004273F0[], D_00427408[], D_00427420[];
extern f32 distance_between_xyz_points(void *, void *);
extern s32 func_00145040(s32, s32, s32, s32);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_002A5070(s32, s32, s32, s32, s32, s32, s32);
extern void func_00304990(s32);
extern s8 D_0046A5CB[];
extern void func_0030B620(void *);
extern void func_0030B9E0(void *);
extern void func_0030BB90(void *);
extern void func_0030BDB0(void);
extern void func_0030BFB0(void);
extern void func_0030C100(void *);
extern void func_0030C180(void);
extern void func_0030CDB0(void);
extern void func_0030B700(void *);
extern void func_0030B7C0(void *);
extern void func_0030B870(void *);
extern void func_0030B8F0(void *);
extern void func_003077B0(void);
extern s32 func_00308140(void);
extern void func_00307950(s32);
extern void func_00308740(void);
extern s8 D_00584B94[];
extern const char D_00427350[], D_00427390[], D_004273B0[];
extern Entry D_00584910[];
extern s8 D_00584B93[];
extern const char D_004274B8[];
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *memcpy(void *, const void *, u32);
extern void *queue_file_read_by_id(s32, void *, s32);
extern void func_00308280(s32);
extern void func_00308C60(void);
extern void *memset(void *, s32, u32);
extern s32 query_render_animation_mask(void *, f32);
extern Task *register_tcb(void *, void *, s32, s32, s32, const char *);
extern void request_audio_resource_on_route(s32, s32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);

static inline void play_sound(s32 number)
{
    func_00145200(1, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(1, 0, number, 0);
}

static inline s32 has_arrived(void)
{
    Path *path = &D_00428554->node->path;
    f32 position[4] = {0};

    position[0] = path->position[0];
    position[1] = path->position[1];
    position[2] = path->position[2];
    {
        f32 target[4] = {0};

        target[0] = path->target[0];
        target[1] = path->target[1];
        target[2] = path->target[2];
        return distance_between_xyz_points(target, position) <= 0.1f ? 1 : 0;
    }
}

static inline void get_position(f32 *x, f32 *y, s32 index, s32 round)
{
    s32 rounds = *(s8 *)D_00584B92;
    f32 left = ((1 << rounds) - 1) * 100 + 400 + rounds * 5;
    f32 top = 50.0f + (f32)((rounds + 1) * 100 + 136);
    s32 i;

    left /= -2.0f;
    top /= 2.0f;
    if (y)
        *y = top - 64.0f - 50.0f - (f32)(round * 100);
    for (i = 1; i <= round; i++)
        left += 0.5f * (f32)((1 << (i - 1)) * 100);
    if (x)
        *x = 200.0f + left + (f32)(((1 << round) * 100) * (index >> round));
}

/* The next two are static in the original: the functions below rely on the registers that they leave alone. The
 * casts make the compiler read the numbers again each time. */
static void func_00307C80(void)
{
    s32 i;

    for (i = 0; i < 1 << *(s8 *)D_00584B92; i++) {
        Entry *entry;

        if (i == *(s8 *)D_00584B90 || i == *(s8 *)D_00584B91)
            continue;
        entry = &D_00428554->entries[i];
        if (entry->state == 1)
            get_position(&entry->x, &entry->y, i, entry->round);
        if (entry->state == 4)
            entry->state = 5;
        if (entry->state == 5)
            get_position(&entry->x, &entry->y, i, 0);
    }
}

static s32 func_003089C0(s32 select)
{
    s32 i;
    s32 j;
    s32 k;

    if (select) {
        *D_00584B91 = -1;
        *D_00584B90 = -1;
    }
    for (i = 0; i < 1 << D_00584B92[0].value; i++) {
        Entry *entry = &D_00428554->entries[i];
        if (entry->player < 0)
            continue;
        if ((u32)(entry->state - 1) >= 2)
            continue;
        if (entry->round == D_00584B92[0].value)
            return 5;
        if (entry->round != D_0046A5CB[0])
            continue;
        if ((i >> entry->round) & 1) {
            s32 start = ((i - (1 << entry->round)) >> entry->round) << entry->round;
            for (k = start; k < start + (1 << entry->round); k++) {
                if (D_00428554->entries[k].round == entry->round && select) {
                    *D_00584B90 = k;
                    *D_00584B91 = i;
                }
            }
        } else {
            s32 start = ((i + (1 << entry->round)) >> entry->round) << entry->round;
            for (j = start; j < start + (1 << entry->round); j++) {
                if (D_00428554->entries[j].round == entry->round && select) {
                    *D_00584B90 = i;
                    *D_00584B91 = j;
                }
            }
        }
        if (select && *D_00584B90 == -1 && *D_00584B91 == -1) {
            D_00428554->winner = entry;
            return 4;
        }
        return 3;
    }
    return 5;
}

static inline void look_at(f32 x, f32 y)
{
    Node *node = D_00428554->node;

    node->path.target[0] = x;
    node->path.target[1] = y;
    node->path.target[2] = 0.0f;
}

static inline s32 get_level(void)
{
    s32 last = 0;
    s32 i;

    for (i = 0; i < 1 << D_00584B92[0].value; i++) {
        Entry *entry = &D_00428554->entries[i];

        if (entry->player >= 0 && last < entry->round && entry->round <= D_0046A5CB[0])
            last = entry->round;
    }
    if (last + 1 >= D_00584B92[0].value)
        last = 4;
    return last;
}

static inline void get_place(s32 rounds, s32 round, s32 index, f32 *x, f32 *y)
{
    f32 left = ((1 << rounds) - 1) * 100 + 400 + rounds * 5;
    f32 top = 50.0f + (f32)((rounds + 1) * 100 + 136);
    s32 i;

    left /= -2.0f;
    top /= 2.0f;
    if (y)
        *y = top - 64.0f - 50.0f - (f32)(round * 100);
    for (i = 1; i <= round; i++)
        left += 0.5f * (f32)((1 << (i - 1)) * 100);
    if (x)
        *x = 200.0f + left + (f32)(index * 100);
}

static inline s32 find_player(s32 player)
{
    s32 i;

    for (i = 0; i < 1 << D_00584B92[0].value; i++) {
        if (D_00428554->entries[i].player == player)
            return i;
    }
    return 0;
}

static inline void move_to(s32 rounds, s32 index)
{
    Path *path = &D_00428554->node->path;
    f32 x;
    f32 y;

    get_place(rounds, 0, index, &x, &y);
    path->target[0] = x;
    path->target[1] = y - 100.0f;
}

static inline s32 is_done(Scene *scene, s32 number, s32 frame)
{
    return query_render_animation_mask(scene->timelines[number], frame * D_0042803C);
}

static inline void start_timelines(s32 side)
{
    s32 timelines[4][2] = {{10, 6}, {12, 8}, {11, 7}, {13, 9}};
    Clip *clip = &D_00428554->clips[6];
    s32 i;

    for (i = 0; i < 4; i++, clip++) {
        if (clip->timeline != timelines[i][side]) {
            clip->frame = 0;
            clip->timeline = timelines[i][side];
        }
    }
}

/* The tournament board between two fights: updates the winner's icon, moves the board to the next fight and
 * prepares it. */
void func_0030D8C0(Task *task)
{
    State *state = &task->state;
    Board *board = D_00428554;
    f32 speed = board->base_speed;
    Task *created;
    Move *move;
    s32 held;
    s32 i;
    s32 j;

    if (D_0057E940.players == 1) {
        held = D_0058664C[D_0046A5D6[0]][0];
        if (held & 0x800)
            speed *= 4.0f;
        if (held & 0x400)
            speed *= 4.0f;
    } else {
        held = D_0058664C[0][0] | D_00586704[0];
        if (held & 0x800)
            speed *= 4.0f;
        if (held & 0x400)
            speed *= 4.0f;
    }
    board->speed = speed;
    switch (state->step) {
    case 0:
        if (state->time++ > 20.0f * D_0042803C) {
            state->time = 0;
            for (i = 0; i < 1 << D_00584B92[0].value; i++) {
                if (D_00428554->entries[i].state == 3) {
                    created = register_tcb(func_0030B700, NULL, 0x3000, 0x200, 0x2000, D_004273B0);
                    created->state.step = 0;
                    created->state.length = 0;
                    created->entry = &D_00428554->entries[i];
                }
            }
            play_sound(4);
            state->step++;
        }
        break;
    case 1:
        if (D_00428554->entries[D_00428554->last].state == 4) {
            set_audio_route_gain(0, D_004960D4[0]);
            set_audio_route_state(0, 0);
            request_audio_resource_on_route(0, 0x210AF, 0);
            func_00304990(11);
            if (D_00428554->mover >= 0) {
                created = register_tcb(func_0030B870, NULL, 0x3000, 0x200, 0x2000, D_00427350);
                move = (Move *)&created->state.step;
                memset(move, 0, sizeof(Move));
                move->entry = &D_00428554->entries[D_00428554->mover];
                if (D_00428554->mover > D_00428554->last)
                    move->direction = -1;
                else
                    move->direction = 1;
                get_position(&move->x, &move->y, D_00428554->mover, move->entry->round);
                move->speed = 5.0f * D_0042803C * move->direction;
                move->entry->state = 2;
            }
            state->step++;
        }
        break;
    case 2: {
        s32 index;
        f32 x;
        f32 y;

        if (func_003089C0(1) == 3) {
            s32 k;

            for (k = 0; k < 2; k++) {
                if (D_00428554->entries[D_0057E940.cursors[k]].player >= 0) {
                    D_00428554->entry = &D_00428554->entries[*(s8 *)&D_00584B90[k]];
                    index = *(s8 *)&D_00584B90[k];
                    break;
                }
            }
        }
        set_task_callback(D_00428554->node, func_0030BFB0);
        if (D_00428554->entry != NULL) {
            get_position(&x, &y, index, D_00428554->entry->round);
            look_at(x, y - 100.0f);
        } else if ((s32)D_00428554->winner != 0) {
            look_at(D_00428554->winner->x, D_00428554->winner->y - 100.0f);
        } else {
            look_at(D_00428554->node->path.position[0], D_00428554->node->path.position[1]);
        }
        state->step++;
        break;
    }
    case 3:
        if (has_arrived()) {
            if (D_00584B94[0] != get_level()) {
                D_00584B94[0] = get_level();
                register_tcb(func_0030B620, NULL, 0x3000, 0x200, 0x2000, D_00427370);
                D_00428554->clips[3].frame = 30;
            }
            state->step++;
        }
        break;
    case 4:
        if (has_arrived()) {
            s32 result;

            state->step = 0;
            result = func_00308140();
            if (result == 3) {
                D_00428554->mode = 2;
                for (j = 0; j < 2; j++) {
                    s32 color;

                    if (D_00422B30[D_00428554->entries[D_00584B90[0]].character] ==
                        D_00422B30[D_00428554->entries[D_00584B91[0]].character]) {
                        color = j;
                    } else {
                        s32 owner = D_00428554->entries[D_0057E940.cursors[j]].player;

                        if (owner >= 0)
                            color = D_0057E940.profiles[owner].color;
                        else
                            color = 0;
                    }
                    D_00428554->icons[j] =
                        func_002A5070(D_00422B30[D_00428554->entries[D_0057E940.cursors[j]].character], 0,
                                      color, j + 1, 0xF29, 0xF2B, 0xF2A);
                }
                start_timelines(1);
                set_task_callback(D_00428554->node, func_0030BDB0);
                set_task_callback(task, func_0030CDB0);
            } else if (result == 4) {
                u32 number;
                f32 x;
                f32 y;

                created = register_tcb(func_0030B7C0, NULL, 0x3000, 0x200, 0x2000, D_00427350);
                move = (Move *)&created->state.step;
                memset(move, 0, sizeof(Move));
                D_00428554->winner->round++;
                number = ((u32)D_00428554->winner - (u32)D_00428554->entries) / sizeof(Entry);
                get_position(&x, &y, number, D_00428554->winner->round);
                D_00428554->winner->state = 2;
                move->entry = D_00428554->winner;
                move->x = x;
                move->y = y;
                move->speed = 5.0f * D_0042803C;
                state->step = 5;
            } else {
                func_00307950(result);
                func_00304990(result + 14);
                set_task_callback(task, func_003077B0);
                if (result) {
                    f32 x;
                    f32 y;

                    get_position(&x, &y, 0, D_00584B92[0].value);
                    look_at(x, y);
                    created = register_tcb(func_0030B8F0, NULL, 0x3000, 0x200, 0x2000, D_00427390);
                    created->state.step = 0;
                    created->state.length = 0;
                    move = (Move *)&created->state.step;
                    move->entry =
                        D_00428554->mover >= 0 ? &D_00428554->entries[D_00428554->mover] : D_00428554->winner;
                    move->speed = -5.0f * D_0042803C / 2.0f;
                }
            }
        }
        break;
    case 5:
        if (D_00428554->winner->state == 1) {
            if (func_003089C0(0) == 5) {
                func_00308740();
                D_0046A5CB[0]++;
                func_00307C80();
                D_00428554->winner = NULL;
                state->step = 2;
                D_00428554->is_over = 1;
            } else {
                D_00428554->winner = NULL;
                state->step = 2;
            }
        }
        break;
    }
}

/* The start of a tournament: shows the board, moves along it to every player who chooses a place, and then
 * prepares the first fight. */
void func_0030F130(Task *task)
{
    s32 *step = &task->state.step;
    Board *board = D_00428554;
    Scene *scene = board->scene;
    f32 speed = board->base_speed;
    s32 mask = -1;
    s32 index;
    s32 held;
    s32 i;
    Clip *clip;
    Task *created;

    if (D_0057E940.players == 1) {
        held = D_0058664C[D_0046A5D6[0]][0];
        if (held & 0x800)
            speed *= 4.0f;
        if (held & 0x400)
            speed *= 4.0f;
    } else {
        held = D_0058664C[0][0] | D_00586704[0];
        if (held & 0x800)
            speed *= 4.0f;
        if (held & 0x400)
            speed *= 4.0f;
    }
    board->speed = speed;
    switch (*step) {
    case 0:
        mask &= is_done(scene, D_00428554->clips[0].timeline, D_00428554->clips[0].frame);
        clip = &D_00428554->clips[2];
        mask &= is_done(scene, clip->timeline, clip->frame);
        mask &= is_done(scene, 9, clip->frame);
        mask &= is_done(scene, 15, clip->frame);
        mask &= is_done(scene, 16, clip->frame);
        mask &= is_done(scene, 21, clip->frame);
        mask &= is_done(scene, 22, clip->frame);
        if (mask == 0xFF) {
            set_task_callback(D_00428554->node, func_0030BFB0);
            move_to(D_00584B92[0].value, 0);
            set_audio_route_gain(0, D_004960D4[0]);
            set_audio_route_state(0, 0);
            request_audio_resource_on_route(0, 0x210AF, 0);
            ++*step;
        }
        break;
    case 1:
        if (has_arrived()) {
            created = register_tcb(func_0030C100, NULL, 0x3000, 0x200, 0x2000, D_004273F0);
            created->state.step = 0;
            created->state.length = 20;
            func_00304990(0);
            ++*step;
        }
        break;
    case 2:
        if (D_00428554->fade->value == 1.0f) {
            s32 rounds = D_00584B92[0].value;

            move_to(rounds, (1 << rounds) - 1);
            created = register_tcb(func_0030BB90, NULL, 0x3000, 0x200, 0x2000, D_00427408);
            memset(&created->state.step, 0, D_00427FDC);
            ++*step;
        }
        break;
    case 3:
        if (has_arrived()) {
            s32 rounds = D_00584B92[0].value;

            index = find_player(0);
            move_to(rounds, index);
            D_00428554->entry = &D_00428554->entries[index];
            ++*step;
        }
        break;
    case 4:
        if (has_arrived()) {
            created = register_tcb(func_0030B9E0, NULL, 0x3000, 0x200, 0x2000, D_00427420);
            created->state.step = 0;
            created->state.length = 0;
            created->entry = D_00428554->entry;
            D_00428554->entry->is_shown = 1;
            D_00428554->entry->unknown_06 = 1;
            play_sound(2);
            ++*step;
        }
        break;
    case 5:
        if (D_00428554->entry->state == 1) {
            s32 rounds = D_00584B92[0].value;
            s32 player = D_00428554->entry->player + 1;

            if (player == D_0057E940.players) {
                s16 *numbers;

                D_00428554->entry = NULL;
                func_003089C0(1);
                numbers = &D_00428554->entries[0].player;
                if (numbers[D_00584B90[0] * 10] >= 0)
                    index = find_player(numbers[D_00584B90[0] * 10]);
                else
                    index = find_player(numbers[D_00584B91[0] * 10]);
                move_to(rounds, index);
                for (i = 0; i < 2; i++) {
                    s32 color;

                    if (D_00422B30[D_00428554->entries[D_00584B90[0]].character] ==
                        D_00422B30[D_00428554->entries[D_00584B91[0]].character]) {
                        color = i;
                    } else {
                        s32 owner = D_00428554->entries[D_0057E940.cursors[i]].player;

                        if (owner >= 0)
                            color = D_0057E940.profiles[owner].color;
                        else
                            color = 0;
                    }
                    D_00428554->icons[i] =
                        func_002A5070(D_00422B30[D_00428554->entries[D_0057E940.cursors[i]].character], 0,
                                      color, i + 1, 0xF29, 0xF2B, 0xF2A);
                }
                ++*step;
            } else {
                index = find_player(player);
                move_to(rounds, index);
                D_00428554->entry = &D_00428554->entries[index];
                *step = 4;
            }
        }
        break;
    case 6:
        if (has_arrived()) {
            D_00428554->mode = 2;
            D_00428554->entry = NULL;
            register_tcb(func_0030B620, NULL, 0x3000, 0x200, 0x2000, D_00427370);
            *step = 0;
            start_timelines(1);
            set_task_callback(D_00428554->node, func_0030BDB0);
            set_task_callback(D_00428554->fade, func_0030C180);
            set_task_callback(task, func_0030CDB0);
        }
        break;
    }
}

/* Creates the tournament board and asks for its files; goes on with a saved tournament if there is one. */
void func_00310810(s32 number)
{
    D_00428554 = allocate_pool_block(0x56C, 0, D_004274B8, 909);
    memset(D_00428554, 0, 0x56C);
    D_00428554->files[1] = queue_file_read_by_id(0x107FF, NULL, 0);
    D_00428554->files[0] = queue_file_read_by_id(0x107FE, NULL, 0);
    D_00428554->more_files[0] = queue_file_read_by_id(0xF92, NULL, 0);
    D_00428554->more_files[1] = queue_file_read_by_id(0xF93, NULL, 0);
    D_00428554->more_files[2] = queue_file_read_by_id(0xF94, NULL, 0);
    if (number == 0xFF) {
        D_00428554->mode = 0;
        func_00308C60();
    } else {
        D_00428554->mode = 3;
        memcpy(D_00428554->entries, D_00584910, sizeof(D_00428554->entries));
        func_00308280(number);
        D_0046A5D6[0] = D_00584B93[0];
        if (func_003089C0(0) == 5) {
            func_00308740();
            D_0046A5CB[0]++;
            func_00307C80();
            D_00428554->is_over = 1;
        }
    }
    D_00428554->base_speed = 5.0f;
}
