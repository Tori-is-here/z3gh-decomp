#include "common.h"

typedef s32 Quad __attribute__((mode(TI)));
typedef struct Packet {
    s32 unknown_00;
    s32 unknown_04;
    volatile s32 command;
    s32 unknown_0C;
    s32 data[24];
} Packet;

typedef void (*Function)(void *, void *);
typedef struct Entry {
    Function function;
    void *volatile argument;
    void *volatile gp;
} Entry;

typedef struct Table {
    volatile u8 *packet;
    u8 pad_04[8];
    Entry *first;
    s32 first_count;
    Entry *second;
    volatile s32 second_count;
} Table;

extern Table D_00429618;

s32 func_0010A650(void);

static inline void *change_gp(void *gp)
{
    void *old;

    asm volatile("move %0, $28\n\tmove $28, %1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

s32 func_0010D628(void)
{
    void *old_first;
    s32 count;
    Packet packet;
    Quad *from;
    s32 i;
    void *old;
    Function function;
    Table *table = &D_00429618;
    volatile u8 *data = table->packet;
    count = *data & 0xFF;
    if (count == 0)
        return 0;
    count = (count + 15) / 16;
    *data = 0;
    from = (Quad *)data;
    for (i = 0; i < count; i++)
        ((Quad *)&packet)[i] = *from++;
    func_0010A650();
    if (packet.command < 0) {
        count = packet.command & 0x7FFFFFFF;
        if (count < table->first_count) {
            function = table->first[count].function;
            if (function != 0) {
                void *gp = table->first[count].gp;
                old_first = change_gp(gp);
                function(&packet, table->first[count].argument);
                change_gp(old_first);
            }
        }
    } else {
        count = packet.command;
        if (count < table->second_count) {
            Entry *entries = table->second;
            function = entries[count].function;
            if (function != 0) {
                void *gp = table->second[count].gp;
                old = change_gp(gp);
                function(&packet, table->second[count].argument);
                change_gp(old);
            }
        }
    }
    asm volatile("sync\n\tei");
    return 0;
}
