// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x524 - 0x18];
    /* 0x524 */ u32 mFlags;
} UnkActor;

typedef struct UnkState {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ UnkActor* mActor;
} UnkState;

extern const f32 lbl_8053FBA4;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline void UnkActor_createEffect(const UnkActor* actor, u16 id, s32 priority) {
    fn_8013CC50(actor->mLayer, &actor->mPos, id, 0, priority, NULL, NULL, 1, lbl_8053FBA4);
}

void fn_802146A4(UnkState* self) {
    s32 priority = 0;

    if (self->mActor->mFlags & 0x400) {
        priority = 1;
    }

    fn_8013CC50(self->mActor->mLayer, &self->mActor->mPos, 0x416, 0, priority - 1, NULL, NULL, 1, lbl_8053FBA4);
    fn_8013CC50(self->mActor->mLayer, &self->mActor->mPos, 0x417, 0, priority, NULL, NULL, 1, lbl_8053FBA4);
}
