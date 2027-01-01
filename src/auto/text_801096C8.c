// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct AnimPlayer;
struct JPABaseEmitter;

/* The path of a 'RAIL' actor, see text_800FE3EC.c */
struct UnkStruct_800FD498 {
    /* 0x00 */ u8 unk_0x00[0xC8];
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
};

/* Same object as in text_8010AE10.c and text_80109534.c */
struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x98 - 0x18];
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ u8 unk_0x09C[0x108 - 0x9C];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x11C - 0x10C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x16C - 0x11D];
    /* 0x16C */ s32 unk_0x16C;
    /* 0x170 */ u8 unk_0x170[0x1A0 - 0x170];
    /* 0x1A0 */ u32 mType;
    /* 0x1A4 */ u8 unk_0x1A4[0x1A8 - 0x1A4];
    /* 0x1A8 */ u8 unk_0x1A8;
    /* 0x1A9 */ u8 unk_0x1A9[0x230 - 0x1A9];
    /* 0x230 */ UnkStruct_800FD498 mRail;
    /* 0x2F8 */ u8 unk_0x2F8;
    /* 0x2F9 */ u8 unk_0x2F9[0x2FC - 0x2F9];
    /* 0x2FC */ s32 mRailId;
    /* 0x300 */ s32 mPlayerIndex;
    /* 0x304 */ u8 unk_0x304[0x308 - 0x304];
    /* 0x308 */ s32 unk_0x308;
    /* 0x30C */ s32 unk_0x30C;
    /* 0x310 */ s32 unk_0x310; // id of the 'LIMT' actor
    /* 0x314 */ u8 unk_0x314[0x318 - 0x314];
    /* 0x318 */ s32 unk_0x318;
    /* 0x31C */ u8 unk_0x31C[0x320 - 0x31C];
    /* 0x320 */ s32 unk_0x320;
    /* 0x324 */ u8 unk_0x324[0x328 - 0x324];
    /* 0x328 */ s32 mState;
    /* 0x32C */ s32 mPrevState;
    /* 0x330 */ u8 unk_0x330[0x338 - 0x330];
    /* 0x338 */ u8 unk_0x338;
    /* 0x339 */ u8 unk_0x339[0x33C - 0x339];
    /* 0x33C */ u8 mAnim[0x38]; // AnimPlayer
};

extern "C" {
extern const f32 lbl_8053C3E0; // 0.0f
extern const f32 lbl_8053C3E4; // -24.0f
extern const f32 lbl_8053C3E8; // 1.0f
extern u8 lbl_8053AA80;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AF80;

s32 fn_800FE3EC(UnkStruct_800FD498* self, s32 id, Vec3f pos, s32 type);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7,
                            f32 scale);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
UnkActor* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); // actor manager
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
s32 fn_80230224(s32 index, s32 arg1);
s32 fn_80230534(u8 arg0);
u8 fn_8023077C(void);
s32 fn_80230AD4(s32 index);
s32 fn_80230CFC(s32 index); // the player's direction
void fn_8023764C(s32 index, s32 arg1);
void fn_80458880(void* self, u32 arg1, s8 arg2);
void* fn_802D6A9C(void);
void fn_802D7704(void* self, s32 index, u8 arg2, s32 layer);
}

static inline void createEffect(UnkActor* self) {
    Vec3f pos(self->mPos);

    pos.y += lbl_8053C3E4;
    fn_8013CC50(self->mLayer, &pos, 0x33A, 0, 0, NULL, NULL, 1, lbl_8053C3E8);
}

