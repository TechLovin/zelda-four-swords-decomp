// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
struct AnimPlayer;
struct JPAEmitterManager;

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
        return *this;
    }

    Vec3f(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    Vec3f operator-() const { return Vec3f(-x, -y, -z); }

    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
};

struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xF4];
    /* 0xF4 */ u32 mFlags;
};

// Same actor as in text_8010D55C.c, built by fn_8010D7A0
struct UnkActor_8010C294 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0xC8 - 0x48];
    /* 0x0C8 */ s32 unk_0x0C8;
    /* 0x0CC */ u8 unk_0x0CC[0xD8 - 0xCC];
    /* 0x0D8 */ s32 unk_0x0D8;
    /* 0x0DC */ u8 unk_0x0DC[0x100 - 0xDC];
    /* 0x100 */ JPABaseEmitter* unk_0x100;
    /* 0x104 */ JPABaseEmitter* unk_0x104;
    /* 0x108 */ u8 unk_0x108[0x198 - 0x108];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ u16 mAngle; // towards the nearest player
    /* 0x232 */ u8 unk_0x232[0x234 - 0x232];
    /* 0x234 */ s32 mContent; // 1: key, otherwise a rupee
    /* 0x238 */ u32 mState;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x254 - 0x250];
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ u8 unk_0x268[0x270 - 0x268];
    /* 0x270 */ f32 unk_0x270; // 0x260 when it broke: picks the rupee
    /* 0x274 */ u8 mAnim[0x2AD - 0x274]; // starts with an AnimPlayer
    /* 0x2AD */ u8 unk_0x2AD;
    /* 0x2AE */ u8 unk_0x2AE;
    /* 0x2AF */ u8 unk_0x2AF; // below 0x2AE
    /* 0x2B0 */ u8 unk_0x2B0[0x374 - 0x2B0];
    /* 0x374 */ JPABaseEmitter* unk_0x374;
    /* 0x378 */ JPABaseEmitter* unk_0x378;
    /* 0x37C */ JPABaseEmitter* unk_0x37C;
};

