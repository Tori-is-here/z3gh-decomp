typedef signed int s32;
typedef unsigned char u8;
extern u8 D_004363C0[], D_004363F0[], D_00436400[], D_00436410[];
extern s32 D_004362C0[], D_00436418[];
extern u8 *D_00436420[];
extern s32 *D_00427FA0;
extern volatile s32 D_00427FA4, D_00427FA8, D_00427FAC, D_00427FB0;
extern u8 * volatile D_00427FB4;
extern s32 D_00427FB8, D_00427FC0;
extern volatile s32 D_00427FBC;
extern u8 * volatile D_00427FC4;
extern volatile s32 D_00427FC8[2];
extern s32 sceSifCheckStatRpc(void *);
extern s32 sceSifCallRpc(void *,s32,s32,void *,s32,void *,s32,void *,void *);
extern s32 sif_dma_transfer(void *,s32,s32,s32);
extern void *memcpy(void *,const void *,unsigned int);
void service_sound_rpc_transfer(void) {
 s32 size;
 s32 reply;
 if (D_00427FA8 == 0) return;
 while (sceSifCheckStatRpc(D_004363C0)) {}
 if (sceSifCallRpc(D_004363C0,25,0,0,0,D_004362C0,4,0,0)<0) return;
 reply=D_004362C0[0];
 switch(D_00427FA8) {
 case 1:
 size=D_00427FB0-D_00427FAC;
 if(size>0x8000) size=0x8000;
 else D_00427FA8=2;
 sif_dma_transfer(D_00427FB4+D_00427FAC,D_00427FB8,size,1);
 D_00427FAC+=size;
 if(D_00427FA8==1) return;
 case 2:
 if(D_00427FA4==0) {
 memcpy(D_00427FA0,D_004363F0,16);
 sceSifCallRpc(D_004363C0,5,1,D_00427FA0,16,0,0,0,0);
 } else {
 memcpy(D_00427FA0,D_00436400,16);
 sceSifCallRpc(D_004363C0,18,1,D_00427FA0,16,0,0,0,0);
 }
 D_00427FA8=0;
 break;
 case 3:
 size=D_00427FB0-D_00427FAC;
 if(size>0x8000) size=0x8000;
 else D_00427FA8=4;
 sif_dma_transfer(D_00427FB4+D_00427FAC,D_00427FB8,size,1);
 D_00427FAC+=size;
 break;
 case 4:
 size=D_00436418[0];
 if(size<0x8000) D_00427FA8=6;
 else {
 D_00427FC0=size;
 D_00427FA8=5;
 size=0x8000;
 }
 { s32 dest = D_00427FC8[0];
 sif_dma_transfer(D_00436420[0],dest,size,1); }
 memcpy(D_00427FA0,D_00436410,32);
 D_00427FBC=1;
 D_00427FAC=size;
 D_00427FC4=D_00436420[0];
 sceSifCallRpc(D_004363C0,24,3,D_00427FA0,32,0,0,0,0);
 break;
 case 5:
 if(reply==D_00427FBC) break;
 size=D_00427FC0-D_00427FAC;
 if(size>0x8000) size=0x8000;
 else D_00427FA8=6;
 sif_dma_transfer(D_00427FC4+D_00427FAC,D_00427FC8[D_00427FBC],size,1);
 { s32 *work = D_00427FA0;
 work[0]=D_00427FBC;
 work[1]=size; }
 sceSifCallRpc(D_004363C0,26,3,D_00427FA0,16,0,0,0,0);
 D_00427FAC+=size;
 D_00427FBC^=1;
 break;
 case 6:
 if(reply==-1) D_00427FA8=0;
 break;
 }
}
