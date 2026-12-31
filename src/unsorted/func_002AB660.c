#include "m2c_prelude.h"

typedef struct FileWork {
    u8 unknown_00[0x50];
    void *data;
} FileWork;
typedef struct FileRequest {
    u8 unknown_00[4];
    s16 state;
    u8 unknown_06[0x3A];
    FileWork *work;
} FileRequest;
typedef struct Loaded {
    void *work;
    void *data;
    u8 unknown_08[0x10];
} Loaded;
typedef struct Script {
    s32 *group;
    u8 unknown_04[0xC];
    void (*cancel)(void);
    u8 unknown_14[4];
    FileRequest *second_request;
    FileRequest *request;
} Script;
typedef struct Command {
    s32 slot;
    u8 unknown_04[0x28];
    s32 *arguments;
} Command;
extern Loaded D_0055FCE0[][10];
extern void func_002B7200(FileRequest **);
extern void func_002AB570(void);
extern void release_file_request(FileRequest *, s32);
extern void release_file_work_reference(FileWork *);

s32 func_002AB660(Script *script, Command *command)
{
    FileRequest *request;
    s32 *group;
    s32 slot;
    void *data;
    FileWork *work;
    Loaded *loaded;
    s32 result;

    command->slot = command->arguments[1];
    script->second_request = 0;
    func_002B7200(&script->request);
    script->cancel = func_002AB570;
    request = script->request;
    group = script->group;
    slot = command->arguments[1];
    if (request->state != 3) {
        result = 3;
    } else {
        script->cancel = 0;
        work = request->work;
        data = work->data;
        loaded = &D_0055FCE0[*group][slot];
        if (loaded->work != 0) {
            release_file_work_reference(loaded->work);
            loaded->work = 0;
        }
        loaded->work = work;
        loaded->data = data;
        request->work = 0;
        release_file_request(request, 0);
        if (script->second_request != 0)
            release_file_request(script->second_request, 0);
        script->second_request = 0;
        script->request = 0;
        result = 1;
    }
    return result;
}
