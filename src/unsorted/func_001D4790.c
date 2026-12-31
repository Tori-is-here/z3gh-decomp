#include "m2c_prelude.h"
#include "vu_inline.h"
typedef f32 Matrix[16];
typedef struct Pose { u8 unknown_000[0x408]; Matrix *matrices; } Pose;
typedef struct Bone { u8 unknown_00[0x48]; s16 index; } Bone;
typedef struct Resource { u8 unknown_00[0x40]; Bone *bone; } Resource;
typedef struct Node { Matrix world; Matrix local; u8 unknown_080[0x50]; Matrix rest; u8 unknown_110[0x18]; Resource *resource; } Node;
typedef struct Sample { f32 point[4]; u8 unknown_10[0x10]; } Sample;
typedef struct Settings { u8 unknown_00[0x1E]; s16 count; u8 unknown_20[0x60]; Sample samples[1]; } Settings;
typedef struct Driver {
    Pose *pose;
    Node *node;
    s32 unknown_08;
    Settings *settings;
    f32 positions[8][4];
    s16 bones[8];
} Driver;
extern Driver *D_00428184;
extern Settings *D_00428188;
extern Node *D_0042818C;
extern Resource *D_00428190;
extern Pose *D_004281A0;
extern Matrix *D_004281A4;
extern Matrix *D_004281A8;
extern Matrix *D_004279B0;
extern void save_vu_matrix_and_load_optional(const void *);
extern void transform_vectors_with_vu_matrix(const void *);
extern void func_001D4280(void);
static inline void select_driver(Driver *driver)
{
    D_00428184 = driver;
    D_00428188 = driver->settings;
    D_004281A0 = driver->pose;
    D_0042818C = driver->node;
    D_00428190 = D_0042818C->resource;
    D_004281A4 = &D_0042818C->local;
    D_004281A8 = &D_0042818C->rest;
}
static inline void update_positions(void)
{
    Driver *driver = D_00428184;
    Settings *settings = D_00428188;
    Pose *pose = D_004281A0;
    s32 i;

    for (i = 0; i < settings->count; i++) {
        void *point = &settings->samples[i];

        save_vu_matrix_and_load_optional(0);
        transform_vectors_with_vu_matrix(pose->matrices[driver->bones[i]]);
        vu_transform_point(driver->positions[i], point);
        vu_restore_transform();
    }
}
void func_001D4790(Driver *driver)
{
    select_driver(driver);
    update_positions();
    save_vu_matrix_and_load_optional(0);
    transform_vectors_with_vu_matrix(D_004281A0->matrices[D_00428190->bone->index]);
    vu_store_transform(D_004279B0);
    vu_restore_transform();
    func_001D4280();
}
