#include "common.h"

typedef enum State { STOPPED, RUNNING } State;
typedef struct Time {
    s64 time;
    s64 scale;
} Time;
typedef struct Object {
    s32 is_used;
    s32 unknown_004;
    State is_running;
    s32 unknown_00C;
    s32 count;
    s32 position;
    s32 values[60];
    Time first;
    Time second;
    Time output;
    Time limit;
    Time large_limit;
    Time start_delay;
    Time restart_delay;
    s64 base;
    s64 offset;
    s64 latest;
    s32 unknown_190;
    s32 unknown_194;
    s32 unknown_198;
    s32 unknown_19C;
    s32 unknown_1A0;
    s32 unknown_1A4;
    s32 unknown_1A8;
    s32 first_maximum;
    s32 first_minimum;
    s32 maximum;
    s32 minimum;
} Object;
extern Object *D_003DEB40;
s32 func_001A0F18(Object *, s32);
void func_001A0F78(Object *, s32);
void func_001A11A0(Object *);
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define ABS(a) ((a) < 0 ? -(a) : (a))
void *memset(void *, s32, u32);
void func_001A0990(Object *arg0)
{
    memset(arg0->values, 0, sizeof(arg0->values));
    arg0->position = 0;
    arg0->unknown_19C++;
}
void func_001A0AB0(Object *arg0, Time *arg1, Time *arg2, Time *arg3)
{
    s64 expected;
    s64 limit;
    s64 adjustment;
    s64 large_limit;
    s64 change;
    s64 count;
    s64 distance;
    s32 difference;
    if (arg2->scale == 1 || arg0->is_used == 0) {
        *arg3 = *arg1;
        return;
    }
    arg1->time = MAX(arg0->latest, arg1->time);
    if (arg0->unknown_004 == 1) {
        arg0->is_running = 0;
    } else if (arg0->is_running == 0) {
        if (arg0->latest < arg1->time) {
            arg0->is_running = 1;
            if (arg0->base == -1)
                change = arg1->scale * arg0->start_delay.time / arg0->start_delay.scale;
            else
                change = arg1->scale * arg0->restart_delay.time / arg0->restart_delay.scale;
            arg0->base = arg2->time;
            arg0->offset = arg1->time + change;
            func_001A0990(arg0);
        } else if (arg0->unknown_00C == 0) {
            arg0->is_running = 1;
        }
    }
    arg0->latest = MAX(arg0->latest, arg1->time);
    expected = (arg0->base != -1) ? arg0->offset + arg1->scale * (arg2->time - arg0->base) / arg2->scale : 0;
    if (arg0->is_running == 0) {
        if (arg0->latest < expected) {
            if (arg0->unknown_00C != 0) {
                arg0->base = arg2->time;
                arg0->offset = arg0->latest;
            } else {
                arg0->base = arg2->time;
                arg0->offset = arg0->output.time;
            }
            arg0->unknown_190++;
        }
    } else if (arg0->unknown_00C == 1) {
        large_limit = arg1->scale * arg0->large_limit.time / arg0->large_limit.scale;
        if (ABS(arg1->time - expected) > large_limit) {
            arg0->base = arg2->time;
            arg0->offset = arg1->time;
            func_001A0990(arg0);
            arg0->unknown_1A0++;
        } else {
            distance = func_001A0F18(arg0, arg1->time - expected);
            limit = arg1->scale * arg0->limit.time / arg0->limit.scale;
            if (limit < ABS(distance)) {
                if (limit < distance) {
                    count = distance * 2 / limit - 1;
                    arg0->unknown_194 += count;
                } else {
                    count = distance * 2 / limit + 1;
                    arg0->unknown_198 -= count;
                }
                adjustment = count * limit / 2;
                arg0->base = arg2->time;
                arg0->offset = expected + adjustment;
                func_001A0F78(arg0, adjustment);
            }
        }
    }
    arg3->time =
        (arg0->base != -1) ? arg0->offset + arg1->scale * (arg2->time - arg0->base) / arg2->scale : 0;
    arg3->scale = arg1->scale;
    if (arg3->time < arg0->output.time) {
        arg3->time = arg0->output.time;
        arg3->scale = arg0->output.scale;
    }
    arg0->first = *arg1;
    arg0->second = *arg2;
    arg0->output = *arg3;
    difference = arg1->time - arg3->time;
    if (arg0->is_running == 0) {
        arg0->first_maximum = MAX(arg0->first_maximum, difference);
        arg0->first_minimum = MIN(arg0->first_minimum, difference);
    } else {
        arg0->maximum = MAX(arg0->maximum, difference);
        arg0->minimum = MIN(arg0->minimum, difference);
    }
    D_003DEB40 = arg0;
    func_001A11A0(arg0);
}
