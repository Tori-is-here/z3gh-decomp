#include "m2c_prelude.h"

typedef struct Node {
  struct Node *next;
  s32 pad;
  s32 flags;
} Node;

void func_0020BA90(Node *n);
extern Node *D_0051DF00[];
extern Node D_0051DF40;

void func_0020B990(s32 arg0, s32 arg1)
{
  Node *n;
  s32 hi;
  s32 lo;

  hi = arg0 & 0xFFFF0000;
  lo = arg0 & 0xFFFF;
  if (hi == 0)
  {
    hi = 0xFFFF0000;
  }
  switch (arg1)
  {
    case 0:
      for (n = D_0051DF00[0]; n != &D_0051DF40; n = n->next)
      {
        if ((n->flags & hi) && (n->flags & lo))
        {
          func_0020BA90(n);
        }
      }
      break;
    case 1:
      for (n = D_0051DF00[0]; n != &D_0051DF40; n = n->next)
      {
        if ((n->flags & hi) && (lo == (lo & n->flags)))
        {
          func_0020BA90(n);
        }
      }
      break;
  }
}
