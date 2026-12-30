#include "m2c_prelude.h"

typedef struct ComponentSet {
    s32 components[10];
    s32 cloth[1];
    s8 count;
    s8 pad2d;
    s8 cloth_count;
    s8 pad2f[18];
    s8 flag;
} ComponentSet;

void func_001D4A80(s32, s32);
void update_character_cloth_component(s32);
void update_character_component_set(ComponentSet *);

void advance_character_component_set(ComponentSet *arg0)
{
    s32 i;
    if (arg0 == 0) {
        return;
    }
    if (arg0->flag != 0) {
        arg0->flag = 0;
        update_character_component_set(arg0);
    } else {
        for (i = 0; i < arg0->count; i++) {
            func_001D4A80(arg0->components[i], 0);
        }

        for (i = 0; i < arg0->cloth_count; i++) {
            update_character_cloth_component(arg0->cloth[i]);
        }
    }
}
