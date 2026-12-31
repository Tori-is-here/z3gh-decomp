#include "m2c_prelude.h"

typedef struct Subscription Subscription;

typedef struct {
    u16 action;

    struct {
        u8 kind;
        u8 mask;
    } filter;
} EventKey;

struct Subscription {
    EventKey key;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    u8 unknown_10[8];
    Subscription *previous;
    Subscription *next;
};

extern s32 D_00428264;
extern s32 D_0042826C;
extern Subscription D_005403C0;
extern Subscription *D_005403D8[];
extern Subscription *D_005405E0[];

static inline Subscription *allocate_subscription(void)
{
    Subscription *subscription;

    if (D_0042826C >= 16) {
        return 0;
    }
    subscription = D_005405E0[D_00428264];
    D_0042826C++;
    D_00428264 = (D_00428264 + 1) & 0xF;
    memset(subscription, 0, sizeof(*subscription));
    {
        Subscription *last = D_005403D8[0];

        last->next = subscription;
        subscription->next = &D_005403C0;
        subscription->previous = last;
        D_005403D8[0] = subscription;
    }
    return subscription;
}

void allocate_animation_event_subscription(EventKey *key, s32 first, s32 second, s32 third)
{
    Subscription *subscription = allocate_subscription();

    if (subscription == 0) {
        return;
    }

    subscription->key.action = key->action;
    subscription->key.filter = key->filter;
    subscription->unknown_04 = first;
    subscription->unknown_08 = second;
    subscription->unknown_0C = third;
}
