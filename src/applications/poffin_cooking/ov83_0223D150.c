#include "applications/poffin_cooking/ov83_0223D150.h"

#include <nitro.h>
#include <string.h>

#include "applications/poffin_cooking/application.h"
#include "applications/poffin_cooking/ov83_0223D144.h"
#include "applications/poffin_cooking/ov83_0223D4CC.h"
#include "applications/poffin_cooking/ov83_0223F7F4.h"
#include "applications/poffin_cooking/struct_ov83_0223B784.h"
#include "applications/poffin_cooking/struct_ov83_0223D2E8.h"
#include "applications/poffin_cooking/struct_ov83_0223DB4C.h"
#include "applications/poffin_cooking/struct_ov83_0223DB4C_sub1.h"
#include "applications/poffin_cooking/struct_ov83_0223F88C.h"
#include "applications/poffin_cooking/struct_ov83_0223FCE8.h"
#include "applications/poffin_cooking/struct_ov83_022401AC.h"

#include "communication_information.h"
#include "communication_system.h"
#include "trainer_info.h"

void ov83_0223D150(PoffinCooking *cooking, TrainerInfo *playerTrainerInfo)
{
    int v0;
    int i;

    if (cooking->isInGroup == TRUE) {
        cooking->playerCount = CommSys_ConnectedCount();
    } else {
        cooking->playerCount = 1;
    }

    cooking->unk_148C = ov83_0223D4CC(PoffinCooking_GetCommHandlers(), PoffinCooking_GetCommHandlersSize(), cooking, cooking->isInGroup, cooking->heapID);
    memset(cooking->unk_1494.netIDs, 4, sizeof(u8) * 4);

    if (cooking->isInGroup == TRUE) {
        v0 = 0;

        for (i = 0; i < POFFIN_COOKING_MAX_PLAYERS; i++) {
            cooking->unk_1494.trainerInfo[i] = CommInfo_TrainerInfo(i);

            if (cooking->unk_1494.trainerInfo[i] != NULL) {
                cooking->unk_1494.netIDs[v0] = i;
                v0++;
            }
        }
    } else {
        cooking->unk_1494.netIDs[0] = 0;
        cooking->unk_1494.trainerInfo[0] = playerTrainerInfo;
    }
}

void ov83_0223D1EC(PoffinCooking *cooking)
{
    ov83_0223D558(cooking->unk_148C);
    cooking->unk_148C = NULL;
}

void ov83_0223D204(int param0, int param1, void *param2, void *param3)
{
    PoffinCooking *v0 = param3;
    ov83_0223B774(v0, 3);
}

void ov83_0223D210(int param0, int param1, void *param2, void *param3)
{
    PoffinCooking *v0 = param3;
    ov83_0223B77C(v0, 8);
}

void ov83_0223D21C(int param0, int param1, void *param2, void *param3)
{
    PoffinCooking *v0 = param3;

    memcpy(&v0->unk_1494.unk_6C, param2, param1);
    v0->unk_1494.unk_90[0].unk_08 = v0->unk_1494.unk_6C.unk_10;
    ov83_0223B774(v0, 5);
}

void ov83_0223D258(int param0, int param1, void *param2, void *param3)
{
    PoffinCooking *v0 = param3;
    int v1;
    int v2;

    if (ov83_0223D570(v0->unk_148C) == 0) {
        memcpy(&v0->unk_1494.unk_114[param0], param2, param1);
        v0->unk_1494.unk_124[param0] = 1;
        v0->unk_1494.unk_34.unk_00[param0] = v0->unk_1494.unk_114[param0];
        v2 = 0;

        for (v1 = 0; v1 < 4; v1++) {
            if (v0->unk_1494.unk_124[v1] == 1) {
                v2++;
            }
        }

        if (v2 >= v0->playerCount) {
            ov83_0223FF44(&v0->unk_34C, &v0->unk_1494.unk_34.unk_10, v0->playerCount);
            ov83_0223D508(24, &v0->unk_1494.unk_34, ov83_0223D4B4(), v0->unk_148C);
        }
    }
}