static inline void hideLimt(s32 id) {
    if (id >= 0) {
        UnkActor* limt = fn_801F666C(fn_801F856C(), id);
        if (limt != NULL && limt->mType == 'LIMT') {
            limt->unk_0x11C = FALSE;
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_801096C8(UnkActor* self, s32 state) {
    self->mPrevState = self->mState;
    self->mState = state;
    self->unk_0x338 = FALSE;

    switch (state) {
        case 0:
            return 0;
        case 1:
            self->unk_0x338 = TRUE;
            fn_801D22DC((AnimPlayer*)self->mAnim, 7, 2, 0);
            break;
        case 5: {
            s32 index = self->unk_0x16C;
            if (index != -1) {
                fn_802D7704(fn_802D6A9C(), index, self->unk_0x1A8, self->mLayer);
            }
            fn_801D22DC((AnimPlayer*)self->mAnim, 2, 2, 0);
            break;
        }
        case 6:
            fn_801D22DC((AnimPlayer*)self->mAnim, 2, 2, 0);
            break;
        case 7: {
            Vec3f pos(self->mPos);
            pos.y += lbl_8053C3E4;
            fn_8013CC50(self->mLayer, &pos, 0x33A, 0, 0, NULL, NULL, 1, lbl_8053C3E8);
            fn_801D22DC((AnimPlayer*)self->mAnim, 9, 0, 0);
            break;
        }
        case 8: {
            Vec3f pos(self->mPos);
            pos.y += lbl_8053C3E4;
            fn_8013CC50(self->mLayer, &pos, 0x33A, 0, 0, NULL, NULL, 1, lbl_8053C3E8);
            fn_801D22DC((AnimPlayer*)self->mAnim, 2, 2, 0);
            break;
        }
        case 9:
            fn_801D22DC((AnimPlayer*)self->mAnim, fn_80230CFC(self->mPlayerIndex), 2, 0);
            break;
        case 10:
            fn_801D22DC((AnimPlayer*)self->mAnim, fn_80230CFC(self->mPlayerIndex), 2, 0);
            break;
        case 11:
            fn_801D22DC((AnimPlayer*)self->mAnim, self->unk_0x098 + 10, 0, 0);
            self->unk_0x2F8 = TRUE;
            break;
        case 12:
            fn_801D22DC((AnimPlayer*)self->mAnim, 4, 0, 0);
            fn_80458880(lbl_8053AF80, 0xA, self->mPlayerIndex);
            for (s32 i = 0; i < 4; i++) {
                fn_80230AD4(i);
            }
            break;
        case 13: {
            for (s32 i = 0; i < 4; i++) {
                fn_80230224(i, 0);
                if (lbl_8053AAF8->unk_0x82 & (u8)(1 << i)) {
                    fn_8023764C(i, 0);
                }
            }
            s32 id = self->unk_0x310;
            if (id >= 0) {
                UnkActor* limt = fn_801F666C(fn_801F856C(), id);
                if (limt != NULL && limt->mType == 'LIMT') {
                    limt->unk_0x11C = FALSE;
                }
            }
            self->unk_0x308 = 0;
            self->unk_0x310 = -1;
            return 1;
        }
        case 14:
            fn_801D22DC((AnimPlayer*)self->mAnim, 2, 2, 0);
            lbl_8053AA80 = FALSE;
            self->unk_0x108 = 4;
            self->unk_0x2F8 = TRUE;
            self->unk_0x30C = 0;
            self->unk_0x310 = fn_801F9484(fn_801F856C(), 'LIMT', self->mLayer, &self->mPos, 0, -1, -1);
            break;
        case 15: {
            if (self->mRailId > 0 && self->unk_0x320 == 0) {
                fn_800FE3EC(&self->mRail, self->mRailId, self->mPos, self->mLayer);
            }
            fn_8023077C();
            Vec3f pos(self->mPos);
            pos.y += lbl_8053C3E4;
            fn_8013CC50(self->mLayer, &pos, 0x33A, 0, 0, NULL, NULL, 1, lbl_8053C3E8);
            break;
        }
        case 16:
            fn_80230534(0);
            fn_801D22DC((AnimPlayer*)self->mAnim, 7, 2, 0);
            self->unk_0x338 = TRUE;
            self->unk_0x318 = 0;
            break;
        case 17:
            self->unk_0x338 = TRUE;
            break;
        case 2:
        case 3:
        case 4:
            break;
        default:
            return 0;
    }
    fn_801D1F14((AnimPlayer*)self->mAnim, lbl_8053C3E0);
    return 1;
}
#pragma cplusplus reset
