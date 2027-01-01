#include "common.h"

void func_00153988(void);
void func_001539A0(void);
void func_0015E858(void);
void cvFsExecServer(void);
void func_00165D30(void);
void func_00156F30(void);

extern s32 D_003BB3E0;

void func_001574C8(void)
{
    func_00153988();
    if (D_003BB3E0 != 0) {
        func_001539A0();
        return;
    }
    D_003BB3E0 = 1;
    func_001539A0();
    func_0015E858();
    D_003BB3E0 = 2;
    cvFsExecServer();
    D_003BB3E0 = 3;
    func_00165D30();
    D_003BB3E0 = 4;
    cvFsExecServer();
    D_003BB3E0 = 5;
    func_0015E858();
    D_003BB3E0 = 6;
    func_00156F30();
    D_003BB3E0 = 0;
}