void ov83_0223D2E8(int param0, int param1, void *param2, void *param3)
{
    PoffinCooking *v0 = param3;
    UnkStruct_ov83_0223D2E8 *v1;
    UnkStruct_ov83_0223FCE8 *v2;
    BOOL v3;
    u8 v4;

    v1 = param2;
    v2 = &v1->unk_08;

    if ((v0->unk_1494.unk_90[param0].unk_08.unk_0E == 1) && (v2->unk_0E == 0) && (param0 == 0)) {
        v3 = 1;
        v4 = v0->unk_1494.unk_90[param0].unk_08.unk_0C;
    } else {
        v3 = 0;
    }

    memcpy(&v0->unk_1494.unk_90[param0], param2, param1);

    if (v3 == 1) {
        v0->unk_1494.unk_90[param0].unk_08.unk_0E = v3;
        v0->unk_1494.unk_90[param0].unk_08.unk_0C = v4;
    }

    v0->unk_1666++;
}

void ov83_0223D354(int param0, int param1, void *param2, void *param3)
{
    PoffinCooking *v0 = param3;
    UnkStruct_ov83_0223FCE8 *v1;
    BOOL v2;
    u8 v3;

    v1 = param2;

    if ((v0->unk_1494.unk_90[param0].unk_08.unk_0E == 1) && (v1->unk_0E == 0)) {
        v2 = 1;
        v3 = v0->unk_1494.unk_90[param0].unk_08.unk_0C;
    } else {
        v2 = 0;
    }

    memcpy(&v0->unk_1494.unk_90[param0].unk_08, param2, param1);

    if (v2 == 1) {
        v0->unk_1494.unk_90[param0].unk_08.unk_0E = v2;
        v0->unk_1494.unk_90[param0].unk_08.unk_0C = v3;
    }
}

void ov83_0223D3A8(int param0, int param1, void *param2, void *param3)
{
    PoffinCooking *v0 = param3;

    memcpy(&v0->unk_1494.unk_90[param0].unk_00, param2, param1);
    v0->unk_165C[param0]++;
}

void ov83_0223D3D8(int param0, int param1, void *param2, void *param3)
{
    PoffinCooking *v0 = param3;

    memcpy(&v0->unk_1494.unk_58, param2, param1);
    ov83_0223B774(v0, 10);
}

void ov83_0223D3F8(int param0, int param1, void *param2, void *param3)
{
    PoffinCooking *v0 = param3;
    memcpy(v0->unk_1494.resultPoffin, param2, param1);
}

void ov83_0223D410(int param0, int param1, void *param2, void *param3)
{
    PoffinCooking *v0 = param3;

    memcpy(&v0->unk_1494.unk_145, param2, param1);
    ov83_0223B774(v0, 12);
}

void ov83_0223D430(int param0, int param1, void *param2, void *param3)
{
    PoffinCooking *v0 = param3;
    int v1;
    int v2;
    u8 v3;

    if (ov83_0223D570(v0->unk_148C) == 0) {
        memcpy(&v0->unk_1494.unk_128[param0], param2, param1);
        v0->unk_1494.unk_12C[param0] = 1;

        v2 = 0;
        v3 = 1;

        for (v1 = 0; v1 < 4; v1++) {
            if (v0->unk_1494.unk_12C[v1] == 1) {
                v3 &= v0->unk_1494.unk_128[v1];
                v2++;
            }
        }

        if (v2 >= v0->playerCount) {
            ov83_0223D508(29, &v3, ov83_0223D4B0(), v0->unk_148C);
        }
    }
}

int ov83_0223D4AC(void)
{
    return 0;
}

int ov83_0223D4B0(void)
{
    return 1;
}

int ov83_0223D4B4(void)
{
    return sizeof(UnkStruct_ov83_0223DB4C);
}

int ov83_0223D4B8(void)
{
    return sizeof(UnkStruct_ov83_0223DB4C_sub1);
}

int ov83_0223D4BC(void)
{
    return sizeof(UnkStruct_ov83_0223D2E8);
}

int PoffinCookingTotals_Size(void)
{
    return sizeof(PoffinCookingTotals);
}

int ov83_0223D4C4(void)
{
    return sizeof(UnkStruct_ov83_0223FCE8);
}

int ov83_0223D4C8(void)
{
    return sizeof(UnkStruct_ov83_0223F88C);
}
