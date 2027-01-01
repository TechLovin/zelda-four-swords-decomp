// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} UnkColor; // size 0x4

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x98];
    /* 0x98 */ Vec3f mGlobalScl;
    /* 0xA4 */ u8 unk_0xA4[0xB0 - 0xA4];
    /* 0xB0 */ Vec2f mGlobalPScl;
    /* 0xB8 */ UnkColor mGlobalPrmClr;
} JPABaseEmitter;

typedef struct UnkFrameCtrl {
    /* 0x0 */ u8 unk_0x0[0x14];
} UnkFrameCtrl; // size 0x14

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0xC];
    /* 0x0C */ s32 mFrameMax;
    /* 0x10 */ u8 unk_0x10[0x24 - 0x10];
    /* 0x24 */ UnkFrameCtrl mFrameCtrl;
} AnimPlayer; // size 0x38

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x54 - 0x18];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ u8 unk_0x60[0x230 - 0x60];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState; // set by fn_80213774
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ s32 unk_0x250; // duration of the current state
    /* 0x254 */ u8 unk_0x254[0x270 - 0x254];
    /* 0x270 */ AnimPlayer mAnim;
} UnkActor;

typedef struct UnkStruct_8053AB10_2C {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ UnkColor unk_0x4;
} UnkStruct_8053AB10_2C;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ UnkStruct_8053AB10_2C* unk_0x2C;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053FB48; /* 1.0f */
extern const f32 lbl_8053FB64; /* 1.5f */
extern const f32 lbl_8053FB68;

BOOL fn_800C3638(void* frameCtrl, f32 frame);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_801CECF4(UnkActor* self, s32 actorId, f32 speed, f32 range);
u8 fn_801D217C(AnimPlayer* anim);
u8 fn_801D21F0(AnimPlayer* anim);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2B20(UnkActor* self, s32 arg1);
void fn_80213774(UnkActor* self, s32 state);

static inline void Vec2f_set(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

static inline void Vec3f_set(Vec3f* vec, const Vec3f* src) {
    vec->x = src->x;
    vec->y = src->y;
    vec->z = src->z;
}

static inline void JPABaseEmitter_setGlobalScale(JPABaseEmitter* emitter, const Vec3f* scale) {
    Vec3f_set(&emitter->mGlobalScl, scale);
    Vec2f_set(&emitter->mGlobalPScl, scale->x, scale->y);
}

static inline void JPABaseEmitter_setGlobalPrmColor(JPABaseEmitter* emitter, u8 r, u8 g, u8 b) {
    emitter->mGlobalPrmClr.r = r;
    emitter->mGlobalPrmClr.g = g;
    emitter->mGlobalPrmClr.b = b;
}

void fn_80213470(UnkActor* self) {
    JPABaseEmitter* emitter;
    UnkColor color;

    switch (self->mState) {
        case 0:
        case 1:
        case 2:
            break;
        default:
            fn_801F2B20(self, 0);
            break;
    }

    switch (self->mState) {
        case 0:
            break;
        case 1:
            if (self->unk_0x230 & 0x4000) {
                fn_80213774(self, 0);
            }
            break;
        case 2:
            if (self->unk_0x230 & 0x4000) {
                fn_80213774(self, 0);
            } else if (self->mTimer >= self->unk_0x250) {
                fn_80213774(self, 3);
            }
            break;
        case 3:
            if (self->mTimer > 1 && fn_801D21F0(&self->mAnim)) {
                if (self->unk_0x230 & 0x4000) {
                    fn_80213774(self, 6);
                } else {
                    fn_80213774(self, 4);
                }
            }
            break;
        case 4:
            if (self->unk_0x230 & 0x4000) {
                fn_80213774(self, 6);
            } else if (self->mTimer >= self->unk_0x250 && fn_801D217C(&self->mAnim)) {
                fn_801F0E34(self, 0x50035, 0);
                fn_80213774(self, 5);
            }
            break;
        case 5:
            if (self->unk_0x230 & 0x4000) {
                fn_80213774(self, 6);
            } else if (self->mTimer > 1) {
                if (fn_800C3638(&self->mAnim.mFrameCtrl, self->mAnim.mFrameMax - 2) &&
                    fn_801CECF4(self, 'ARSH', lbl_8053FB64, lbl_8053FB68)) {
                    fn_801F0E34(self, 0x50031, 0);
                }
                if (fn_801D21F0(&self->mAnim)) {
                    fn_80213774(self, 6);
                }
            }
            break;
        case 6:
            if (self->mTimer > 1 && fn_801D21F0(&self->mAnim)) {
                if (self->unk_0x230 & 0x4000) {
                    fn_80213774(self, 0);
                } else {
                    fn_80213774(self, 2);
                }
            } else if (self->mTimer == 16) {
                emitter = fn_8013CC50(self->mLayer, &self->mPos, 0x1DA, 0, 0, NULL, NULL, 1, lbl_8053FB48);
                if (emitter != NULL) {
                    JPABaseEmitter_setGlobalScale(emitter, &self->mScale);
                    color = lbl_8053AB10->unk_0x2C->unk_0x4;
                    JPABaseEmitter_setGlobalPrmColor(emitter, color.r, color.g, color.b);
                }
                fn_801F0E34(self, 0x50034, 0);
            }
            break;
    }
}
