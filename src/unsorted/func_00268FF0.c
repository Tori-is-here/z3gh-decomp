#include "m2c_prelude.h"

typedef void (*TaskCallback)(void *);
#include "selection_menu_task.h"
extern void func_001F3590(void);
extern void func_002EAF10(TaskCallback);
extern s32 func_002ED7B0(void);
extern void func_002ED7D0(void);
extern void func_00268F80(void *), func_00268F90(void *);

void func_00268FF0(SelectionMenuTask *task)
{
    SelectionMenuState *state = task->selection;
    TaskCallback callback;
    func_00268E50(state);
    switch (func_002ED7B0()) {
    case 4:
        func_002EAF10(func_00268F80);
        func_002ED7D0();
        func_001F3590();
        callback = func_00268F90;
        task->callback.raw = (callback == 0) ? (0) : (callback);
        break;

    case 5:
        func_002ED7D0();
        callback = func_002691B0;
        task->callback.raw = (callback == 0) ? (0) : (callback);
        func_001F3590();
        break;

    case 3:
        func_002ED7D0();
        switch (state->selected) {
        case 0:
            callback = func_002691B0;
            task->callback.raw = (callback == 0) ? (0) : (callback);
            break;

        case 1:
            callback = func_002691B0;
            task->callback.raw = (callback == 0) ? (0) : (callback);
            break;
        }

        func_001F3590();
        break;
    }
}
