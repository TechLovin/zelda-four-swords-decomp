// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC
typedef struct Vec3f Vec3f;

struct TVec3f : public Vec3f {
    TVec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other;
        z = other.z;
        *(__vec2x32float__*)this = xy;
    }

    void addXY(f32 x_, f32 y_) {
        x += x_;
        y += y_;
    }
};
#pragma cplusplus reset

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mStatus;
} JPABaseEmitter;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x30];
} AnimPlayer; // size unknown

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x234 - 0x18];
    /* 0x234 */ u32 mState;
    /* 0x238 */ u8 unk_0x238[0x23C - 0x238];
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x250 - 0x240];
    /* 0x250 */ AnimPlayer mAnim;
    /* 0x280 */ f32 unk_0x280;
    /* 0x284 */ u8 unk_0x284[0x288 - 0x284];
    /* 0x288 */ JPABaseEmitter* mPlayerEmitters[4]; // one effect per player
    /* 0x298 */ JPABaseEmitter* mCommonEmitters[4]; // the same effect for each player
    /* 0x2A8 */ JPABaseEmitter* mEmitter;
} UnkActor;

extern void* lbl_8053AF80;
extern const u16 lbl_8053C740[4]; /* emitter id of each player */
extern const f32 lbl_8053C754;    /* 1.0f */
extern const f32 lbl_8053C75C;
extern const f32 lbl_8053C788;
extern const f32 lbl_8053C78C;
extern const f32 lbl_8053C790;

void fn_801183BC(void* self);
void fn_80118454(void* self);
void* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_80119998(void* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void* fn_80119DD0(void); /* returns a lazily constructed singleton */
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7,
                            f32 scale);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void fn_80230BF4(s32 index, s32 value);
void fn_80230FD0(s32 index, s32 arg1);
void fn_80234810(void);
void fn_802382D0(s32 playerIdx, s32 arg1);
Vec3f* fn_8023E724(s32 index); /* player position */
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_addXY(Vec3f* self, f32 x, f32 y) {
    self->x += x;
    self->y += y;
}

static inline void JPABaseEmitter_stop(JPABaseEmitter* self) {
    self->mStatus |= 1;
    self->mMaxFrame = 1;
}

static inline void stopEmitter(JPABaseEmitter** emitter) {
    if (*emitter != NULL) {
        JPABaseEmitter_stop(*emitter);
        *emitter = NULL;
    }
}

void fn_80117074(UnkActor* self, u32 state) {
    s32 i;

    switch (state) {
        case 2:
            fn_80119998(fn_80119DD0(), 120, 0, 2, 0, 1, 0, 0);
            fn_80234810();
            fn_802382D0(0, 0);
            fn_80458FF0(lbl_8053AF80, 0x1000020, 1, 0);
            stopEmitter(&self->mEmitter);
            break;
        case 4:
            self->unk_0x280 = lbl_8053C754;
            break;
        case 5:
            for (i = 0; i < 4; i++) {
                Vec3f pos;

                Vec3f_copy(&pos, fn_8023E724(i));
                self->mPlayerEmitters[i] =
                    fn_8013CC50(self->mLayer, &pos, lbl_8053C740[i], 0, -1, NULL, NULL, 1, lbl_8053C754);
                self->mCommonEmitters[i] = fn_8013CC50(self->mLayer, &pos, 0x475, 0, -1, NULL, NULL, 1, lbl_8053C754);
            }
            for (i = 0; i < 4; i++) {
                fn_80230FD0(i, 0x20048);
            }
            self->unk_0x23C = lbl_8053C75C;
            fn_80118454(fn_8011921C());
            break;
        case 6:
            fn_801183BC(fn_8011921C());
            break;
        case 7:
            for (i = 0; i < 4; i++) {
                Vec3f pos;

                Vec3f_copy(&pos, fn_8023E724(i));
                Vec3f_addXY(&pos, lbl_8053C78C, lbl_8053C790);
                fn_8013CC50(self->mLayer, &pos, 0xCB, 0, 0, NULL, NULL, 1, lbl_8053C754);
                fn_8013CC50(self->mLayer, &pos, 0xCC, 0, 0, NULL, NULL, 1, lbl_8053C754);
            }
            for (i = 0; i < 4; i++) {
                stopEmitter(&self->mPlayerEmitters[i]);
                stopEmitter(&self->mCommonEmitters[i]);
            }
            break;
        case 8:
            fn_801D22DC(&self->mAnim, 2, 0, 0);
            fn_801D1F14(&self->mAnim, lbl_8053C75C);
            self->unk_0x280 = lbl_8053C754;
            for (i = 0; i < 4; i++) {
                fn_80230FD0(i, 0x20047);
            }
            break;
        case 11: {
            Vec3f pos;

            Vec3f_copy(&pos, &self->mPos);
            for (i = 0; i < 4; i++) {
                const Vec3f* playerPos = fn_8023E724(i);

                pos.x = playerPos->x;
                pos.y = playerPos->y;
                pos.z = playerPos->z;
                pos.y += lbl_8053C788;
                fn_8013CC50(self->mLayer, &pos, 0x33A, 0, 0, NULL, NULL, 1, lbl_8053C754);
            }
            for (i = 0; i < 4; i++) {
                fn_80230BF4(i, 3);
                fn_80230498(i, fn_8023E724(i), 0x3F, 0xFF, -0x80, -0x80, 1);
                fn_80230FD0(i, 0x10015);
            }
            break;
        }
        case 0:
        case 1:
        case 3:
        case 9:
        case 10:
        case 12:
            break;
    }
    self->mState = state;
}
