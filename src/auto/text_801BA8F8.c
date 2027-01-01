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

#pragma cplusplus on

struct UnkActor {
    /* 0x08 */ virtual void unk_vfunc_0x08();
    /* 0x0C */ virtual void unk_vfunc_0x0C();
    /* 0x10 */ virtual void unk_vfunc_0x10();
    /* 0x14 */ virtual void unk_vfunc_0x14();
    /* 0x18 */ virtual void unk_vfunc_0x18();
    /* 0x1C */ virtual void unk_vfunc_0x1C();
    /* 0x20 */ virtual void unk_vfunc_0x20();
    /* 0x24 */ virtual void unk_vfunc_0x24();
    /* 0x28 */ virtual void unk_vfunc_0x28();
    /* 0x2C */ virtual void unk_vfunc_0x2C();
    /* 0x30 */ virtual void unk_vfunc_0x30();
    /* 0x34 */ virtual void unk_vfunc_0x34();
    /* 0x38 */ virtual void unk_vfunc_0x38();
    /* 0x3C */ virtual void unk_vfunc_0x3C();
    /* 0x40 */ virtual void unk_vfunc_0x40();
    /* 0x44 */ virtual void unk_vfunc_0x44();
    /* 0x48 */ virtual void unk_vfunc_0x48();
    /* 0x4C */ virtual void unk_vfunc_0x4C();
    /* 0x50 */ virtual void unk_vfunc_0x50();
    /* 0x54 */ virtual void unk_vfunc_0x54();
    /* 0x58 */ virtual void unk_vfunc_0x58();
    /* 0x5C */ virtual void unk_vfunc_0x5C();
    /* 0x60 */ virtual void unk_vfunc_0x60();
    /* 0x64 */ virtual void unk_vfunc_0x64();
    /* 0x68 */ virtual void unk_vfunc_0x68();
    /* 0x6C */ virtual void unk_vfunc_0x6C();
    /* 0x70 */ virtual void unk_vfunc_0x70();
    /* 0x74 */ virtual void unk_vfunc_0x74();
    /* 0x78 */ virtual void unk_vfunc_0x78();
    /* 0x7C */ virtual void unk_vfunc_0x7C();
    /* 0x80 */ virtual void unk_vfunc_0x80();
    /* 0x84 */ virtual void unk_vfunc_0x84();
    /* 0x88 */ virtual void unk_vfunc_0x88();
    /* 0x8C */ virtual void unk_vfunc_0x8C();
    /* 0x90 */ virtual void unk_vfunc_0x90();
    /* 0x94 */ virtual void unk_vfunc_0x94();
    /* 0x98 */ virtual void unk_vfunc_0x98();
    /* 0x9C */ virtual void unk_vfunc_0x9C();
    /* 0xA0 */ virtual void unk_vfunc_0xA0();
    /* 0xA4 */ virtual void unk_vfunc_0xA4();
    /* 0xA8 */ virtual void unk_vfunc_0xA8();
    /* 0xAC */ virtual void unk_vfunc_0xAC();
    /* 0xB0 */ virtual void unk_vfunc_0xB0();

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

extern "C" {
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
void fn_801BA8F8(UnkActor* self);
void fn_801BACE8(UnkActor* self, s32 state);
s32 fn_801CD950(f32* value, f32 target, f32 step);
u8 fn_801CECF4(UnkActor* self, s32 actorId, f32 speed, f32 range);
s32 fn_801D05F8(UnkActor* self, const Vec3f* pos, f32 range); /* closest player, -1 if none */
u8 fn_801D217C(AnimPlayer* anim);
u8 fn_801D21F0(AnimPlayer* anim);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
}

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
            self->unk_vfunc_0xA8();
            if (self->mTimer >= self->unk_0x250 && fn_801D05F8(self, &self->mPos, lbl_8053EBBC) >= 0) {
                fn_801BACE8(self, 1);
            }
            break;
        case 1:
            fn_801F0E34(self, 0x4006F, 0);
            if (self->mActorId == 'LTZR') {
                UnkActor_setHitBox(self, lbl_8053EBB4, lbl_8053EBB8);
            }
            self->unk_vfunc_0xA8();
            if (lbl_8053EBC0 != self->mScale.x) {
                fn_801CD950(&self->mScale.x, lbl_8053EBC0, lbl_8053EBC4);
                self->mScale.y = self->mScale.x;
                self->mScale.z = self->mScale.x;
            } else if (self->mTimer >= self->unk_0x250 && fn_801D217C(&self->mAnim)) {
                fn_801BACE8(self, 2);
                self->unk_vfunc_0xB0();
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

    self->unk_vfunc_0xAC();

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
