#include "common.h"
typedef struct { s16 channels; u16 sample_rate; } RouteSetup;
typedef struct { s32 object; s32 state; u32 gain; s32 pending; } AudioRoute;
extern s32 ADXT_Create(s32,void *,s32);
extern void *calloc_001248A0(u32,u32);
extern u32 D_00427E80;
extern s8 D_00427E84;
extern AudioRoute *g_audio_route_table_00427E8C;
extern void **D_00427E90;
extern u8 *D_00427E94;
extern u8 *D_00427E98;
extern s32 D_00427E9C;
void initialize_audio_routes(s32 count,s32 blocks,const RouteSetup *config)
{
    s32 i,size;
    AudioRoute *route;
    D_00427E80=0x3f800000;
    D_00427E84=count;
    D_00427E9C=count;
    g_audio_route_table_00427E8C=calloc_001248A0(0x40,count*16);
    D_00427E94=calloc_001248A0(0x40,count);
    D_00427E98=calloc_001248A0(0x40,count);
    D_00427E90=calloc_001248A0(0x40,count*4);
    i=0;
    route=g_audio_route_table_00427E8C;
    while(i<D_00427E84) {
        s32 rate=config[i].sample_rate/1000;
        s32 bytes=config[i].channels*25000;
        s32 padded=(blocks+1)*((rate*bytes)/44)+2048;
        s32 adjusted=(padded/2048)*2048+0x24;
        s32 channel_bytes=config[i].channels*0x40c0;
        size=channel_bytes+adjusted+0x40;
        D_00427E90[i]=calloc_001248A0(0x40,size);
        route->object=ADXT_Create(config[i].channels,D_00427E90[i],size);
        route->state=0;
        route->gain=0x3f800000;
        route->pending=0;
        D_00427E94[i]=i;
        D_00427E98[i]=1;
        i++;
        route++;
    }
}
