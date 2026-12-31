#include "m2c_prelude.h"

typedef struct {
    s32 unknown_00;
    s16 *second;
    s16 *first;
    s8 second_count;
    s8 first_count;
} Lists;

typedef struct {
    Lists *lists;
    u8 *scene;
} Group;

typedef struct {
    s32 contexts[2];
    Group *groups[2];
} Bank;

typedef struct {
    u8 *scene;
    s32 context;
    s16 index;
    s16 group;
} Result;

static inline s32 get_index(u32 k, const Lists *lists)
{
    return (lists->first_count + k) * 2;
}

s32 func_00258180(Bank *bank, s32 id, Result *result)
{
    s32 i;
    Group *group;
    s16 *ids;
    s32 count;
    const Lists *lists;
    s32 j;
    if (id > 0) {
        group = bank->groups[0];
        lists = group->lists;
        count = lists->first_count;
        i = 0;
        if (0 < count) {
            ids = lists->first;
            do {
                if (id == (*ids)) {
                    result->scene = group->scene;
                    result->group = 0;
                    result->context = bank->contexts[0];
                    result->index = i * 2;
                    return 1;
                }
                ids++;
                i++;
            } while (i < count);
        }
        count = lists->second_count;
        j = 0;
        if (0 < count) {
            ids = group->lists->second;
            do {
                if (id == (*ids)) {
                    result->scene = group->scene;
                    result->context = bank->contexts[0];
                    result->index = get_index(j, lists);
                    result->group = 0;
                    return 1;
                }
                ids++;
                j++;
            } while (j < count);
        }
    }
    group = bank->groups[1];
    {
        s32 i = 0;
        count = group->lists->second_count;
        if (0 < count) {
            ids = group->lists->second;
            do {
                if (id == (*ids)) {
                    result->scene = group->scene;
                    result->context = bank->contexts[1];
                    result->group = 1;
                    result->index = i + 2;
                    return 1;
                }
                ids++;
                i++;
            } while (i < count);
        }
    }
    result->scene = group->scene;
    result->context = bank->contexts[1];
    result->index = 0;
    result->group = 1;
    return 0;
}
