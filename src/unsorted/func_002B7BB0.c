#include "m2c_prelude.h"
typedef struct CharacterFiles {
    void *model;
    void *texture;
    void *motion;
    void *sounds[2];
    void *extra[2];
    u8 unknown_001C[0x1C];
    void *buffer;
    void *work;
    u8 unknown_0040[0x2044];
    void *table;
    u8 unknown_2088[0x58];
} CharacterFiles;
typedef struct StageFile { void *file; u8 unknown_04[0xCC]; } StageFile;
typedef struct EffectFile { void *file; u8 unknown_04[0xAC]; } EffectFile;
typedef struct LightFile { void *file; s32 unknown_04; void *record; u8 unknown_0C[0x24]; } LightFile;
typedef struct SoundFile { void *file; u8 unknown_04[8]; } SoundFile;
typedef struct Stream { u8 unknown_00[0x28]; } Stream;
extern CharacterFiles D_00560150[][4];
extern StageFile D_005710B0[][2];
extern EffectFile D_00570850[][2];
extern LightFile D_00570B10[][3];
extern SoundFile D_00570C30[][48];
extern Stream D_005713F0[][4];
extern f32 D_00571608[], D_0057160C[];
extern void *memset(void *, s32, u32);
extern void release_file_work_reference(void *);
extern void release_pool_block(void *);
extern void release_transform_record(void *);
extern void func_002B5D80(void *);
extern void set_character_resource_file_mode(s32);
void func_002B7BB0(s32 bank)
{
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        if (D_00560150[bank][i].model != 0)
            release_file_work_reference(D_00560150[bank][i].model);
        if (D_00560150[bank][i].texture != 0)
            release_file_work_reference(D_00560150[bank][i].texture);
        if (D_00560150[bank][i].motion != 0)
            release_file_work_reference(D_00560150[bank][i].motion);
        for (j = 0; j < 2; j++) {
            if (D_00560150[bank][i].sounds[j] != 0)
                release_file_work_reference(D_00560150[bank][i].sounds[j]);
        }
        for (j = 0; j < 2; j++) {
            if (D_00560150[bank][i].extra[j] != 0)
                release_file_work_reference(D_00560150[bank][i].extra[j]);
        }
        if (D_00560150[bank][i].buffer != 0)
            release_pool_block(D_00560150[bank][i].buffer);
        if (D_00560150[bank][i].work != 0)
            release_pool_block(D_00560150[bank][i].work);
        if (D_00560150[bank][i].table != 0)
            release_pool_block(D_00560150[bank][i].table);
    }
    for (i = 0; i < 2; i++) {
        if (D_005710B0[bank][i].file != 0)
            release_file_work_reference(D_005710B0[bank][i].file);
    }
    for (i = 0; i < 2; i++) {
        if (D_00570850[bank][i].file != 0)
            release_file_work_reference(D_00570850[bank][i].file);
    }
    for (i = 0; i < 3; i++) {
        if (D_00570B10[bank][i].file != 0)
            release_file_work_reference(D_00570B10[bank][i].file);
        if (D_00570B10[bank][i].record != 0)
            release_transform_record(D_00570B10[bank][i].record);
    }
    for (i = 0; i < 48; i++) {
        if (D_00570C30[bank][i].file != 0)
            release_file_work_reference(D_00570C30[bank][i].file);
    }
    for (i = 0; i < 4; i++)
        func_002B5D80(&D_005713F0[bank][i]);
    D_00571608[0] = 2048.0f;
    D_0057160C[0] = 2048.0f;
    memset(D_00560150[bank], 0, sizeof(CharacterFiles) * 4);
    memset(D_00570850[bank], 0, sizeof(EffectFile) * 2);
    memset(D_00570B10[bank], 0, sizeof(LightFile) * 3);
    memset(D_00570C30[bank], 0, sizeof(SoundFile) * 48);
    memset(D_005710B0[bank], 0, sizeof(StageFile) * 2);
    memset(D_005713F0[bank], 0, sizeof(Stream) * 4);
    set_character_resource_file_mode(0);
}
