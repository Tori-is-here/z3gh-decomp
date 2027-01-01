#include "common.h"

typedef s32 Quad __attribute__((mode(TI)));

#define IPU_CMD (*(volatile u32 *)0x10002000)
#define IPU_CTRL (*(volatile s32 *)0x10002010)
#define IPU_FIFO (*(volatile Quad *)0x10007010)

extern volatile Quad D_003A2F90[];
extern Quad D_003A2FE0[];

void func_00109B60(u32);

void func_00109BD8(void)
{
    func_00109B60(1);
    IPU_CTRL = 0x40000000;
    while (IPU_CTRL < 0) {
    }
    IPU_CMD = 0;
    while (IPU_CTRL < 0) {
    }
    IPU_FIFO = D_003A2F90[0];
    IPU_FIFO = D_003A2F90[1];
    IPU_FIFO = D_003A2F90[2];
    IPU_FIFO = D_003A2F90[3];
    IPU_FIFO = D_003A2F90[4];
    IPU_FIFO = D_003A2F90[4];
    IPU_FIFO = D_003A2F90[4];
    IPU_FIFO = D_003A2F90[4];
    IPU_CMD = 0x50000000;
    while (IPU_CTRL < 0) {
    }
    IPU_CMD = 0x58000000;
    while (IPU_CTRL < 0) {
    }
    IPU_FIFO = D_003A2FE0[0];
    IPU_FIFO = D_003A2FE0[1];
    IPU_CMD = 0x60000000;
    while (IPU_CTRL < 0) {
    }
    IPU_CMD = 0x90000000;
    while (IPU_CTRL < 0) {
    }
    IPU_CTRL = 0x40000000;
    while (IPU_CTRL < 0) {
    }
    IPU_CMD = 0;
    while (IPU_CTRL < 0) {
    }
}
