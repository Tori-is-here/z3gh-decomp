#include "m2c_prelude.h"
typedef struct ShotOwner ShotOwner;
typedef struct { u8 a[0x830]; u8 anchor_words[4]; u8 b[0x17fc]; } CharacterBank;
typedef struct { u8 a[0x2c]; u32 flags; u8 b[0x50]; } CharacterFlags;
typedef struct { u8 a[0x20]; s32 index, mode; } ModeRequest;
typedef struct {
    u8 a[0x50]; s16 cnt, selector, enabled, kind, reserved;
    u8 b[0x12]; void *owner;
    u8 c[8]; u32 options;
    u8 d[0x18]; s16 audio[3]; u8 e[6]; s16 route, start, end; u8 f[0xa];
} ShotRequest;
typedef struct { u8 a[0x10]; void *owner; s16 group, command; u8 b[8]; } ModeCommand;
extern CharacterBank *D_00428160;
extern CharacterFlags *D_00427A54;
extern void *memset_00125858(void*,s32,u32);
extern void prepare_shot_resource_message(ShotRequest *);
extern void dispatch_character_shot_resource_operation(s32,ShotRequest *);
extern void func_00260790(ModeCommand *);
extern void func_002457E0(s32,s32);
extern void func_002458E0(s32);
void process_character_animation_mode_record(ModeRequest *request)
{
    ModeCommand command;
    ShotRequest shot;
    s32 index = request->index;
    CharacterBank *entry = &D_00428160[index];
    CharacterFlags *flags = &D_00427A54[index];
    void *owner = &entry->anchor_words;
    memset_00125858(&command, 0, sizeof(command));
    switch (request->mode) {
    case 0:
        memset_00125858(&shot, 0, sizeof(shot));
        shot.cnt = 2;
        shot.selector = 0;
        shot.enabled = 1;
        shot.kind = 4;
        shot.start = 7;
        shot.audio[0] = 4;
        shot.end = 9;
        shot.audio[1] = 4;
        shot.audio[2] = 4;
        shot.reserved = 0;
        shot.route = 0;
        shot.owner = owner;
        shot.options = 0;
        prepare_shot_resource_message(&shot);
        dispatch_character_shot_resource_operation(shot.selector, &shot);
        command.group = 4;
        command.owner = owner;
        command.command = 6;
        func_00260790(&command);
        break;

    case 1:
        flags->flags |= 0x10;
        command.group = 4;
        command.command = 5;
        command.owner = owner;
        func_00260790(&command);
        break;

    case 2:
        if (flags->flags & 0x10) {
            func_002457E0(request->index, 4);
            command.group = 4;
            command.owner = owner;
            command.command = 5;
            func_00260790(&command);
            flags->flags &= ~0x10u;
            func_002458E0(request->index);
        }
        break;
    }
}
