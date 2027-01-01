#include "common.h"

typedef struct Table {
    u8 unknown_00[16];
    struct {
        void *argument;
        s32 unknown_04;
        void (*callback)(void *, s32 *, void *);
    } entries[1];
    s32 unknown_1C;
    void *pointer;
} Table;

typedef s32 (*Callback)(void *, s32 *, void *);
typedef struct Client {
    u8 unknown_00[64];
    Table *table;
} Client;

s32 func_00107E58(Client *arg0)
{
    s32 index[5];
    Table *table;
    void *previous;
    void *unused;
    Callback callback;

    index[0] = 1;
    if (arg0 != 0) {
        table = arg0->table;
        if (table != 0 && (callback = table->entries[0].callback) != 0) {
            {
                void *pointer = table->pointer;
                __asm__ volatile("move %0, $28\n\tmove $28, %1" : "=&r"(previous) : "r"(pointer) : "memory");
            }
            callback(arg0, index, table->entries[index[0]].argument);
            __asm__ volatile("move %0, $28\n\tmove $28, %1" : "=&r"(unused) : "r"(previous) : "memory");
        }
    }
    return 1;
}
