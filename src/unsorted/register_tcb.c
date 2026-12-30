typedef unsigned int u32;
typedef struct tcb_record tcb_record;
struct tcb_record {
 char name[16];
 u32 match_mask, match_value;
 volatile u32 priority;
 void (*frame_callback)(tcb_record *);
 void (*retire_callback)(tcb_record *);
 tcb_record *previous, *next;
 u32 rest[5];
 char payload[1];
};
extern volatile u32 D_00427FD0, D_00427FD4, D_00427FDC, D_00427FE0;
extern tcb_record **D_00427FE8;
extern tcb_record *D_00436458[];
extern tcb_record D_00436470;
extern void *memset_00125858(void *, int, u32);
extern char *strncpy_00128990(char *, const char *, u32);
tcb_record *register_tcb(void (*frame_callback)(tcb_record *), void (*retire_callback)(tcb_record *), u32 priority, u32 match_mask, u32 match_value, const char *name)
{
 tcb_record *record;
 tcb_record *before;
 u32 *end;
 ++D_00427FD0;
 record = D_00427FE8[D_00427FD4];
 D_00427FD4 = (D_00427FD4 + 1) & (D_00427FE0 - 1);
 memset_00125858(record, 0, 16);
 strncpy_00128990(record->name, name, 15);
 end = (u32 *)((u32)record->payload + D_00427FDC);
 end[2] = 0;
 end[3] = 0;
 record->priority = priority;
 record->priority = priority;
 record->match_mask = match_mask;
 record->match_value = match_value;
 record->frame_callback = frame_callback == 0 ? 0 : frame_callback;
 record->retire_callback = retire_callback == 0 ? 0 : retire_callback;
 before = D_00436458[0];
 while (before != &D_00436470 && before->priority <= priority)
  before = before->next;
 ((tcb_record *volatile *)before)[9]->next = record;
 record->previous = ((tcb_record *volatile *)before)[9];
 before->previous = record;
 record->next = before;
 return record;
}
