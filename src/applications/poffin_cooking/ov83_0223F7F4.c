#include "applications/poffin_cooking/ov83_0223F7F4.h"

#include <nitro.h>
#include <string.h>

#include "constants/flavor.h"

#include "applications/poffin_cooking/struct_ov83_0223DB4C_sub1.h"
#include "applications/poffin_cooking/struct_ov83_0223F820.h"
#include "applications/poffin_cooking/struct_ov83_0223F88C.h"
#include "applications/poffin_cooking/struct_ov83_0223F8AC.h"
#include "applications/poffin_cooking/struct_ov83_0223FAAC.h"
#include "applications/poffin_cooking/struct_ov83_0223FBA4.h"
#include "applications/poffin_cooking/struct_ov83_0223FC58.h"
#include "applications/poffin_cooking/struct_ov83_0223FCE8.h"
#include "applications/poffin_cooking/struct_ov83_0223FDB0.h"
#include "applications/poffin_cooking/struct_ov83_0223FDB0_sub1.h"
#include "applications/poffin_cooking/struct_ov83_0223FE50.h"
#include "applications/poffin_cooking/struct_poffin_cooking_totals.h"

#include "berry_data.h"
#include "heap.h"
#include "int_distance.h"
#include "math_util.h"
#include "poffin.h"
#include "system.h"

s32 ov83_0223F7F4(int param0, int param1, int param2, int param3, int param4, int param5)
{
    int v0;
    int v1;
    s32 v2;
    s32 v3;

    param0 -= param4;
    param1 -= param5;
    param2 -= param4;
    param3 -= param5;

    v3 = ApproximateArcLength(param2, param3, param0, param1, 0);
    v3 = ((v3) * 160);

    return v3;
}

void ov83_0223F820(UnkStruct_ov83_0223F820 *param0)
{
    memset(param0, 0, sizeof(UnkStruct_ov83_0223F820));

    param0->unk_00 = 128;
    param0->unk_04 = 96;
    param0->unk_08 = 128;
    param0->unk_0C = 96;
}

void ov83_0223F83C(UnkStruct_ov83_0223F820 *param0)
{
    s32 v0;

    if (gSystem.touchHeld) {
        param0->unk_00 = gSystem.touchX;
        param0->unk_04 = gSystem.touchY;

        if (param0->unk_14 == 0) {
            param0->unk_08 = param0->unk_00;
            param0->unk_0C = param0->unk_04;
        }
    }

    param0->unk_10 = ov83_0223F7F4(param0->unk_00, param0->unk_04, param0->unk_08, param0->unk_0C, 128, 96);
    param0->unk_08 = param0->unk_00;
    param0->unk_0C = param0->unk_04;
    param0->unk_14 = gSystem.touchHeld;
}

void ov83_0223F88C(UnkStruct_ov83_0223F88C *param0, UnkStruct_ov83_0223F820 *param1)
{
    param0->unk_00 = param1->unk_00;
    param0->unk_01 = param1->unk_04;

    if (param1->unk_10 < 0) {
        param0->unk_02 = (-param1->unk_10);
        param0->unk_04 = 1;
    } else {
        param0->unk_02 = param1->unk_10;
        param0->unk_04 = 0;
    }
}

static const u8 Unk_ov83_02240590[3] = {
    8,
    7,
    7,
};

static const u16 Unk_ov83_0224059C[3] = {
    64,
    72,
    80,
};

static u32 ov83_0223F8AC(UnkStruct_ov83_0223F8AC *param0, int param1, int param2)
{
    fx32 v0;
    u32 v1;
    u32 v2;
    u32 v3 = CalcDistance2D(
        param1, param2, 128, 96);

    if (param0->unk_0C >= 0) {
        v1 = param0->unk_0C;
    } else {
        v1 = -param0->unk_0C;
    }

    v0 = ov83_0223FB68(v1, param0->unk_00);
    v2 = FX_Mul(v0, 64 * FX32_ONE) >> FX32_SHIFT;
    v2 += 8;

    if (v3 < 16) {
        return 1;
    } else if (v3 > v2) {
        return 2;
    }

    return 0;
}

