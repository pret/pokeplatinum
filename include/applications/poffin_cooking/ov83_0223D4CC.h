#ifndef POKEPLATINUM_OV83_0223D4CC_H
#define POKEPLATINUM_OV83_0223D4CC_H

#include "constants/heap.h"

#include "struct_defs/comm_cmd_table.h"

#include "applications/poffin_cooking/struct_ov83_0223D4CC_decl.h"

UnkStruct_ov83_0223D4CC *ov83_0223D4CC(const CommCmdTable *param0, int param1, void *param2, BOOL isInGroup, enum HeapID heapID);
BOOL ov83_0223D508(int cmd, const void *data, int size, UnkStruct_ov83_0223D4CC *param3);
void ov83_0223D558(UnkStruct_ov83_0223D4CC *param0);
int ov83_0223D570(UnkStruct_ov83_0223D4CC *param0);

#endif // POKEPLATINUM_OV83_0223D4CC_H