extern "C" {
extern const s32 lbl_80464328[3]; /* parameters of the rupees */
extern const f32 lbl_8053C490;    /* 0.0f */
extern const f32 lbl_8053C494;    /* 1.5f */
extern const f32 lbl_8053C4A0;    /* 16.0f */
extern const f32 lbl_8053C4A4;    /* 2.0f */
extern const f32 lbl_8053C4A8;    /* 1.4f */
extern const f32 lbl_8053C4D4;    /* 1.0f */
extern const f32 lbl_8053C4D8;    /* 4.0f */
extern const f32 lbl_8053C4DC;    /* -0.1f */

void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
UnkStruct_8053AB10_0x28* fn_8013C824(void);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801EEC98(UnkActor_8010C294* self, s32 id, u16* angle, s32* direction, f32* distance, s32* player, s32 arg6, s32 arg7);
void fn_801F0D20(UnkActor_8010C294* self, u32 soundId);
void fn_801F0E34(UnkActor_8010C294* self, u32 soundId, s32 arg2);
void fn_801F3668(UnkActor_8010C294* self);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F8544(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 layer, s32 arg2, f32 arg3, f32 arg4);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" s32 fn_8010C294(UnkActor_8010C294* self, u32 state) {
    switch (state) {
    case 0:
        break;
    case 1:
        self->unk_0x24C = 0;
        self->unk_0x254 = 5;
        break;
    case 2: {
        f32 distance;
        s32 player;
        s32 direction;
        u16 angle;

        self->unk_0x248 = 0;
        self->unk_0x24C = 0;
        angle = 0;
        direction = 0;
        player = 0;
        distance = lbl_8053C490;
        fn_801EEC98(self, self->mId, &angle, &direction, &distance, &player, self->unk_0x23C, 2);
        self->mAngle = angle;
        break;
    }
    case 3:
        self->unk_0x2AE = 0;
        self->unk_0x2AF = 0;
        self->unk_0x2AD = 0;
        break;
    case 4:
        self->unk_0x264 = lbl_8053C494;
        if (self->unk_0x258 > 0 && self->unk_0x25C > 0) {
            u8 index = self->unk_0x25C;
            if (index < self->unk_0x2AE) {
                self->unk_0x2AF = index;
            }
        }
        break;
    case 5:
        self->mVelocity = -self->mVelocity;
        self->mVelocity.z = lbl_8053C4D4;
        fn_802D79E8(fn_802D6A9C(), self->mLayer, 0, lbl_8053C4D8, lbl_8053C490);
        if (self->unk_0x374 != 0) {
            self->unk_0x374->mFlags |= 1;
        }
        break;
    case 6:
        self->unk_0x264 = lbl_8053C490;
        self->unk_0x244 = 0;
        break;
    case 7:
        self->unk_0x248 = 0;
        break;
    case 8:
        self->unk_0x23C = self->unk_0x0C8;
        self->unk_0x264 = lbl_8053C490;
        self->mVelocity.set(lbl_8053C490, lbl_8053C490, lbl_8053C490);
        break;
    case 9:
        break;
    case 10:
        self->mVelocity.x *= lbl_8053C4DC;
        self->mVelocity.y *= lbl_8053C4DC;
        self->mVelocity.z = lbl_8053C490;
        self->unk_0x0D8 = 0;
        fn_801D22DC((AnimPlayer*)self->mAnim, 1, 0, 0);
        if (self->mLayer == 0) {
            self->unk_0x378 = fn_8013CC50(self->mLayer, &self->mPos, 0x93, 0, -1, 0, 0, 1, self->unk_0x260);
            self->unk_0x37C = fn_8013CC50(self->mLayer, &self->mPos, 0x94, 1, 0, 0, 0, 1, self->unk_0x260);
        }
        break;
    case 11:
        break;
    case 12: {
        if (self->unk_0x100 != 0) {
            JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
            fn_800EC240(manager, self->unk_0x100);
            self->unk_0x100 = 0;
        }
        if (self->unk_0x104 != 0) {
            JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
            fn_800EC240(manager, self->unk_0x104);
            self->unk_0x104 = 0;
        }
        if (self->unk_0x374 != 0) {
            self->unk_0x374->mFlags |= 1;
        }

        Vec3f pos(self->mPos);
        pos.y -= lbl_8053C4A0 * self->unk_0x260;
        fn_8013CC50(self->mLayer, &pos, 0x44A, 0, 1, 0, 0, 1, self->unk_0x260);
        fn_8013CC50(self->mLayer, &pos, 0x44B, 0, 1, 0, 0, 1, self->unk_0x260);
        fn_8013CC50(self->mLayer, &pos, 0x44C, 0, 1, 0, 0, 1, self->unk_0x260);
        fn_801F0E34(self, 0x50077, 0);
        self->unk_0x270 = self->unk_0x260;
        break;
    }
    case 13:
        self->mVelocity.set(lbl_8053C490, lbl_8053C490, lbl_8053C490);
        self->mPos.z = lbl_8053C490;
        switch (self->mContent) {
        case 1:
            fn_801F0D20(self, 3);
            fn_801F9484(fn_801F856C(), 'KEY0', self->mLayer, &self->mPos, 0x60000000, -1, -1);
            break;
        case 0:
        default: {
            s32 type = 0;
            if (self->unk_0x270 >= lbl_8053C4A4) {
                type = 2;
            } else if (self->unk_0x270 >= lbl_8053C4A8) {
                type = 1;
            }
            if (self->unk_0x258 >= 1) {
                type = 1;
            }
            for (s32 i = 0; i < 1; i++) {
                s32 id = fn_801F8544(fn_801F856C(), 'RUPY', self->mLayer, &self->mPos, lbl_80464328[type]);
                if (id >= 0) {
                    fn_801F666C(fn_801F856C(), id);
                }
            }
            break;
        }
        }
        fn_801F3668(self);
        break;
    }
    self->mState = state;
    fn_801D1F14((AnimPlayer*)self->mAnim, lbl_8053C490);
    return 1;
}
#pragma cplusplus reset