u16 ov83_0223F900(UnkStruct_ov83_0223F8AC *param0, const UnkStruct_ov83_0223FE50 *param1, u32 playerCount, u32 param3)
{
    int i;
    s32 v1;
    s32 v2;
    int v3;
    fx32 v4;
    s32 v5;
    u16 v6;
    u32 v7;

    param0->unk_10 = 1;
    v1 = 0;

    for (i = 0; i < playerCount; i++) {
        v3 = param1->netIDs[i];
        v7 = ov83_0223F8AC(param0, param1->unk_90[v3].unk_00.unk_00, param1->unk_90[v3].unk_00.unk_01);

        switch (v7) {
        case 0:
            v6 = param1->unk_90[v3].unk_00.unk_02;
            break;
        case 1:
            v6 = param1->unk_90[v3].unk_00.unk_02 / 2;
            param0->unk_10 = 0;
            break;
        case 2:
            v6 = 0;
            param0->unk_10 = 0;
            break;
        }

        if (param1->unk_90[v3].unk_00.unk_04 == 0) {
            v1 += v6;
        } else {
            v1 -= v6;
        }
    }

    v2 = playerCount;
    v1 = v1 / v2;
    v4 = FX_Div(Unk_ov83_02240590[param0->unk_00] * FX32_ONE, 204 * FX32_ONE);
    v1 = FX_Mul(v1 * FX32_ONE, v4) >> FX32_SHIFT;

    param0->unk_0C += v1;

    if (param0->unk_0C > 0) {
        param0->unk_0C -= Unk_ov83_0224059C[param0->unk_00];

        if (param0->unk_0C < 0) {
            param0->unk_0C = 0;
        }
    } else if (param0->unk_0C < 0) {
        param0->unk_0C += Unk_ov83_0224059C[param0->unk_00];

        if (param0->unk_0C > 0) {
            param0->unk_0C = 0;
        }
    }

    if (param0->unk_0C > 3640) {
        param0->unk_0C = 3640;
    } else if (param0->unk_0C < -3640) {
        param0->unk_0C = -3640;
    }

    v5 = param0->unk_08;
    param0->unk_08 += CalcRadialAngle(68, ((param0->unk_0C) / 160));

    if (((param3 == 0) && (param0->unk_0C >= 0)) || ((param3 == 1) && (param0->unk_0C < 0))) {
        if (param3 == 0) {
            if ((v5 & 0xffff) > (param0->unk_08 & 0xffff)) {
                param0->unk_04++;
            }
        } else {
            if ((v5 & 0xffff) < (param0->unk_08 & 0xffff)) {
                param0->unk_04++;
            }
        }
    }

    return param0->unk_08 & 0xffff;
}

u16 ov83_0223FA84(const UnkStruct_ov83_0223F8AC *param0)
{
    return param0->unk_08 & 0xffff;
}

u32 ov83_0223FA8C(const UnkStruct_ov83_0223F8AC *param0)
{
    return param0->unk_04;
}

void ov83_0223FA90(UnkStruct_ov83_0223F8AC *param0, int param1)
{
    GF_ASSERT(param1 < 3);
    param0->unk_00 = param1;
    param0->unk_04 = 0;
}

s32 ov83_0223FAA8(const UnkStruct_ov83_0223F8AC *param0)
{
    return param0->unk_0C;
}

void ov83_0223FAAC(UnkStruct_ov83_0223FAAC *param0, s32 param1, int param2)
{
    param0->unk_18 = 0;
    param0->unk_10 = 0;

    if (ov83_0223FB30(param1, param2)) {
        param0->unk_0C++;

        if (param0->unk_0C >= 30) {
            if (param0->overflowCount < 9999) {
                param0->overflowCount++;
            }

            param0->unk_18 = 1;
            param0->unk_0C = 0;
        }

        param0->unk_14 = 0;
    } else if (ov83_0223FB50(param1, param2)) {
        param0->unk_08++;

        if (param0->unk_08 >= (30 * 3)) {
            param0->unk_08 = 0;

            if (param0->unk_14 == 0) {
                param0->unk_10 = 2;
                param0->unk_14 = 1;
            } else {
                param0->unk_10 = 1;

                if (param0->burnedCount < 9999) {
                    param0->burnedCount++;
                }
            }
        }
    } else {
        param0->unk_14 = 0;
    }
}

