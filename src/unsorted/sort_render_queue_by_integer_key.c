#include "m2c_prelude.h"

typedef struct Entry {
    s32 resource;
    f32 key;
} Entry;

/* Sorts a render queue so that the highest key comes first. */
void sort_render_queue_by_integer_key(Entry *entry, Entry *end)
{
    s32 count;
    s32 key;
    s32 left;
    s32 best_key;
    s32 resource;
    Entry *other;

    for (count = ((s32)end - (s32)entry) >> 3; count != 0; entry++) {
        left = count;
        key = entry->key;
        end = entry;
        other = entry + 1;
        count--;
        best_key = key;
        resource = entry->resource;
        do {
            s32 other_key = other->key;

            left--;
            if (best_key < other_key) {
                best_key = other_key;
                end = other;
            }
            other++;
        } while (left != 0);
        entry->key = best_key;
        entry->resource = end->resource;
        end->key = key;
        end->resource = resource;
    }
}
