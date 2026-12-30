#include "m2c_prelude.h"
typedef struct RenderSearchNode {
  u8 *resource;
  u8 reserved[8];
  s32 type;
  u8 unused[0x18];
  struct RenderSearchNode *next;
  struct RenderSearchNode *child;
} RenderSearchNode;

RenderSearchNode *func_0025E760(RenderSearchNode *node, s32 id)
{
  RenderSearchNode *result = 0;
  u8 *entry = 0;
  s32 type = node->type;
  if (type == 1)
    entry = node->resource;
  else if (type == 2)
    entry = *(u8 **)(node->resource + 0x10);
  if (entry && *(s32 *)(entry + 0x14) == id)
    return node;
  if (node->child) {
    result = func_0025E760(node->child, id);
    if (result)
      return result;
  }
  if (node->next)
    result = func_0025E760(node->next, id);
  return result;
}