BOOL ov83_0223FB30(s32 param0, int param1)
{
    int v0 = MATH_IAbs(param0);

    if (param1 == 2) {
        return 0;
    }

    if (v0 >= 3640) {
        return 1;
    }

    return 0;
}

BOOL ov83_0223FB50(s32 param0, int param1)
{
    int v0 = MATH_IAbs(param0);

    if (v0 <= 910) {
        return 1;
    }

    return 0;
}

fx32 ov83_0223FB68(u16 param0, int param1)
{
    fx32 v0;
    fx32 v1;
    s32 v2 = param0 - 910;

    if (v2 < 0) {
        v2 = 0;
    }

    v0 = FX_Mul((FX32_CONST(0.25f)), v2 * FX32_ONE);
    v1 = FX_Div(v0, (3640 - 910) * FX32_ONE);

    return v1 + FX32_ONE;
}

void ov83_0223FBA4(UnkStruct_ov83_0223FBA4 *param0)
{
    memset(param0, 0, sizeof(UnkStruct_ov83_0223FBA4));
    param0->unk_08 = 2;
    param0->unk_04 = -1;
}

void ov83_0223FBBC(UnkStruct_ov83_0223FBA4 *param0, int param1, s32 param2, BOOL param3)
{
    int v0;
    u32 v1;
    u32 v2;
    static u8 v3[3] = {
        { 30 * 5 },
        { 30 * 4 },
        { 30 * 3 },
    };

    param0->unk_0C = 0;

    if ((ov83_0223FC3C(param0, param2) == 1) || (param3 == 1)) {
        return;
    }

    if (param0->unk_04 < 0) {
        v1 = MTRNG_Next();
        v2 = (v1 % 5);

        if (v2 <= param0->unk_08) {
            v0 = 1;
            param0->unk_0C = 1;
        } else {
            v0 = 0;
            param0->unk_0C = 1;
        }

        if (v0 == param0->unk_00) {
            if (param0->unk_00 == 1) {
                if ((param0->unk_08 - 1) >= 0) {
                    param0->unk_08--;
                }
            } else {
                if ((param0->unk_08 + 1) < 5) {
                    param0->unk_08++;
                }
            }
        } else {
            param0->unk_00 = v0;
            param0->unk_08 = 2;
        }

        param0->unk_04 = v3[param1] + (v1 % (2 * 30));
    }

    param0->unk_04--;
}

BOOL ov83_0223FC3C(const UnkStruct_ov83_0223FBA4 *param0, s32 param1)
{
    if (((param1 < 0) && (param0->unk_00 == 0)) || ((param1 > 0) && (param0->unk_00 == 1))) {
        return 1;
    }

    return 0;
}

BOOL ov83_0223FC58(UnkStruct_ov83_0223FC58 *param0, UnkStruct_ov83_0223F8AC *param1)
{
    static const u8 v0[3] = {
        16, 16, 16
    };
    int v1 = 31;
    int v2 = 31;
    int v3 = ov83_0223FA8C(param1);
    int v4;
    int v5;

    if (param0->unk_08 >= 3) {
        return 1;
    }

    if ((param0->unk_00 == (20 * 30)) || (v3 >= v0[param0->unk_08])) {
        param0->unk_08++;
        param0->unk_00 = 0;

        v3 = 0;

        if (param0->unk_08 >= 3) {
            return 1;
        }

        ov83_0223FA90(param1, param0->unk_08);
    }

    v4 = ((20 * 30) - param0->unk_00);

    if (v4 <= (2 * 30)) {
        v1 = 31 * v4;
        v1 = v1 / (2 * 30);
    }

    v5 = (v0[param0->unk_08] - v3);

    if (v5 <= 5) {
        v2 = 31 * v5;
        v2 = v2 / 5;
    }

    if (v1 < v2) {
        param0->unk_04 = v1;
    } else {
        param0->unk_04 = v2;
    }

    param0->unk_00++;

    return 0;
}

