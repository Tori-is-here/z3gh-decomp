typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Slot {
 s32 id, a4, a8, ac, a10, a14, a18, count, a20;
 u32 *b0, *b1, *b2, *b3;
 u8 *b4;
 s32 r1,r2,r3,a44,a48,a4c,a50,a54;
 u8 *indices;
} Slot;
extern Slot *D_00428154;
extern u32 *D_00428140,*D_00428144,*D_00428148,*D_0042814C;
extern u8 *D_00428150;
extern s32 D_00428138,D_0042813C;
extern char D_00416D00[];
extern void destroy_tcb_callback_slot_pool(void);
extern void *calloc_001248A0(s32,s32);
extern void *allocate_pool_block(s32,s32,const char *,s32);
static inline s32 round4(s32 n) { return (n+3) & -4; }
static inline s32 words(s32 n) { return n >> 2; }
#define ALLOC(n) (mode == 0 ? calloc_001248A0(64,(n)) : allocate_pool_block((n),0,D_00416D00,130))
void initialize_tcb_callback_slot_pool(s32 count,s32 payload,s32 size0,s32 size1,s32 size2,s32 size3,s32 mode)
{
 s32 i,j;
 Slot *p;
 u8 *q;
 destroy_tcb_callback_slot_pool();
 size0=round4(size0);
 size1=round4(size1);
 size2=round4(size2);
 size3=round4(size3);
 D_00428154=ALLOC(count*92);
 for(i=0,p=D_00428154;i<count;i++,p++) {
 p->indices=ALLOC(payload);
 }
 D_00428140=ALLOC(size0);
 D_00428144=ALLOC(size1*count);
 D_00428148=ALLOC(count*(size2*payload));
 D_0042814C=ALLOC(count*(size3*payload));
 D_00428150=ALLOC(count*(payload*128));
 size1 = words(size1);
 size2 = words(size2);
 size3 = words(size3);
 for(i=0,p=D_00428154;i<count;i++,p++) {
 p->id=i;
 p->a4=0;
 p->a8=0;
 p->ac=0;
 p->a10=0;
 p->a14=0;
 p->a18=1;
 p->count=payload;
 p->a20=0;
 p->b0=D_00428140;
 p->b1=D_00428144+size1*i;
 p->b2=D_00428148+i*(size2*payload);
 p->b3=D_0042814C+i*(size3*payload);
 p->b4=D_00428150+(payload*i)*128;
 p->r1=size1*4;
 p->r2=size2*4;
 p->r3=size3*4;
 p->a44=0;
 p->a48=0;
 p->a4c=0;
 p->a50=0;
 p->a54=0;
 for(j=0,q=p->indices;j<payload;j++,q++) *q=j;
 }
 D_00428138=count;
 D_0042813C=mode;
}
