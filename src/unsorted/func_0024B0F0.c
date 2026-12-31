#include "m2c_prelude.h"
typedef struct Node {
    u8 unknown_00[0x24];
    struct Node *child;
    struct Node *next;
    u8 unknown_2C[0x30];
    f32 values[13];
} Node;
typedef struct Model { u8 unknown_00[0xC]; s32 root; } Model;
typedef struct Part { u8 unknown_00[0x10]; s32 selected; u8 unknown_14[0x74]; Model *models[102]; } Part;
typedef struct Character {
    u8 unknown_0000[0xBA4];
    s32 form;
    u8 unknown_0BA8[0x7A8];
    s32 number;
    u8 unknown_1354[0x9A8];
    s32 kind;
    u8 unknown_1D00[0x330];
} Character;
typedef struct Battle { u8 unknown_0000[0x830]; Character characters[4]; } Battle;
extern Battle *g_render_data_base;
typedef struct Actor { u8 unknown_000[0x50]; Part parts[2]; u8 unknown_rest[0x480 - 0x50 - 2 * sizeof(Part)]; } Actor;
extern Actor *D_00427A5C;
extern Model *D_0054319C[];
static inline s32 second_form(Character *character)
{
    if (character->kind != 0x23)
        return 0;
    if (character->form != 0)
        return 1;
    return 0;
}
static inline Model *find_model(s32 number)
{
    Part *part;

    if (number == -1)
        return D_0054319C[0];
    part = &D_00427A5C[number].parts[second_form(&g_render_data_base->characters[number])];
    return part->models[part->selected];
}
void func_0024B0F0(Character *character)
{
    Model *model;
    Node *root;
    Node *node_7, *node_6, *node_5, *node_4, *node_3, *node_2, *node_1, *node_0, *tip, *end;
    s32 number = character->number;

    if (character->kind == 0) {
        model = find_model(number);
        root = (Node *)((u8 *)model + model->root);
        node_7 = root->child;
        node_6 = node_7->next;
        node_5 = root->next;
        node_4 = node_5->next;
        node_3 = node_4->child;
        node_2 = node_4->next;
        node_1 = node_2->next;
        node_0 = node_1->child;
        tip = node_1->next->child;
        end = tip->child;
        node_7->values[0] = 155.0f;
        node_6->values[0] = 260.0f;
        node_5->values[0] = 350.0f;
        node_4->values[6] = 300.0f;
        node_4->values[7] = 10.0f;
        node_4->values[8] = 60.0f;
        node_3->values[0] = 25.0f;
        node_3->values[1] = 35.0f;
        node_3->values[2] = 15.0f;
        node_3->values[3] = 15.0f;
        node_3->values[4] = 15.0f;
        node_3->values[5] = 15.0f;
        node_2->values[5] = 13.5f;
        node_2->values[6] = 13.5f;
        node_2->values[7] = 13.5f;
        node_2->values[8] = 1.0f;
        node_2->values[9] = 13.5f;
        node_2->values[10] = 13.5f;
        node_2->values[11] = 13.5f;
        node_2->values[12] = 1.0f;
        node_1->values[6] = 300.0f;
        node_1->values[7] = 0.5f;
        node_1->values[8] = 60.0f;
        node_0->values[0] = 55.0f;
        node_0->values[1] = 65.0f;
        node_0->values[2] = 24.0f;
        node_0->values[3] = 24.0f;
        node_0->values[4] = 24.0f;
        node_0->values[5] = 24.0f;
        tip->values[0] = 160.0f;
        end->values[0] = 160.0f;
    }
}