void ov83_0223FCE8(UnkStruct_ov83_0223FDB0_sub1 *param0, const UnkStruct_ov83_0223FE50 *param1, int param2, s32 param3, int param4, BOOL param5, BOOL param6)
{
    u32 v0;
    const UnkStruct_ov83_0223FCE8 *v1 = &param1->unk_90[0].unk_08;
    const UnkStruct_ov83_0223F88C *v2;
    int v3;
    int v4;

    param0->unk_0C = 0;

    if ((ov83_0223FB50(param3, param4) == 1) || (ov83_0223FB30(param3, param4) == 1) || (param5 == 0)) {
        param0->unk_04 = 0;
        param0->unk_08 = 0;
        return;
    }

    if (param2 <= 1) {
        param0->unk_04 = 0;
        param0->unk_08 = 0;
        return;
    }

    if (param6 == 1) {
        return;
    }

    for (v3 = 0; v3 < param2; v3++) {
        v4 = param1->netIDs[v3];
        v2 = &param1->unk_90[v4].unk_00;

        if (v2->unk_02 <= 600) {
            return;
        }
    }

    for (v3 = 1; v3 < param2; v3++) {
        v4 = param1->netIDs[v3];
        v0 = CalcDistance2D(v1->unk_00[0], v1->unk_04[0], v1->unk_00[v4], v1->unk_04[v4]);

        if (v0 > 32) {
            param0->unk_04 = 0;
            param0->unk_08 = 0;
            return;
        }
    }

    if (param0->unk_04 < 4) {
        param0->unk_04++;
    } else {
        if ((param0->sparkleCount % 1) == 0) {
            param0->unk_0C = 1;
        }

        param0->sparkleCount++;
        param0->unk_08 = 1;
    }
}

void ov83_0223FDB0(UnkStruct_ov83_0223FDB0 *param0)
{
    memset(param0, 0, sizeof(UnkStruct_ov83_0223FDB0));
    ov83_0223FBA4(&param0->unk_0C);
    param0->unk_4C.unk_04 = 31;
    ov83_0223FBBC(&param0->unk_0C, 0, 0, 0);
}

BOOL ov83_0223FDD8(UnkStruct_ov83_0223FDB0 *param0, const UnkStruct_ov83_0223FE50 *param1, u32 playerCount)
{
    s32 v0;
    BOOL v1 = ov83_0223FC58(&param0->unk_4C, &param0->unk_1C);

    if (v1 == 1) {
        return 1;
    }

    ov83_0223F900(&param0->unk_1C, param1, playerCount, param0->unk_0C.unk_00);

    v0 = ov83_0223FAA8(&param0->unk_1C);

    ov83_0223FAAC(&param0->unk_30, v0, param0->unk_4C.unk_08);
    ov83_0223FCE8(&param0->unk_58, param1, playerCount, v0, param0->unk_4C.unk_08, param0->unk_1C.unk_10, ov83_0223FC3C(&param0->unk_0C, v0));
    ov83_0223FBBC(&param0->unk_0C, param0->unk_4C.unk_08, v0, param0->unk_58.unk_08);

    return 0;
}

void ov83_0223FE50(UnkStruct_ov83_0223FDB0 *param0, UnkStruct_ov83_0223FE50 *param1, int playerCountUnused)
{
    int v0;
    UnkStruct_ov83_0223FCE8 *v1 = &param1->unk_04.unk_08;
    s32 v2;

    for (v0 = 0; v0 < 4; v0++) {
        v1->unk_00[v0] = param1->unk_90[v0].unk_00.unk_00;
        v1->unk_04[v0] = param1->unk_90[v0].unk_00.unk_01;
    }

    v2 = ov83_0223FAA8(&param0->unk_1C);

    if (v2 >= 0) {
        v1->unk_0A = v2 & 0xffff;
        v1->unk_0C = 0;
    } else {
        v1->unk_0A = (-v2) & 0xffff;
        v1->unk_0C = 1;
    }

    v1->unk_08 = ov83_0223FA84(&param0->unk_1C);
    v1->unk_12 = param0->unk_30.unk_10;
    v1->unk_13 = param0->unk_30.unk_18;
    v1->unk_11 = param0->unk_0C.unk_00;
    v1->unk_0E = param0->unk_0C.unk_0C;

    if (param0->unk_4C.unk_08 < 3) {
        v1->unk_0D = param0->unk_4C.unk_08;
    } else {
        v1->unk_0D = 2;
    }

    v1->unk_10 = param0->unk_4C.unk_04;
    v1->unk_0F = param0->unk_58.unk_0C;
}

