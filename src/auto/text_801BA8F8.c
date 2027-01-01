// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkFrameCtrl {
    /* 0x0 */ u8 unk_0x0[0x14];
} UnkFrameCtrl; // size 0x14

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ s32 mFrameMax;
    /* 0x10 */ u8 unk_0x10[0x24 - 0x10];
    /* 0x24 */ UnkFrameCtrl mFrameCtrl;
} AnimPlayer; // size 0x38

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtable {
    /* 0x00 */ u8 unk_0x00[0xA8];
    /* 0xA8 */ void (*unk_0xA8)(UnkActor* self);
    /* 0xAC */ void (*unk_0xAC)(UnkActor* self);
    /* 0xB0 */ void (*unk_0xB0)(UnkActor* self);
} UnkActorVtable;

struct UnkActor {
    /* 0x000 */ const UnkActorVtable* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x54 - 0x18];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ UnkBox mHitBox;
    /* 0x070 */ UnkBox unk_0x070; // copy of mHitBox
    /* 0x080 */ u8 unk_0x080[0x1A0 - 0x80];
    /* 0x1A0 */ u32 mActorId;
    /* 0x1A4 */ u8 unk_0x1A4[0x248 - 0x1A4];
    /* 0x248 */ s32 mState; // set by fn_801BACE8
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ s32 unk_0x250; // duration of the current state
    /* 0x254 */ u8 unk_0x254[0x270 - 0x254];
    /* 0x270 */ AnimPlayer mAnim;
};

extern const f32 lbl_8053EBB0; /* 1.0f */
extern const f32 lbl_8053EBB4; /* -8.4f */
extern const f32 lbl_8053EBB8; /* 8.4f */
extern const f32 lbl_8053EBBC; /* 300.0f */
extern const f32 lbl_8053EBC0; /* 1.5f */
extern const f32 lbl_8053EBC4; /* 0.05f */
extern const f32 lbl_8053EBC8; /* -1.0f */
extern const f32 lbl_8053EBCC; /* -12.0f */
extern const f32 lbl_8053EBD0; /* 12.0f */

BOOL fn_800C3638(void* frameCtrl, f32 frame);
void fn_801BACE8(UnkActor* self, s32 state);
s32 fn_801CD950(f32* value, f32 target, f32 step);
u8 fn_801CECF4(UnkActor* self, s32 actorId, f32 speed, f32 range);
s32 fn_801D05F8(UnkActor* self, const Vec3f* pos, f32 range); /* closest player, -1 if none */
u8 fn_801D217C(AnimPlayer* anim);
u8 fn_801D21F0(AnimPlayer* anim);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void UnkBox_copy(UnkBox* self, const UnkBox* other) {
    self->left = other->left;
    self->top = other->top;
    self->right = other->right;
    self->bottom = other->bottom;
}

static inline void UnkActor_setHitBox(UnkActor* self, f32 min, f32 max) {
    UnkBox_set(&self->mHitBox, min, min, max, max);
    UnkBox_copy(&self->unk_0x070, &self->mHitBox);
}

void fn_801BA8F8(UnkActor* self) {
    switch (self->mState) {
        case 0:
            if (self->mActorId == 'LTZR') {
                UnkActor_setHitBox(self, lbl_8053EBB4, lbl_8053EBB8);
            }
            self->vtable->unk_0xA8(self);
            if (self->mTimer >= self->unk_0x250 && fn_801D05F8(self, &self->mPos, lbl_8053EBBC) >= 0) {
                fn_801BACE8(self, 1);
            }
            break;
        case 1:
            fn_801F0E34(self, 0x4006F, 0);
            if (self->mActorId == 'LTZR') {
                UnkActor_setHitBox(self, lbl_8053EBB4, lbl_8053EBB8);
            }
            self->vtable->unk_0xA8(self);
            if (lbl_8053EBC0 != self->mScale.x) {
                fn_801CD950(&self->mScale.x, lbl_8053EBC0, lbl_8053EBC4);
                self->mScale.y = self->mScale.x;
                self->mScale.z = self->mScale.x;
            } else if (self->mTimer >= self->unk_0x250 && fn_801D217C(&self->mAnim)) {
                fn_801BACE8(self, 2);
                self->vtable->unk_0xB0(self);
            }
            break;
        case 2:
            if (self->mTimer > 1 && fn_801D21F0(&self->mAnim)) {
                fn_801BACE8(self, 3);
            }
            break;
        case 3:
            if (self->mTimer >= self->unk_0x250 && fn_801D217C(&self->mAnim)) {
                fn_801BACE8(self, 4);
            }
            break;
        case 4:
            if (self->mTimer > 1) {
                if (self->mActorId == 'ZORA' && fn_800C3638(&self->mAnim.mFrameCtrl, self->mAnim.mFrameMax - 2) &&
                    fn_801CECF4(self, 'ZOSH', lbl_8053EBC0, lbl_8053EBBC)) {
                    fn_801F0E34(self, 0x50030, 0);
                }
                if (fn_801D21F0(&self->mAnim)) {
                    fn_801BACE8(self, 5);
                }
            }
            break;
        case 5:
            if (self->mActorId == 'LTZR') {
                UnkActor_setHitBox(self, lbl_8053EBB4, lbl_8053EBB8);
            }
            if (self->mTimer > 1 && fn_801D21F0(&self->mAnim)) {
                fn_801BACE8(self, 0);
            }
            break;
    }

    switch (self->mState) {
        case 0:
        case 1:
        case 2:
        case 5:
            UnkActor_setHitBox(self, lbl_8053EBB0, lbl_8053EBC8);
            break;
        default:
            UnkActor_setHitBox(self, lbl_8053EBCC, lbl_8053EBD0);
            break;
    }
}
