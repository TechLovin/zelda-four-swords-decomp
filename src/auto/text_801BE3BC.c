// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkActor_801BE3BC {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x108 - 0x18];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateTime;
    /* 0x250 */ s32 mTimer;
    /* 0x254 */ u8 unk_0x254[0x2A8 - 0x254];
    /* 0x2A8 */ s16 mAngle;
    /* 0x2AA */ u16 unk_0x2AA;
    /* 0x2AC */ u8 mRange; /* in tiles */
    /* 0x2AD */ u8 unk_0x2AD[0x3];
    /* 0x2B0 */ s32 mStartSwitch;
    /* 0x2B4 */ s32 mStopSwitch;
} UnkActor_801BE3BC;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern f32 lbl_80534C00[];         /* atan table */
extern const f32 lbl_8053ECA4;     /* -15.0f */
extern const f32 lbl_8053ECA8;     /* 6.0f */
extern const f32 lbl_8053ECAC;     /* 10.0f */
extern const f32 lbl_8053ECB8;     /* 32768.0f / 3.1415927f */
extern const f32 lbl_8053ECBC;     /* 16.0f */
extern const f32 lbl_8053ECC0;     /* 1.0f / 32768.0f */
extern const f32 lbl_8053ECC4;     /* 0.02f */

f32 fn_80093340(const f32* table, f32 y, f32 x); /* atan2, in radians */
void fn_801BE6C4(UnkActor_801BE3BC* self, s32 state);
u8 fn_801D08B4(UnkActor_801BE3BC* self, s32 player, const Vec3f* pos, f32 range); /* is the player in range */
void fn_801F0E34(UnkActor_801BE3BC* actor, u32 soundId, s32 arg2);
Vec3f* fn_8023E724(s32 player); /* the player's position */
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);

static inline f32 getSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 getCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline u8 isSwitchOn(s32 bit) {
    return fn_802D800C(fn_802D6A9C(), bit);
}

static inline f32 absf(f32 x) {
    return __fabsf(x);
}

static inline s16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053ECB8;
}

#pragma use_lmw_stmw on
void fn_801BE3BC(UnkActor_801BE3BC* self) {
    s32 i;
    s32 target;
    s16 angle;

    if (self->mFlags & 0x2000) {
        s32 startSwitch = self->mStartSwitch;

        if (startSwitch != 0 && isSwitchOn(startSwitch)) {
            self->mFlags &= ~0x2000;
            fn_801BE6C4(self, 0);
        }
    }
    if (!(self->mFlags & 0x2000)) {
        s32 stopSwitch = self->mStopSwitch;

        if (stopSwitch != 0 && isSwitchOn(stopSwitch)) {
            self->mFlags |= 0x2000;
        }
    }
    if (self->mFlags & 0x2000) {
        fn_801BE6C4(self, 1);
        return;
    }
    if (self->unk_0x108 <= 0) {
        return;
    }

    switch (self->mState) {
    case 0:
        if (self->mStateTime >= self->mTimer) {
            fn_801BE6C4(self, 1);
        }
        break;
    case 1:
        if (!(self->mFlags & 0x2000)) {
            fn_801F0E34(self, 0x400C1, 0);
        }
        self->mAngle += 0x100;
        if (self->mStateTime >= 30) {
            target = -1;
            angle = atan2Angle(lbl_8053ECAC * getSin(self->mAngle), lbl_8053ECA8 * getCos(self->mAngle));

            for (i = 0; i < 4; i++) {
                if (fn_801D08B4(self, i, &self->mPos, lbl_8053ECBC * self->mRange)) {
                    f32 dy = fn_8023E724(i)->y - (lbl_8053ECA4 + self->mPos.y);
                    f32 dx = fn_8023E724(i)->x - self->mPos.x;

                    if (lbl_8053ECC0 * absf((s16)(angle - atan2Angle(dx, dy))) <= lbl_8053ECC4) {
                        target = i;
                        break;
                    }
                }
            }
            if (target >= 0) {
                fn_801BE6C4(self, 2);
            }
        }
        break;
    case 2:
        if (self->mStateTime >= 15) {
            fn_801BE6C4(self, 3);
        }
        break;
    case 3:
        if (self->mStateTime >= self->mTimer) {
            fn_801BE6C4(self, 1);
        }
        break;
    }
}
