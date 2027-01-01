#include "common.h"

typedef struct Driver Driver;
typedef struct Interface {
    u8 pad_00[0x20];
    void (*write)(Driver *, s32, void *);
} Interface;

struct Driver {
    Interface *interface;
};

typedef struct Handle {
    s32 unknown_00;
    Driver *driver;
} Handle;

typedef struct Entry {
    s8 flag;
    s8 kind;
    Handle *handle;
    s32 data[2];
} Entry;

typedef struct Packet {
    s32 count;
    s32 pad[3];
    Entry entries[1];
} Packet;

void func_0016EF58(void);
void func_0016EF70(void);

void func_00170C08(s32 arg0, Packet *arg1)
{
    s32 count;
    Entry *entry;
    Entry *next;

    if (arg1 == 0) {
        for (;;) {
        }
    }
    count = arg1->count;
    func_0016EF58();
    if (count > 0) {
        entry = (Entry *)arg1;
        do {
            next = entry + 1;
            if (next->flag == 0) {
                entry[1].handle->driver->interface->write(entry[1].handle->driver, entry[1].kind,
                                                          entry[1].data);
            }
            entry = next;
        } while (--count);
    }
    func_0016EF70();
}
