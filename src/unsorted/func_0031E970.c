#include "m2c_prelude.h"
typedef struct Node { s16 unknown_00, unknown_02; u8 pad[0xA]; s16 count; u8 pad2[0x30]; struct Node *children[1]; } Node;
typedef struct Parts { Node *part[16]; } Parts;
typedef struct Marks { s8 mark[6]; } Marks;
typedef struct Entry { Parts parts; u16 unknown_40, unknown_42, unknown_44, flags, unknown_48; Marks marks; } Entry;
static inline void copy_entry(Entry *to, Entry *from)
{
    to->parts = from->parts;
    to->unknown_40 = from->unknown_40;
    to->unknown_42 = from->unknown_42;
    to->unknown_44 = from->unknown_44;
    to->flags = from->flags;
    to->unknown_48 = from->unknown_48;
    to->marks = from->marks;
}
typedef struct Table { s32 unknown_00, player; s32 count; Entry *entries; } Table;
extern void func_0031E6E0(Node *, Table *, Entry *, s32);
void func_0031E970(Node *node, Table *table, s32 depth)
{
    Entry *entry = &table->entries[table->count];
    Node **part = &entry->parts.part[depth];
    s32 i;
    while (1) {
        if (node->unknown_00 != 0 || node->unknown_02 != 0) {
            *part = node;
            func_0031E6E0(node, table, entry, depth);
            part++;
            depth++;
        }
        if (node->count > 1) {
            Entry saved;
            copy_entry(&saved, entry);
            for (i = 0; i < node->count; i++) {
                if (i != 0)
                    copy_entry(&table->entries[table->count], &saved);
                func_0031E970(node->children[i], table, depth);
            }
            return;
        }
        if (node->count != 1) {
            table->count++;
            return;
        }
        node = node->children[0];
    }
}
