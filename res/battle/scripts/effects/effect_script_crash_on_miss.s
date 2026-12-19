#include "macros/btlcmd.inc"


CrashOnMiss:
    CheckAbility CHECK_NOT_HAVE, BTLSCR_ATTACKER, ABILITY_RECKLESS, HitCrashOnMiss
    UpdateVar OPCODE_SET, BTLVAR_POWER_MULTI, 12
HitCrashOnMiss:
    UpdateVar OPCODE_FLAG_ON, BTLVAR_BATTLE_CTX_STATUS, SYSCTL_CRASH_DAMAGE
    CalcCrit 
    CalcDamage 
    End 
