// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x54 - 0x18];
    /* 0x054 */ f32 mScaleX;
    /* 0x058 */ u8 unk_0x058[0x248 - 0x58];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x398 - 0x24C];
    /* 0x398 */ f32 unk_0x398;
    /* 0x39C */ u8 unk_0x39C[0x3A8 - 0x39C];
    /* 0x3A8 */ f32 unk_0x3A8;
} UnkActor;

typedef struct UnkEntry_801902C0 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ f32 mScale;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ u8 unk_0x18[0x24 - 0x18];
} UnkEntry_801902C0; // size 0x24

/* the object fn_8019169C resets */
typedef struct UnkStruct_801902C0 {
    /* 0x000 */ u8 unk_0x000[0x340];
    /* 0x340 */ UnkEntry_801902C0 mEntries[10];
    /* 0x4A8 */ s32 mEntryCount;
} UnkStruct_801902C0;

extern const f32 lbl_8053FAF8; /* 0.0f */

UnkStruct_801902C0* fn_801902C0(void);
void fn_801CE0A4(UnkActor* self, s32 arg1);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

static inline u8 UnkActor_isPulling(const UnkActor* self) {
    u8 result = FALSE;
    if (self->unk_0x248 != 0 && lbl_8053FAF8 != self->mScaleX && lbl_8053FAF8 != self->unk_0x398) {
        result = TRUE;
    }
    return result;
}

static inline void UnkStruct_801902C0_addEntry(UnkStruct_801902C0* self, const Vec3f* pos, f32 scale, f32 arg3,
                                               f32 arg4) {
    if (self->mEntryCount < 10) {
        UnkEntry_801902C0* entry = &self->mEntries[self->mEntryCount];
        entry->mPos.x = pos->x;
        entry->mPos.y = pos->y;
        entry->mPos.z = pos->z;
        entry->mScale = scale;
        entry->unk_0x10 = arg3;
        entry->unk_0x14 = arg4;
        self->mEntryCount++;
    }
}

void fn_80211354(UnkActor* self, s32 arg1) {
    fn_801CE0A4(self, arg1);
    if (UnkActor_isPulling(self)) {
        UnkStruct_801902C0_addEntry(fn_801902C0(), &self->mPos, self->mScaleX, self->unk_0x398, self->unk_0x3A8);
    }
    if (UnkActor_isPulling(self)) {
        fn_801F0E34(self, 0x30073, 0);
    }
}
