#include "m2c_prelude.h"

u8 * func_001A71D0();
M2C_UNK func_0020C760();
M2C_UNK func_00246890();
M2C_UNK dispatch_registered_resource_format();
u8 * get_resource_header_entry();
s32 initialize_resource_descriptor();
M2C_UNK release_file_request();
s32 strncmp_001287D8();
extern M2C_UNK D_004222F0[];
extern u8 *D_00427A54;
extern u8 *D_00427A58;

void func_00246BC0(void)
{
  u8 *temp_s0;
  s32 var_s0;
  s32 var_s4;
  u8 *new_var3;
  s8 *new_var;
  temp_s0 = *((u8 **) (((s8 *) D_00427A58) + 0x3C8));
  if (temp_s0 != ((void *) 0))
  {
    *((u8 **) (((s8 *) D_00427A58) + 0x3C8)) = (u8 *) (*((u8 **) (((s8 *) temp_s0) + 0x40)));
    *((u8 **) (((s8 *) D_00427A58) + 0x3CC)) = (u8 *) (*((u8 **) (((s8 *) (*((u8 **) (((s8 *) temp_s0) + 0x40)))) + 0x50)));
    dispatch_registered_resource_format(*((u8 **) (((s8 *) D_00427A58) + 0x3CC)));
    *((u8 **) (temp_s0 + 0x40)) = (void *) 0;
    release_file_request(temp_s0, 0);
    new_var3 = *((u8 **) (((s8 *) D_00427A58) + 0x3CC));
    var_s0 = (*((s32 *) (new_var3 + 0x10)));
    var_s4 = 0;
    if (0 < var_s0)
    {
      var_s0 = 0;
      do
      {
        u8 *temp_s2 = func_001A71D0(new_var3, var_s4);
        u8 *temp_v0 = get_resource_header_entry(new_var3, var_s4);
        if ((*((s32 *) (temp_s2 + 8))) >= 0)
        {
          dispatch_registered_resource_format(temp_v0);
        }
        else
        {
          if (strncmp_001287D8(temp_v0, &(*D_004222F0), 4) == 0)
          {
            func_0020C760(temp_v0);
          }
        }
        *((u8 **) (((s8 *) (D_00427A58 + var_s0)) + 0x348)) = temp_v0;
        if ((*((s32 *) (temp_s2 + 8))) == 1)
        {
          *((s32 *) (new_var = ((s8 *) (D_00427A58 + var_s0)) + 0x388)) = initialize_resource_descriptor(*((s32 *) (((s8 *) (D_00427A58 + var_s0)) + 0x348)), 0);
        }
        var_s4 += 1;
        var_s0 += 4;
      }
      while (var_s4 < (*((s32 *) (new_var3 + 0x10))));
    }
    ;
  }
  var_s0 = 0;
  if (0 < (*((s16 *) (((s8 *) D_00427A54) + 0x102))))
  {
    do
    {
      func_00246890(var_s0);
      var_s0 += 1;
    }
    while (var_s0 < (*((s16 *) (((s8 *) D_00427A54) + 0x102))));
  }
  var_s0 = 0;
}
