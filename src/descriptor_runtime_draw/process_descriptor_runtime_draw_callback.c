#include "m2c_prelude.h"
typedef union Vector {u128 q;f32 v[4];} Vector;
typedef struct DrawNode DrawNode;
struct DrawNode {DrawNode *next;u8 pad4[8];u32 flags;Vector header;u8 pad20[16];Vector color,coords,xy;};
typedef struct Descriptor {u8 pad0[8];u32 flags;u8 padC[0x94];s32 blend; s32 texture;} Descriptor;
typedef struct DescriptorRuntimeInstance {u8 pad0[0x14];Descriptor *descriptor;u8 pad18[0x24];DrawNode *head;u8 pad40[4];u8 sentinel[12];} DescriptorRuntimeInstance;
extern u32 D_00427918;
extern const Vector *D_0042823C;
extern const u64 D_00404620[];
extern void func_00135CA0(s32,s32,s32,const void *,s32,u64,s32);
extern void func_00136A80(const void *,const f32 *,const void *,const f32 *);
extern void func_00136BE0(const void *,const f32 *,const void *);
extern void flush_render_packet_batch(void);
extern void queue_zbuf_register_update(s32,s32);
extern void set_render_dispatch_mode(s32);
extern void update_render_state_token_pair(s32,u32);
void process_descriptor_runtime_draw_callback(DescriptorRuntimeInstance *arg0)
{
    u32 old;
    DrawNode *end;
    u64 extra;
    Descriptor *descriptor;
    DrawNode *node;
    s32 count;
    s32 setup;
    s32 mode;
    end=(DrawNode *)arg0->sentinel;
    extra=0;
    count=0;
    setup=1;
    descriptor=arg0->descriptor;
    node=arg0->head;
    old=D_00427918;
    mode=3;
    if(descriptor->flags&1) {
        mode|=0x800;
        extra=D_00404620[descriptor->blend];
    }
    if(descriptor->flags&2) mode|=0x1000;
    queue_zbuf_register_update(0,(descriptor->flags&0x02000000)?1:0);
    if(!(descriptor->flags&0x01000000)) update_render_state_token_pair(0,(D_00427918&0xFFF9FFFF)|0x20000);
    set_render_dispatch_mode(1);
    if(descriptor->flags&0x1000) {
        s32 texture=descriptor->texture;
        Vector product;
        mode|=0x24;
        while(node!=end) {
            if(!(node->flags&1)) {
                const Vector *color;
                if(count==0x80) {
                    setup=1;
                    count=0;
                    flush_render_packet_batch();
                    set_render_dispatch_mode(setup);
                }
                if(setup) {
                    func_00135CA0(1,mode,0,0,texture,extra,0);
                    texture=-1;
                    setup=0;
                }
                if(D_0042823C) {
                    const Vector *scale=D_0042823C;
                    Vector *out=&product;
                    const Vector *source=&node->color;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1,0(source)
                        lqc2 vf2,0(scale)
                        vmul.xyzw vf1,vf1,vf2
                        sqc2 vf1,0(out)
                    }
                    color=&product;
                } else color=&node->color;
                func_00136A80(&node->header,node->xy.v,color,node->coords.v);
                count++;
            }
            node=node->next;
        }
    } else {
        Vector product;
        while(node!=end) {
            if(!(node->flags&1)) {
                const Vector *color;
                if(count==0x80) {
                    setup=1;
                    count=0;
                    flush_render_packet_batch();
                    set_render_dispatch_mode(setup);
                }
                if(setup) {
                    func_00135CA0(1,mode,0,0,-1,extra,0);
                    setup=0;
                }
                if(D_0042823C) {
                    const Vector *scale=D_0042823C;
                    Vector *out=&product;
                    const Vector *source=&node->color;
                    /* VU0 macro code */
                    asm volatile {
                        lqc2 vf1,0(source)
                        lqc2 vf2,0(scale)
                        vmul.xyzw vf1,vf1,vf2
                        sqc2 vf1,0(out)
                    }
                    color=&product;
                } else color=&node->color;
                func_00136BE0(&node->header,node->xy.v,color);
                count++;
            }
            node=node->next;
        }
    }
    flush_render_packet_batch();
    set_render_dispatch_mode(0);
    update_render_state_token_pair(0,old);
}
