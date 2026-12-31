#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Speech {
    u8 unknown_00[0x10];
    void *task;
    u8 unknown_14[0x24];
    s32 route;
    u8 unknown_3C[0x14];
    s32 state;
} Speech;
typedef struct Settings {
    u8 unknown_00[0x1E];
    s16 screen_x;
    s16 screen_y;
    u8 unknown_22[0x1F];
    s8 language;
} Settings;
typedef struct SaveData { u8 bytes[0xD6C0]; } SaveData;
extern Speech *D_00428504;
extern Settings D_00496098;
extern s8 D_004960D9[], D_0046A5D6[];
extern SaveData D_00543C90[];
extern const char D_00426A90[], D_00426AB0[], D_00426AD0[], D_00426AF0[], D_00426B08[];
extern s32 func_002ED7B0(void);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void release_pool_block(void *);
extern void *memcpy(void *, const void *, u32);
extern s32 func_001F2300(void *, s32);
extern void func_001F3580(void);
extern void func_002E80C0(void);
extern void func_002E7A60(void);
extern void adjust_gs_display_origin(s32, s32);
extern void cleanup_audio_routes(s32);
extern void *queue_file_category_path(s32, const char *, s32);
extern void func_002DB600();
extern void func_002E8750();
static inline void apply_save(void)
{
    SaveData *save = allocate_pool_block(sizeof(SaveData), 0, D_00426B08, 0x8F0);

    memcpy(save, &D_00543C90[D_0046A5D6[0]], sizeof(SaveData));
    func_001F2300(save, sizeof(SaveData));
    release_pool_block(save);
}
static inline void stop_speech(void)
{
    Speech *speech = D_00428504;

    if (speech && speech->task) {
        set_task_callback(speech->task, func_002DB600);
        cleanup_audio_routes(speech->route);
        speech->state = 2;
    }
}
static inline void load_language(s32 language)
{
    const char *sounds[2] = {D_00426A90, D_00426AB0};
    const char *texts[2] = {D_00426AD0, D_00426AF0};

    if (language < 0 || language >= 2)
        language = 1;
    D_004960D9[0] = language;
    queue_file_category_path(2, sounds[language], 0);
    queue_file_category_path(3, texts[language], 1);
}
static inline void place_screen(void)
{
    s16 *screen = (s16 *)&D_00496098;

    adjust_gs_display_origin(screen[15], screen[16]);
}
void func_002E8590(void *task)
{
    Settings *settings;

    switch (func_002ED7B0()) {
    case 4:
        apply_save();
        break;
    case 5:
    case 3:
        break;
    default:
        return;
    }
    func_001F3580();
    func_002E80C0();
    func_002E7A60();
    place_screen();
    settings = &D_00496098;
    stop_speech();
    load_language(settings->language);
    set_task_callback(task, func_002E8750);
}
