#include "m2c_prelude.h"

u8 * func_001A71D0();
M2C_UNK func_0020C760();
M2C_UNK func_002492D0();
M2C_UNK dispatch_registered_resource_format();
u8 * get_resource_header_entry();
s32 initialize_resource_descriptor();
M2C_UNK release_file_request();
s32 strncmp_001287D8();
extern M2C_UNK D_00422348[];
extern u8 *D_00427A5C;

void func_00249630(void)
{
  u8 *req;
  s32 i;
  u8 *list;
  u8 *info;
  u8 *hdr;
  req = *((u8 **) (D_00427A5C + 0x99C));
  if (req != 0)
  {
    *((u8 **) (D_00427A5C + 0x99C)) = *((u8 **) (req + 0x40));
    *((u8 **) (D_00427A5C + 0x9A0)) = *((u8 **) ((*((u8 **) (req + 0x40))) + 0x50));
    dispatch_registered_resource_format(*((u8 **) (D_00427A5C + 0x9A0)));
    *((u8 **) (req + 0x40)) = 0;
    release_file_request(req, 0);
    list = *((u8 **) (D_00427A5C + 0x9A0));
    for (i = 0; i < *(s32 *) (list + 0x10); i++)
    {
      info = func_001A71D0(list, i);
      hdr = get_resource_header_entry(list, i);
      if ((*((s32 *) (info + 8))) >= 0)
      {
        dispatch_registered_resource_format(hdr);
      }
      else
      {
        if (strncmp_001287D8(hdr, D_00422348, 4) == 0)
        {
          func_0020C760(hdr);
        }
      }
      *(u8 **) (D_00427A5C + i * 4 + 0x91C) = hdr;
      if ((*((s32 *) (info + 8))) == 1)
      {
        *(s32 *) (D_00427A5C + i * 4 + 0x95C) = initialize_resource_descriptor(*(u8 **) (D_00427A5C + i * 4 + 0x91C), 0);
      }
    }

  }
  for (i = 0; i < 2; i++)
  {
    func_002492D0(i, 0);
    func_002492D0(i, 1);
  }

}



#if 0
extern void unused_old(void);

#endif
