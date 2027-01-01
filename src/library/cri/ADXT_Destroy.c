#include "common.h"

typedef struct Item Item;
typedef struct ItemTable {
    u8 pad_00[0xC];
    void (*release)(Item *);
} ItemTable;

struct Item {
    ItemTable *table;
};

typedef struct Player {
    s8 state;
    s8 unknown_01;
    s8 unknown_02;
    s8 channels;
    void *decoder;
    void *source;
    void *output;
    Item *input;
    u8 pad_14[4];
    Item *first[2];
    u8 pad_20[0x54];
    void *unknown_74;
    Item *second[2];
    Item *third[2];
    u8 pad_88[0xC];
    void *unknown_94;
    u8 pad_98[0x2C];
} Player;

extern const char D_00418EC0[];

void ADXERR_CallErrFunc1(const char *);
void func_0015F5C0(void);
void func_0015F5E8(Player *);
void func_0015F610(Player *);
void adxt_stop(Player *);
void func_00159C98(void *);
void func_0015A1B8(void *);
void func_0015E308(void *, s32, s32);
void func_0015DFB0(void *);
void func_0016AE00(void *);
void func_00153988(void);
void func_0014FB80(void *);
void *memset(void *, s32, u32);
void func_001539A0(void);

void ADXT_Destroy(Player *arg0)
{
    s32 i;

    if (arg0 == NULL) {
        ADXERR_CallErrFunc1(D_00418EC0);
        return;
    }
    func_0015F5C0();
    func_0015F5E8(arg0);
    func_0015F610(arg0);
    if (arg0->state == 1)
        adxt_stop(arg0);
    if (arg0->output != NULL) {
        void *old = arg0->output;
        arg0->output = NULL;
        func_00159C98(old);
    }
    if (arg0->decoder != NULL) {
        void *old = arg0->decoder;
        arg0->decoder = NULL;
        func_0015A1B8(old);
    }
    if (arg0->source != NULL) {
        void *old = arg0->source;
        arg0->source = NULL;
        func_0015E308(old, 0, 0);
        func_0015DFB0(old);
    }
    if (arg0->unknown_94 != NULL) {
        void *old = arg0->unknown_94;
        arg0->unknown_94 = NULL;
        func_0016AE00(old);
    }
    func_00153988();
    if (arg0->input != NULL) {
        Item *old = arg0->input;
        arg0->input = NULL;
        old->table->release(old);
    }
    for (i = 0; i < arg0->channels; i++) {
        if (arg0->first[i] != NULL) {
            Item *old = arg0->first[i];
            arg0->first[i] = NULL;
            old->table->release(old);
        }
        if (arg0->second[i] != NULL) {
            Item *old = arg0->second[i];
            arg0->second[i] = NULL;
            old->table->release(old);
        }
        if (arg0->third[i] != NULL) {
            Item *old = arg0->third[i];
            arg0->third[i] = NULL;
            old->table->release(old);
        }
    }
    if (arg0->unknown_74 != NULL) {
        void *old = arg0->unknown_74;
        arg0->unknown_74 = NULL;
        func_0014FB80(old);
    }
    memset(arg0, 0, 0xC4);
    arg0->state = 0;
    func_001539A0();
}
