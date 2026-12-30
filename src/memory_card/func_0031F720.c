#include "am_mc.h"

/* Reads a whole file. Without an entry the file is looked up first, and a null buffer is allocated. */
s32 func_0031F720(s32 port, s32 slot, const char *path, void *buffer, CardEntry *entry, s32 size)
{
    s32 result;

    if (entry == 0) {
        result = func_0031F500(port, slot, path, &g_card_entry, 1);
        if (result != 0)
            return result;
    } else {
        g_card_entry.created = entry->created;
        g_card_entry.modified = entry->modified;
        g_card_entry.size = entry->size;
        g_card_entry.attributes = entry->attributes;
        g_card_entry.reserved_16 = entry->reserved_16;
        g_card_entry.reserved_18 = entry->reserved_18;
        g_card_entry.application = entry->application;
        g_card_entry.name = entry->name;
    }
    strcpy_001283D8(g_card_path, path);
    if (g_card_buffer != 0 && g_card_owns_buffer != 0)
        release_pool_block(g_card_buffer);
    g_card_buffer = buffer;
    g_card_buffer_size = size;
    if (buffer != 0)
        g_card_owns_buffer = 0;
    else
        g_card_owns_buffer = 1;
    g_card_next = func_00320300;
    if (entry != 0) {
        g_card_port = port;
        g_card_slot = slot;
        func_00320300(0, 0);
        if (g_card_status == CARD_STATUS_ERROR)
            result = -1;
        else
            result = 0;
    }
    return result;
}
