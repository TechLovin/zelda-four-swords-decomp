// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xF4];
    /* 0xF4 */ u32 mFlags;
} JPABaseEmitter;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ Vec3f mPrevPos;
    /* 0x024 */ u8 unk_0x024[0xC4 - 0x24];
    /* 0x0C4 */ u8 unk_0x0C4;
    /* 0x0C5 */ u8 unk_0x0C5[0x358 - 0xC5];
    /* 0x358 */ JPABaseEmitter* mEmitter;
} UnkActor;

extern const f32 lbl_8053FA90; /* 0.0f */
extern const f32 lbl_8053FA94;
extern const f32 lbl_8053FA9C;

u16 fn_8022461C(const Vec3f* pos, s32 layer); /* the tile type at a position */
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801CB71C(JPABaseEmitter** emitter, Vec3f* pos, s32 arg2, s32 arg3);
void fn_801CB7A0(JPABaseEmitter* emitter);

static inline f32 fabsf(f32 x) {
    return __fabsf(x);
}

/* on the ground and moved since the last frame */
static inline u8 UnkActor_IsWalking(UnkActor* self) {
    u8 walking = FALSE;

    if (self->unk_0x0C4 == 0 && self->mPos.z <= lbl_8053FA90 &&
        (fabsf(self->mPos.x - self->mPrevPos.x) > lbl_8053FA9C ||
         fabsf(self->mPos.y - self->mPrevPos.y) > lbl_8053FA9C)) {
        walking = TRUE;
    }
    return walking;
}

void fn_8020FADC(UnkActor* self) {
    u8 stop = FALSE;

    if (fn_8022461C(&self->mPos, self->mLayer) == 0x39) {
        if (UnkActor_IsWalking(self)) {
            fn_801F0E34(self, 0x4007F, 0);
            if (self->mEmitter == NULL) {
                self->mEmitter = fn_8013CC50(self->mLayer, &self->mPos, 0x4D2, 0, 0, NULL, NULL, 1, lbl_8053FA94);
            }
        } else {
            stop = TRUE;
        }
    } else {
        stop = TRUE;
    }
    if (stop && self->mEmitter != NULL && !(self->mEmitter->mFlags & 0x40)) {
        fn_801CB7A0(self->mEmitter);
    }
    if (self->mEmitter != NULL) {
        fn_801CB71C(&self->mEmitter, &self->mPos, 0, 0);
    }
}
