#include "macros/btlcmd.inc"


Judgment:
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_FIGHTING, JudgmentFightingType
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_FLYING, JudgmentFlyingType
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_POISON, JudgmentPoisonType
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_GROUND, JudgmentGroundType
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_ROCK, JudgmentRockType
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_BUG, JudgmentBugType
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_GHOST, JudgmentGhostType
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_STEEL, JudgmentSteelType
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_FIRE, JudgmentFireType
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_WATER, JudgmentWaterType
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_GRASS, JudgmentGrassType
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_ELECTRIC, JudgmentElectricType
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_PSYCHIC, JudgmentPsychicType
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_ICE, JudgmentIceType
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_DRAGON, JudgmentDragonType
    CheckItemHoldEffect CHECK_HAVE, BTLSCR_ATTACKER, HOLD_EFFECT_ARCEUS_DARK, JudgmentDarkType
    GoTo Hit

JudgmentFightingType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_FIGHTING
    GoTo Hit

JudgmentFlyingType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_FLYING
    GoTo Hit

JudgmentPoisonType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_POISON
    GoTo Hit

JudgmentGroundType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_GROUND
    GoTo Hit

JudgmentRockType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_ROCK
    GoTo Hit

JudgmentBugType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_BUG
    GoTo Hit

JudgmentGhostType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_GHOST
    GoTo Hit

JudgmentSteelType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_STEEL
    GoTo Hit

JudgmentFireType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_FIRE
    GoTo Hit

JudgmentWaterType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_WATER
    GoTo Hit

JudgmentGrassType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_GRASS
    GoTo Hit

JudgmentElectricType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_ELECTRIC
    GoTo Hit

JudgmentPsychicType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_PSYCHIC
    GoTo Hit

JudgmentIceType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_ICE
    GoTo Hit

JudgmentDragonType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_DRAGON
    GoTo Hit

JudgmentDarkType:
    UpdateVar OPCODE_SET, BTLVAR_MOVE_TYPE, TYPE_DARK
Hit:
    CalcCrit 
    CalcDamage 
    End 
