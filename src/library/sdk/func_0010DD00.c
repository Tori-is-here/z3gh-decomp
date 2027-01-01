/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/kfiv_sifrpc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libkernl/sifrpc.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

struct SemaParam_X {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};
typedef struct {
    void *paddr;
    unsigned int pid;
    int tid;
} RecvData_X;
typedef struct {
    int hdr[4];
    int pad10;
    void *pkt_addr;
    unsigned int rpc_id;
    RecvData_X *recv;
    unsigned int src;
    unsigned int dest;
    int size;
} OtherPkt_X;
extern int D_0042B040[];
extern char D_00414C28[];
OtherPkt_X *_sceRpcGetPacket(void *);
void _sceRpcFreePacket(void *);
int CreateSema(struct SemaParam_X *);
int DeleteSema(int);
int WaitSema(int);
unsigned int sceSifSendCmd(unsigned int, void *, int, void *, void *, int);
int func_0010DD00(RecvData_X *rd, void *src, void *dest, int size, unsigned int mode)
{
    struct SemaParam_X param;
    OtherPkt_X *packet;

    packet = _sceRpcGetPacket(D_0042B040);
    if (packet == 0) {
        return -1;
    }
    rd->paddr = packet;
    rd->pid = packet->rpc_id;
    packet->src = (unsigned int)src;
    packet->dest = (unsigned int)dest;
    packet->size = size;
    packet->pkt_addr = packet;
    packet->recv = rd;
    if (!(mode & 1)) {
        param.maxCount = 1;
        param.option = (unsigned int)D_00414C28;
        param.initCount = 0;
        rd->tid = CreateSema(&param);
        if (rd->tid < 0) {
            _sceRpcFreePacket(packet);
            return -3;
        }
        if (!sceSifSendCmd(0x8000000C, packet, 0x40, 0, 0, 0)) {
            _sceRpcFreePacket(packet);
            DeleteSema(rd->tid);
            return -2;
        }
        WaitSema(rd->tid);
        DeleteSema(rd->tid);
        return 0;
    }
    rd->tid = -1;
    if (!sceSifSendCmd(0x8000000C, packet, 0x40, 0, 0, 0)) {
        _sceRpcFreePacket(packet);
        return -2;
    }
    return 0;
}
