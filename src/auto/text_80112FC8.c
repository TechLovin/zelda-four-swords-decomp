// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

static inline void setVec3f(const f32* src, f32* dst) {
    __vec2x32float__ xy = *(const __vec2x32float__*)src;
    f32 z = src[2];

    dst[2] = z;
    *(__vec2x32float__*)dst = xy;
}

struct TVec3f {
    TVec3f(const TVec3f& other) {
        setVec3f(&other.x, &x);
    }

    f32 x;
    f32 y;
    f32 z;
};

struct Rect {
    Rect(const Rect& other) {
        left = other.left;
        top = other.top;
        right = other.right;
        bottom = other.bottom;
    }

    void move(const f32& x, const f32& y) {
        left += x;
        top += y;
        right += x;
        bottom += y;
    }

    f32 left;
    f32 top;
    f32 right;
    f32 bottom;
};

struct SinCosEntry {
    f32 sin;
    f32 cos;
};

struct UnkAnim {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ s32 mIndex; // current sequence
};

struct UnkActor_80112FC8 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ TVec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ TVec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ Rect unk_0x060; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x11D - 0x70];
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E[0x198 - 0x11E];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ u8 unk_0x230; // draws the model of fn_80112AE8
    /* 0x231 */ u8 unk_0x231[0x234 - 0x231];
    /* 0x234 */ s32 unk_0x234; // which of the six actors this is
    /* 0x238 */ s32 mState;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 mPlayerIndex;
    /* 0x244 */ s32 mFrame;
    /* 0x248 */ f32 mAngle;
    /* 0x24C */ f32 mSpeed;
    /* 0x250 */ f32 mScale;
    /* 0x254 */ TVec3f mGoal;
    /* 0x260 */ UnkAnim mAnim; // size not known
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern f32 lbl_80534C00[];         // atan table
extern const f32 lbl_8053C628;     // 0.0f
extern const f32 lbl_8053C62C;
extern const f32 lbl_8053C630; // 0.04f
extern const f32 lbl_8053C634;
extern const f32 lbl_8053C638;
extern const f32 lbl_8053C63C; // 32768.0f / 3.1415927f
extern const f32 lbl_8053C640;
extern const f32 lbl_8053C658;

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
void fn_8010DF78(UnkActor_80112FC8* self);
void fn_80112654(UnkActor_80112FC8* self, u32 state);
void fn_80112AE8(UnkActor_80112FC8* self);
s32 fn_801CD950(f32* value, f32 target, f32 step);
void fn_801D1C18(UnkAnim* anim);
void fn_801D1F14(UnkAnim* anim, f32 value);
u8 fn_801D208C(UnkAnim* anim);
void fn_801D22DC(UnkAnim* anim, s32 index, s32 mode, s32 arg3);
s32 fn_8022FD8C(s32 id);
void fn_8022FEB8(Rect* rect, s32 layer, s32 id, u8 arg3, u8 arg4);
void fn_8022FF8C(s32 player, Rect* rect, s32 layer, s32 id, u8 arg4, u8 arg5);
void fn_80239914(Rect* rect, s32 layer, s32 id);
u8 fn_8030C210(void* self, TVec3f* pos);
u8 fn_80388CAC(s32 player, s32 id);
u8 fn_8038AD24(s32 player, s32 message, s32 id, s32 layer, TVec3f pos, s32 flags);
}

static inline f32 getSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 getCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline s16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * (32768.0f / 3.1415927f);
}

static inline void setPolar(TVec3f& dst, const f32& length, s16 angle) {
    dst.x = length * getSin(angle);
    dst.y = length * getCos(angle);
}

static inline u8 isAtGoal(s32 distX, s32 distY) {
    if (distX == 0 && distY == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80112FC8(UnkActor_80112FC8* self) {
    fn_8010DF78(self);

    Rect rect(self->unk_0x060);
    rect.move(self->mPos.x, self->mPos.y);
    if (self->mState == 0 || self->mState == 1) {
        fn_80239914(&rect, self->mLayer, self->mId);
    }
    if (self->mState >= 2 && self->mState <= 5) {
        fn_8030C210(lbl_8053AB10->unk_0x24, &self->mPos);
    }

    switch (self->mState) {
        case 0: {
            fn_8022FEB8(&rect, self->mLayer, self->mId, 1, 0);

            s32 player = fn_8022FD8C(self->mId);
            if (player >= 0 && player < 4 && (lbl_8053AAF8->unk_0x82 & (u8)(1 << player))) {
                TVec3f pos(self->mPos);
                pos.y += -32.0f;
                if (fn_8038AD24(player, 0x23E, self->mId, self->mLayer, pos, 0x20)) {
                    self->mPlayerIndex = player;
                    fn_80112654(self, 1);
                }
            }
            break;
        }
        case 1:
            fn_8022FF8C(self->mPlayerIndex, &rect, self->mLayer, self->mId, 1, 0);
            if (fn_80388CAC(self->mPlayerIndex, self->mId)) {
                self->mPlayerIndex = -1;
                fn_80112654(self, 0);
            }
            break;
        case 3:
            if (fn_801D208C(&self->mAnim) && self->mAnim.mIndex == 10) {
                fn_801D22DC(&self->mAnim, 0, 2, 0);
                fn_801D1F14(&self->mAnim, 0.0f);
            }
            break;
        case 4:
            if (fn_801D208C(&self->mAnim) && self->mAnim.mIndex == 10) {
                fn_801D22DC(&self->mAnim, 0, 2, 0);
                fn_801D1F14(&self->mAnim, 0.0f);
            }
            break;
        case 12: {
            self->mAngle += 0.04f;
            fn_801CD950(&self->mSpeed, 2.0f, 0.05f);

            s16 angle = atan2Angle(self->mGoal.x - self->mPos.x, self->mGoal.y - self->mPos.y);
            self->mVelocity.x = self->mSpeed * getSin(angle);
            self->mVelocity.y = self->mSpeed * getCos(angle);

            s32 distX = fn_801CD950(&self->mPos.x, self->mGoal.x, self->mVelocity.x);
            s32 distY = fn_801CD950(&self->mPos.y, self->mGoal.y, self->mVelocity.y);
            fn_801CD950(&self->mScale, 0.05f, -0.005f);
            if (isAtGoal(distX, distY)) {
                fn_80112654(self, 13);
            }
            break;
        }
        case 13:
            fn_801CD950(&self->mScale, 0.0f, -0.02f);
            break;
        case 15:
            self->unk_0x11D = 0;
            break;
    }

    fn_801D1C18(&self->mAnim);
    if (self->unk_0x230) {
        fn_80112AE8(self);
    }
}
#pragma cplusplus reset