void ov83_0223FEC0(UnkStruct_ov83_0223FDB0 *param0, UnkStruct_ov83_0223FE50 *param1, int playerCountUnused)
{
    int v0;
    UnkStruct_ov83_0223FCE8 *v1 = &param1->unk_04.unk_08;
    s32 v2;

    for (v0 = 0; v0 < 4; v0++) {
        v1->unk_00[v0] = param1->unk_90[v0].unk_00.unk_00;
        v1->unk_04[v0] = param1->unk_90[v0].unk_00.unk_01;
    }

    v2 = ov83_0223FAA8(&param0->unk_1C);

    if (v2 >= 0) {
        v1->unk_0A = v2 & 0xffff;
        v1->unk_0C = 0;
    } else {
        v1->unk_0A = (-v2) & 0xffff;
        v1->unk_0C = 1;
    }

    v1->unk_08 = ov83_0223FA84(&param0->unk_1C);

    if (param0->unk_30.unk_10 != 0) {
        v1->unk_12 = param0->unk_30.unk_10;
    }

    if (v1->unk_13 == 0) {
        v1->unk_13 = param0->unk_30.unk_18;
    }

    if (param0->unk_0C.unk_0C == 1) {
        v1->unk_11 = param0->unk_0C.unk_00;
        v1->unk_0E = param0->unk_0C.unk_0C;
    }

    if (param0->unk_4C.unk_08 < 3) {
        v1->unk_0D = param0->unk_4C.unk_08;
    } else {
        v1->unk_0D = 2;
    }

    v1->unk_10 = param0->unk_4C.unk_04;

    if (v1->unk_0F == 0) {
        v1->unk_0F = param0->unk_58.unk_0C;
    }
}

void ov83_0223FF44(UnkStruct_ov83_0223FDB0 *param0, UnkStruct_ov83_0223FCE8 *param1, int playerCountUnused)
{
    int v0;
    s32 v1;

    for (v0 = 0; v0 < 4; v0++) {
        param1->unk_00[v0] = 128;
        param1->unk_04[v0] = 96;
    }

    v1 = ov83_0223FAA8(&param0->unk_1C);

    if (v1 >= 0) {
        param1->unk_0A = v1 & 0xffff;
        param1->unk_0C = 0;
    } else {
        param1->unk_0A = (-v1) & 0xffff;
        param1->unk_0C = 1;
    }

    param1->unk_08 = ov83_0223FA84(&param0->unk_1C);
    param1->unk_12 = param0->unk_30.unk_10;
    param1->unk_13 = param0->unk_30.unk_18;
    param1->unk_11 = param0->unk_0C.unk_00;
    param1->unk_0E = param0->unk_0C.unk_0C;
    param1->unk_0D = param0->unk_4C.unk_08;
    param1->unk_10 = param0->unk_4C.unk_04;
    param1->unk_0F = param0->unk_58.unk_0C;
}

void ov83_0223FFA0(UnkStruct_ov83_0223FDB0 *param0)
{
    param0->timeCooking++;
}

static const u8 sSparkleMultipliers[POFFIN_COOKING_MAX_PLAYERS] = {
    0,
    1,
    5,
    10,
};

static int GetSparkleBonus(u32 sparkleCount, u32 playerCount)
{
    int reduction = ((sparkleCount / 6) * sSparkleMultipliers[playerCount - 1]) / 10;

    if (reduction > 9999) {
        reduction = 9999;
    }

    return reduction;
}

