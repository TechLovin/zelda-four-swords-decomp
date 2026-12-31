/* Functions from 0x8015F8FC to 0x8015F9C0, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

#define UNK_SLOT_COUNT 32

typedef struct UnkSlots_8015F8FC {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 types[UNK_SLOT_COUNT];
    /* 0x084 */ Vec3f positions[UNK_SLOT_COUNT];
    /* 0x204 */ s32 timers[UNK_SLOT_COUNT];
} UnkSlots_8015F8FC;
