#include "m2c_prelude.h"
typedef struct RenderNode RenderNode;
extern void func_002C84A0(void *, s32);
extern RenderNode *acquire_render_record_node(void *, float);
extern RenderNode *build_render_node_from_source(void *, float);
extern void collect_render_node_graph(RenderNode *, s32);
extern void set_resource_translation_context(s32, s32);
extern s32 g_mode_render_context_reset_word_00427EB8, D_004282F8, D_004282FC, D_00428300;
extern u8 *g_mode_reset_word_00428388;
typedef struct Obj { RenderNode *n0,*n4,*n8,*nC,*n10,*n14,*n18,*n1C,*n20,*n24,*n28,*n2C,*n30,*n34,*n38,*n3C,*n40; void *n44; s32 n48,n4C; u8 n50,n51,n52,n53,n54,n55; } Obj;
#define SLOT_0 n0
#define SLOT_4 n4
#define SLOT_8 n8
#define SLOT_0xC nC
#define SLOT_0x10 n10
#define SLOT_0x14 n14
#define SLOT_0x18 n18
#define SLOT_0x2C n2C
#define SLOT_0x30 n30
#define SLOT_0x34 n34
#define SLOT_0x38 n38
#define SLOT_0x3C n3C
#define SLOT_0x40 n40
#define NODE(o) (arg0->SLOT_##o)
#define RES(o) (*(void **)((u8 *)*(void **)((u8 *)*(void **)(s0+12)+0x1C)+(o)))
#define CONTEXT() s0=g_mode_reset_word_00428388; a=*(s32 *)(s0+0x10); D_004282F8=a; D_00428300=0x1000; D_004282FC=0; set_resource_translation_context(a,0x1000); g_mode_render_context_reset_word_00427EB8=0
void func_0026BC90(Obj *arg0) {
 u8 *s0;
 s32 i;
 RenderNode **p;
 s32 a;
 func_002C84A0(*(void **)((u8 *)arg0+0x58),-1);
 *((u8 *)arg0+0x65)=3;
 *(s32 *)((u8 *)arg0+0x5C)=0x42700000;
 CONTEXT();
 if(NODE(0)) collect_render_node_graph(NODE(0),1);
 NODE(0)=acquire_render_record_node(RES(8),0.0f);
 if(NODE(0x2C)) collect_render_node_graph(NODE(0x2C),1);
 NODE(0x2C)=acquire_render_record_node(RES(0x2C),0.0f);
 if(NODE(0x30)) collect_render_node_graph(NODE(0x30),1);
 NODE(0x30)=acquire_render_record_node(RES(0x38),0.0f);
 CONTEXT();
 if(NODE(4)) collect_render_node_graph(NODE(4),1);
 NODE(4)=acquire_render_record_node(RES(0x20),0.0f);
 if(NODE(8)) collect_render_node_graph(NODE(8),1);
 NODE(8)=acquire_render_record_node(RES(0x14),0.0f);
 CONTEXT();
 i=0;
 p=(RenderNode **)arg0;
 do {
 if(p[3]) collect_render_node_graph(p[3],1);
 i++;
 p++;
 } while(i<4);
 *((u8 *)arg0+0x69)|=3;
 NODE(0xC)=build_render_node_from_source(*(void **)((u8 *)*(void **)((u8 *)*(void **)(s0+12)+0x14)+8),0.0f);
 NODE(0x10)=acquire_render_record_node(RES(0xC4),0.0f);
 NODE(0x14)=acquire_render_record_node(RES(0xAC),0.0f);
 NODE(0x18)=acquire_render_record_node(RES(0xB4),0.0f);
 CONTEXT();
 if(NODE(0x34)) collect_render_node_graph(NODE(0x34),1);
 NODE(0x34)=acquire_render_record_node(RES(0x44),0.0f);
 if(NODE(0x38)) collect_render_node_graph(NODE(0x38),1);
 NODE(0x38)=acquire_render_record_node(RES(0x50),0.0f);
 if(NODE(0x3C)) { collect_render_node_graph(NODE(0x3C),1); NODE(0x3C)=0; }
 if(NODE(0x40)) collect_render_node_graph(NODE(0x40),1);
 NODE(0x40)=acquire_render_record_node(RES(0x78),0.0f);
}
