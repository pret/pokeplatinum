#include "unk_0203266C.h"

#include <nitro.h>
#include <string.h>

#include "constants/communication/comm_type.h"

u16 CommLocal_MaxMachines(u16 commType)
{
    u8 maxMachineCounts[COMM_TYPE_COUNT] = {
        [COMM_TYPE_TRADE] = 1,
        [COMM_TYPE_SINGLE_BATTLE] = 1,
        [COMM_TYPE_DOUBLE_BATTLE] = 1,
        [COMM_TYPE_MIX_BATTLE] = 1,
        [COMM_TYPE_MULTI_BATTLE_1] = 3,
        [COMM_TYPE_MULTI_BATTLE_2] = 3,
        [COMM_TYPE_POFFIN_MAKING] = 3,
        [COMM_TYPE_MIX_RECORDS] = 4,
        [COMM_TYPE_CONTEST] = 3,
        [COMM_TYPE_UNION] = 4,
        [COMM_TYPE_UNDERGROUND] = 7,
        [COMM_TYPE_11] = 3,
        [COMM_TYPE_12] = 7,
        [COMM_TYPE_DRAW] = 4,
        [COMM_TYPE_POKETCH] = 1,
        [COMM_TYPE_MYSTERY_GIFT] = 4,
        [COMM_TYPE_MULTI_BATTLE_FRONTIER] = 1,
        [COMM_TYPE_PARTY] = 1,
        [COMM_TYPE_UNION_APP] = 4,
        [COMM_TYPE_SINGLE_BATTLE_WIFI] = 1,
        [COMM_TYPE_20] = 1,
        [COMM_TYPE_21] = 1,
        [COMM_TYPE_22] = 1,
        [COMM_TYPE_LOGIN_WIFI] = 3,
        [COMM_TYPE_24] = 0,
        [COMM_TYPE_25] = 0,
        [COMM_TYPE_SPIN_TRADE] = 4,
        [COMM_TYPE_27] = 1,
        [COMM_TYPE_28] = 1,
        [COMM_TYPE_POFFIN_WIFI] = 2,
        [COMM_TYPE_30] = 1,
        [COMM_TYPE_31] = 1,
        [COMM_TYPE_32] = 1,
        [COMM_TYPE_WIFI_PLAZA] = 3,
        [COMM_TYPE_FRONTIER_WIFI] = 1,
        [COMM_TYPE_CLUB_WIFI] = 3,
        [COMM_TYPE_EMAIL_WIFI] = 0,
    };

    GF_ASSERT(commType < sizeof(maxMachineCounts));
    return maxMachineCounts[commType];
}

// Min machines?
u16 sub_02032698(u16 commType)
{
    u8 v0[] = {
        [COMM_TYPE_TRADE] = 1,
        [COMM_TYPE_SINGLE_BATTLE] = 1,
        [COMM_TYPE_DOUBLE_BATTLE] = 1,
        [COMM_TYPE_MIX_BATTLE] = 1,
        [COMM_TYPE_MULTI_BATTLE_1] = 3,
        [COMM_TYPE_MULTI_BATTLE_2] = 3,
        [COMM_TYPE_POFFIN_MAKING] = 1,
        [COMM_TYPE_MIX_RECORDS] = 1,
        [COMM_TYPE_CONTEST] = 1,
        [COMM_TYPE_UNION] = 1,
        [COMM_TYPE_UNDERGROUND] = 1,
        [COMM_TYPE_11] = 1,
        [COMM_TYPE_12] = 1,
        [COMM_TYPE_DRAW] = 1,
        [COMM_TYPE_POKETCH] = 1,
        [COMM_TYPE_MYSTERY_GIFT] = 1,
        [COMM_TYPE_MULTI_BATTLE_FRONTIER] = 1,
        [COMM_TYPE_PARTY] = 1,
        [COMM_TYPE_UNION_APP] = 1,
        [COMM_TYPE_SINGLE_BATTLE_WIFI] = 1,
        [COMM_TYPE_20] = 1,
        [COMM_TYPE_21] = 1,
        [COMM_TYPE_22] = 1,
        [COMM_TYPE_LOGIN_WIFI] = 1,
        [COMM_TYPE_24] = 0,
        [COMM_TYPE_25] = 0,
        [COMM_TYPE_SPIN_TRADE] = 1,
        [COMM_TYPE_27] = 1,
        [COMM_TYPE_28] = 1,
        [COMM_TYPE_POFFIN_WIFI] = 1,
        [COMM_TYPE_30] = 1,
        [COMM_TYPE_31] = 1,
        [COMM_TYPE_32] = 1,
        [COMM_TYPE_WIFI_PLAZA] = 1,
        [COMM_TYPE_FRONTIER_WIFI] = 1,
        [COMM_TYPE_CLUB_WIFI] = 1,
        [COMM_TYPE_EMAIL_WIFI] = 0,
    };

    GF_ASSERT(commType < sizeof(v0));
    return v0[commType];
}

BOOL CommLocal_IsUnionRoomGroup(int commType)
{
    switch (commType) {
    case COMM_TYPE_UNION_APP:
    case COMM_TYPE_UNION:
    case COMM_TYPE_DRAW:
    case COMM_TYPE_MIX_RECORDS:
    case COMM_TYPE_SPIN_TRADE:
        return TRUE;
    }

    return FALSE;
}

BOOL CommLocal_IsWifiGroup(int commType)
{
    switch (commType) {
    case COMM_TYPE_SINGLE_BATTLE_WIFI:
    case COMM_TYPE_20:
    case COMM_TYPE_21:
    case COMM_TYPE_22:
    case COMM_TYPE_LOGIN_WIFI:
    case COMM_TYPE_24:
    case COMM_TYPE_25:
    case COMM_TYPE_POFFIN_WIFI:
    case COMM_TYPE_WIFI_PLAZA:
    case COMM_TYPE_FRONTIER_WIFI:
    case COMM_TYPE_CLUB_WIFI:
    case COMM_TYPE_EMAIL_WIFI:
        return TRUE;
    }

    return FALSE;
}

BOOL sub_0203272C(int commType)
{
    switch (commType) {
    case COMM_TYPE_POFFIN_WIFI:
    case COMM_TYPE_WIFI_PLAZA:
    case COMM_TYPE_CLUB_WIFI:
        return TRUE;
    }

    return FALSE;
}

BOOL sub_02032740(int commType)
{
    switch (commType) {
    case COMM_TYPE_SINGLE_BATTLE_WIFI:
    case COMM_TYPE_20:
    case COMM_TYPE_21:
    case COMM_TYPE_22:
    case COMM_TYPE_LOGIN_WIFI:
    case COMM_TYPE_FRONTIER_WIFI:
        return TRUE;
    }

    return FALSE;
}

BOOL sub_0203276C(int commType)
{
    switch (commType) {
    case COMM_TYPE_SINGLE_BATTLE:
    case COMM_TYPE_DOUBLE_BATTLE:
    case COMM_TYPE_MIX_BATTLE:
    case COMM_TYPE_MULTI_BATTLE_1:
    case COMM_TYPE_MULTI_BATTLE_2:
    case COMM_TYPE_CONTEST:
        return TRUE;
    }

    return FALSE;
}
