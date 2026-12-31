#include "m2c_prelude.h"

typedef struct Subscription {
    u8 unknown_00[8];
    u32 owner, events;
    u8 unknown_10[8];
    struct Subscription *previous, *next;
} Subscription;

extern s32 D_00428268;
extern s32 D_0042826C;
extern Subscription *D_005405E0[];
extern u8 D_005403A0[];
extern Subscription D_005403C0;

/* Static in the original: func_0021C140 relies on the registers that it leaves alone. */
static void unlink_and_recycle_animation_event_subscription(Subscription *subscription)
{
    Subscription *previous;
    Subscription *next;

    if (D_0042826C != 0) {
        D_0042826C--;
        if (subscription->next == NULL || subscription->previous == NULL)
            return;
        D_005405E0[D_00428268] = subscription;
        D_00428268 = (D_00428268 + 1) & 0xF;
        previous = subscription->previous;
        next = subscription->next;
        previous->next = next;
        next->previous = previous;
        subscription->next = NULL;
        subscription->previous = NULL;
    }
}

void func_0021C140(u32 owner, u32 events, s32 mode)
{
    Subscription *subscription = ((Subscription *)D_005403A0)->next;
    Subscription *next;

    if (subscription == &D_005403C0)
        return;
    if (owner == 0)
        owner = -1;
    switch (mode) {
    case 0:
        for (; subscription != &D_005403C0; subscription = next) {
            next = subscription->next;
            if ((subscription->owner & owner) && (subscription->events & events))
                unlink_and_recycle_animation_event_subscription(subscription);
        }
        break;
    case 1:
        for (; subscription != &D_005403C0; subscription = next) {
            next = subscription->next;
            if ((subscription->owner & owner) && (subscription->events & events) == events)
                unlink_and_recycle_animation_event_subscription(subscription);
        }
        break;
    case 2:
        for (; subscription != &D_005403C0; subscription = next) {
            next = subscription->next;
            if ((subscription->owner & owner) && !(subscription->events & events))
                unlink_and_recycle_animation_event_subscription(subscription);
        }
        break;
    case 3:
        for (; subscription != &D_005403C0; subscription = next) {
            next = subscription->next;
            if ((subscription->owner & owner) && (subscription->events & events) != events)
                unlink_and_recycle_animation_event_subscription(subscription);
        }
        break;
    }
}
