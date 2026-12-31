/* Functions from 0x801EA6D8 to 0x801EA75C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_801EA6D8 {
    /* 0x000 */ u8 unk_0x000[0x198];
    /* 0x198 */ s32 mId;
} UnkActor_801EA6D8;

typedef struct UnkSlot_804CA358 {
    /* 0x0 */ UnkActor_801EA6D8* mActor;
    /* 0x4 */ u8 mId;
    /* 0x8 */ s32 mActorId;
} UnkSlot_804CA358; /* size 0xC */

typedef struct UnkEntry_804CA358 {
    /* 0x00 */ UnkSlot_804CA358 mSlots[8];
    /* 0x60 */ s32 mSlotCount;
    /* 0x64 */ s32 mActorIds[4]; /* actors registered without a slot id */
    /* 0x74 */ s32 mActorIdCount;
} UnkEntry_804CA358;