void ov83_0223FFD4(UnkStruct_ov83_0223FDB0 *param0, Poffin *poffin, const UnkStruct_ov83_0223FE50 *param2, u32 playerCount, u32 heapID)
{
    BerryData *berryData;
    int i, j;
    const UnkStruct_ov83_0223DB4C_sub1 *berries = param2->unk_34.unk_00;
    s32 flavorSums[FLAVOR_MAX] = { 0, 0, 0, 0, 0 };
    s32 smoothnessSum = 0;
    s32 flavorCalc[FLAVOR_MAX];
    s32 finalSmoothness;
    int berryCopies;
    int maxBerryCopies;
    BOOL isFoul;
    int weakener;
    int sparkleBonus;
    int negativeCount;
    int tmp1;
    int tmp2;
    u8 finalFlavors[FLAVOR_MAX];
    int v17, v18;

    maxBerryCopies = 0;

    for (i = 0; i < playerCount; i++) {
        v17 = param2->netIDs[i];
        berryData = BerryData_LoadDataByItemID(berries[v17].item, heapID);

        berryCopies = 0;

        for (j = 0; j < playerCount; j++) {
            v18 = param2->netIDs[j];

            if (berries[v17].item == berries[v18].item) {
                berryCopies++;
            }
        }

        if (berryCopies > maxBerryCopies) {
            maxBerryCopies = berryCopies;
        }

        for (j = 0; j < FLAVOR_MAX; j++) {
            flavorSums[j] += BerryData_GetAttribute(berryData, BERRYATTR_SPICINESS + j);
        }

        smoothnessSum += BerryData_GetAttribute(berryData, BERRYATTR_SMOOTHNESS);

        Heap_Free(berryData);
    }

    if ((maxBerryCopies >= 2) && (playerCount > 1)) {
        isFoul = TRUE;
    } else {
        isFoul = FALSE;
    }

    finalSmoothness = (smoothnessSum / playerCount) - playerCount;
    negativeCount = 0;

    // For each Berry flavor total, subtract the Berry flavor total of that flavor's weakening flavor.
    for (i = 0; i < FLAVOR_MAX; i++) {
        weakener = (i + 1) % FLAVOR_MAX;
        flavorCalc[i] = flavorSums[i] - flavorSums[weakener];

        if (flavorCalc[i] < 0) {
            negativeCount++;
        }
    }

    // Subtract 1 from each flavor for every flavor that is negative.
    for (i = 0; i < FLAVOR_MAX; i++) {
        flavorCalc[i] -= negativeCount;
    }

    if (negativeCount >= 4) {
        isFoul = TRUE;
    }

    // Round up
    tmp1 = (((20 * 30) * 3) * 1000) / param0->timeCooking;
    if ((tmp1 % 10) >= 5) {
        tmp1 += 10;
    }
    tmp1 /= 10;

    for (i = 0; i < FLAVOR_MAX; i++) {
        tmp2 = flavorCalc[i] * tmp1;

        if ((tmp2 % 100) >= 50) {
            tmp2 += 100;
        }

        tmp2 = tmp2 / 100;
        flavorCalc[i] = tmp2 - (param0->unk_30.burnedCount + param0->unk_30.overflowCount);

        if (flavorCalc[i] < 0) {
            flavorCalc[i] = 0;
        }
    }

    if (playerCount > 1) {
        sparkleBonus = GetSparkleBonus(param0->unk_58.sparkleCount, playerCount);

        if (sparkleBonus > 10) {
            sparkleBonus = 10;
        }

        finalSmoothness -= sparkleBonus;
    }

    if (finalSmoothness < 15) {
        finalSmoothness = 15;
    }

    for (i = 0; i < FLAVOR_MAX; i++) {
        finalFlavors[i] = flavorCalc[i];
    }

    param0->type = Poffin_MakePoffin(poffin, finalFlavors, finalSmoothness, isFoul);
    param0->level = Poffin_CalcLevel(poffin);
}

void ov83_022401AC(UnkStruct_ov83_0223FDB0 *param0, UnkStruct_ov83_0223FE50 *param1, int playerCount)
{
    PoffinCookingTotals *v0 = &param1->unk_20;
    int timeCooking;

    v0->overflowCount = param0->unk_30.overflowCount;
    v0->burnedCount = param0->unk_30.burnedCount;
    v0->sparkleBonus = GetSparkleBonus(param0->unk_58.sparkleCount, playerCount);
    v0->type = param0->type;
    v0->level = param0->level;

    timeCooking = param0->timeCooking;
    v0->minutes = timeCooking / (60 * 30);
    timeCooking -= v0->minutes * (60 * 30);
    v0->seconds = timeCooking / 30;
    timeCooking -= v0->seconds * 30;
    v0->centiseconds = (100 * timeCooking) / 30;
}
