// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; // size 0x38

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x98 - 0x48];
    /* 0x098 */ s32 unk_0x98; /* direction, also the animation index */
    /* 0x09C */ u8 unk_0x09C[0x108 - 0x9C];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ u8 unk_0x250[0x270 - 0x250];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ u8 unk_0x2A8[0x2B8 - 0x2A8];
    /* 0x2B8 */ s32 mChildId; /* 'DDGO' actor */
} UnkActor;

extern const f32 lbl_8053FE70; /* 2.5f */
extern const f32 lbl_8053FEF0; /* 0.0f */
extern const f32 lbl_8053FEF4; /* 24.0f */
extern const f32 lbl_8053FEF8; /* 4.0f */
extern const f32 lbl_8053FEFC; /* 22.0f */
extern const f32 lbl_8053FF00; /* 26.0f */

u8 fn_801D21F0(AnimPlayer* anim);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_802212AC(UnkActor* self);
void fn_80221334(UnkActor* self);
void fn_80221408(UnkActor* self);
void fn_8022149C(UnkActor* self, s32 state);
void fn_802216E8(UnkActor* self, s32 duration);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void UnkActor_setState(UnkActor* self, s32 state) {
    self->mTimer = 0;
    self->mState = state;
}

static inline void UnkActor_spawnChild(UnkActor* self) {
    Vec3f pos;
    s32 id;

    Vec3f_set(&pos, self->mPos.x, self->mPos.y, lbl_8053FEF0);
    switch (self->unk_0x98) {
        case 0:
            pos.x += lbl_8053FEF4;
            break;
        case 1:
            pos.x -= lbl_8053FEF4;
            break;
        case 2:
            pos.x += lbl_8053FEF8;
            pos.y += lbl_8053FEFC;
            break;
        case 3:
            pos.x -= lbl_8053FEF8;
            pos.y -= lbl_8053FF00;
            break;
    }
    self->mChildId = fn_801F9484(fn_801F856C(), 'DDGO', self->mLayer, &pos, 1, -1, -1);
    id = self->mChildId;
    if (id >= 0) {
        UnkActor* child = fn_801F666C(fn_801F856C(), id);
        if (child != NULL) {
            child->unk_0x98 = self->unk_0x98;
        }
    }
}

/* Same code as in fn_80222CC4 */
static inline void UnkActor_releaseChild(UnkActor* self) {
    s32 id = self->mChildId;

    if (id >= 0) {
        UnkActor* child = fn_801F666C(fn_801F856C(), id);
        if (child != NULL) {
            child->unk_0x108 = 0;
        }
        self->mChildId = -1;
    }
}

void fn_80222D5C(UnkActor* self) {
    switch (self->mState) {
        case 0:
            fn_80221408(self);
            break;
        case 1:
            fn_80221334(self);
            break;
        case 2:
            fn_802212AC(self);
            break;
        case 3:
            if (self->mTimer >= 120) {
                fn_801D22DC(&self->mAnim, self->unk_0x98 + 16, 0, 0);
                UnkActor_setState(self, 5);
            }
            break;
        case 4:
            fn_802216E8(self, 120);
            if (self->mPos.z <= lbl_8053FEF0) {
                if (self->mFlags & 0x2000) {
                    fn_801D22DC(&self->mAnim, self->unk_0x98 + 16, 0, 0);
                    UnkActor_setState(self, 5);
                } else {
                    self->mVelocity.z = lbl_8053FE70;
                }
            }
            break;
        case 5:
            if (self->mTimer > 1 && fn_801D21F0(&self->mAnim)) {
                UnkActor_spawnChild(self);
                UnkActor_setState(self, 6);
            }
            break;
        case 6:
            if (self->mTimer >= 180) {
                UnkActor_releaseChild(self);
                fn_801D22DC(&self->mAnim, self->unk_0x98, 0, 0);
                UnkActor_setState(self, 7);
            }
            break;
        case 7:
            if (self->mTimer >= 120) {
                fn_8022149C(self, 1);
            }
            break;
    }
}
