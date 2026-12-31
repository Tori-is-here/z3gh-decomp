#include "m2c_prelude.h"

// 3.0.1b95|-O4,p|func_002C7000
#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Effect {
    s32 number;
    s32 flags;
    u8 unknown_08[8];
    f32 position[4];
} Effect;

typedef struct Entry {
    u8 unknown_00[0x20];
    Effect *effect;
    u8 unknown_24[0xC];
} Entry;

typedef struct Task {
    u8 unknown_00[0x30];
    void *owner;
} Task;

typedef struct Sound {
    u8 unknown_000[0x160];
    s32 is_busy[8];
    s32 numbers[8];
    u8 unknown_1A0[0xC];
    s32 channel;
    Task *task;
} Sound;

typedef struct Request {
    f32 position[4];
    s32 kind;
    s32 count;
    s32 volume;
    s32 unknown_1C[5];
} Request;

extern Sound *D_00427D24;
extern Entry D_0055EE00[];
extern s32 D_0055EDF0[];
extern void (*D_00426590[])(Request *);
extern const char D_00426610[];
extern void func_002C6F00(void);
extern Task *register_tcb(void (*)(), void (*)(), u32, u32, u32, const char *);
extern void *memset(void *, s32, u32);

static inline s32 get_number(s32 i)
{
    return D_00427D24->numbers[i];
}

static inline s32 is_unused(s32 number)
{
    s32 i;
    s32 result = 1;

    for (i = 0; i < 8; i++) {
        s32 current = get_number(i);

        if (current == number && number != -1)
            result = 0;
    }

    return result;
}

/* Starts the wanted sounds that do not play yet, each on a free channel. */
void func_002C7000(void *owner)
{
    Entry *entry;
    s32 i;
    s32 started;
    Effect *effect;
    s32 count;
    s32 kept;
    s32 is_used[8];
    started = 0;
    kept = 0;
    entry = (void *)D_0055EE00;
    effect = entry->effect;
    memset(is_used, 0, sizeof(is_used));
    count = D_0055EDF0[0];
    for (i = 0; i < count; i++, entry++, effect = entry->effect) {
        for (i = 0; i < 8; i++) {
            if (is_used[i] == 0 && D_00427D24->numbers[i] == effect->number) {
                is_used[i] = 1;
                kept++;
                break;
            }
        }
    }

    i = 0;
    if (kept != count) {
        Entry *next;
        Effect *wanted;
        s32 index;
        s32 channel;
        s32 missing = count - kept;
        next = (void *)D_0055EE00;
        wanted = next->effect;
        for (index = 0; index < D_0055EDF0[0]; index++, next++, wanted = next->effect) {
            s32 is_new = is_unused(wanted->number);
            for (channel = 0; channel < 8; channel++) {
                if (!is_new)
                    break;
                if (is_used[channel] == 0 && D_00427D24->is_busy[channel] == 0) {
                    if (D_00427D24->task == 0) {
                        void **slot;
                        D_00427D24->task = register_tcb(func_002C6F00, 0, 0x9002, 0x400, 0x20000, D_00426610);
                        slot = &D_00427D24->task->owner;
                        memset(slot, 0, 4);
                        *slot = owner;
                    }
                    if (wanted->flags & 3) {
                        Request request;
                        memset(&request, 0, sizeof(request));
                        vu_copy(request.position, wanted->position);
                        request.count = 1;
                        request.volume = 2;
                        request.kind = 1;
                        D_00427D24->channel = channel;
                        if (request.kind >= 0 && (request.kind < 6 ? 1 : 0))
                            D_00426590[request.kind](&request);
                    }
                    D_00427D24->numbers[channel] = wanted->number;
                    is_used[channel] = 1;
                    started++;
                    if (started != missing)
                        break;
                    return;
                }
            }
        }
    }
}
