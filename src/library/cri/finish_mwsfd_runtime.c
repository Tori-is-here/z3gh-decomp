#include "common.h"

typedef struct Player {
    s32 unknown_00;
    s32 unknown_04;
    u8 pad_08[0x2B0];
} Player;

typedef struct Library {
    u8 pad_00[0x6C];
    Player players[8];
} Library;

extern s32 D_003DD260;

Library *func_00185CF8(void);
void func_00184548(Player *);
void func_0018B588(void);
void func_0018B628(void);
void func_0018B5D8(void);
void func_00188DD8(void);
void func_0016B760(void);
void func_00186268(void);
void func_00157830(void);
void func_0018C588(void);
void func_0016FD60(void);
void func_0016F010(void);
void func_0016F550(void);
void func_0018B4B0(void);

void finish_mwsfd_runtime(void)
{
    Library *library = func_00185CF8();
    s32 i;

    if (--D_003DD260 != 0)
        return;
    for (i = 0; i < 8; i++) {
        Player *player = &library->players[i];
        if (player->unknown_04 == 1)
            func_00184548(player);
    }
    func_0018B588();
    func_0018B628();
    func_0018B5D8();
    func_00188DD8();
    func_0016B760();
    func_00186268();
    func_00157830();
    func_0018C588();
    func_0016FD60();
    func_0016F010();
    func_0016F550();
    func_0018B4B0();
}
