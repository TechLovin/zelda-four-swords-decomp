// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    Vec3f() {}
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    void set(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
};

struct UnkStruct_8053AAF8;

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

/* same class as in text_800F8210.c */
struct UnkClass_800F8210 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ u8 unk_0x0C;
    /* 0x0D */ u8 mType;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ s16 unk_0x14;
    /* 0x16 */ u8 unk_0x16;
}; // size 0x18

/* same actor as in text_800FCF80.c */
struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x198 - 0x48];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u32 mFlags;
    /* 0x23C */ u8 unk_0x23C[0x257 - 0x23C];
    /* 0x257 */ u8 unk_0x257;
    /* 0x258 */ u8 unk_0x258[0x268 - 0x258];
    /* 0x268 */ u32 unk_0x268;
    /* 0x26C */ u8 unk_0x26C[0x290 - 0x26C];
    /* 0x290 */ UnkClass_800F8210 unk_0x290;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053BFA8;     /* 8.0f */
extern const f32 lbl_8053BFAC;     /* 0.0f */
extern const f32 lbl_8053BFC0;     /* 0.3f */
extern const f32 lbl_8053BFC4;
extern const f32 lbl_8053BFC8;
extern const f32 lbl_8053BFCC; /* 1.0f */
extern const f32 lbl_8053BFE0;
extern const f32 lbl_8053BFFC; /* 10.0f */
extern const f32 lbl_8053C008;
extern const f32 lbl_8053C018;

void fn_800FB6E0(UnkActor* self, s32 arg1);
void fn_80134DE4(void* self, s32 arg1, s32 arg2);
void fn_8013CC50(s32 layer, const Vec3f* pos, s32 id, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 scale);
void fn_801EEC98(UnkActor* self, s32 id, u16* angle, s32* direction, f32* distance, s32* player, s32 arg6, s32 arg7);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
s32 fn_801F3D94(UnkActor* self, s32 arg1);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
void fn_802F601C(void* self, Vec3f* pos, s32 type, Vec3f* direction, f32 arg4, f32 arg5);
void fn_800FBA14(UnkActor* self);
}

static inline f32 JMASSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 JMASCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

/* fn_800F8210, inlined */
static inline void UnkClass_800F8210_start(UnkClass_800F8210* self, s32 layer, Vec3f pos, u8 type) {
    f32 strength;

    self->mPos.x = pos.x;
    self->mPos.y = pos.y;
    self->mPos.z = pos.z;
    self->unk_0x0C = 1;
    self->unk_0x10 = lbl_8053BFAC;
    self->unk_0x14 = 0;
    self->unk_0x16 = 0;
    self->mType = type;

    switch (self->mType) {
        case 0:
            strength = lbl_8053BFC0;
            break;
        case 1:
            strength = lbl_8053BFC4;
            break;
        case 2:
            strength = lbl_8053BFC8;
            break;
        default:
            strength = lbl_8053BFC0;
            break;
    }
    if (layer < 8) {
        fn_802F601C(lbl_8053AB10->unk_0x20, &self->mPos, 2, 0, strength, lbl_8053BFCC);
    }
}
#pragma cplusplus reset

#pragma cplusplus on
void fn_800FBA14(UnkActor* self) {
    f32 distance;
    s32 direction;
    s32 player;
    u16 angle;

    if (fn_801F3D94(self, 1) == 1) {
        self->mVelocity.x = lbl_8053BFAC;
        self->mVelocity.y = lbl_8053BFAC;
        self->mVelocity.z = lbl_8053BFFC;
        return;
    }
    if (self->unk_0x268 != 0) {
        self->unk_0x268 += 0x800;
        if (self->unk_0x268 < 0x8000) {
            return;
        }
        if (self->unk_0x268 > 0x10000) {
            self->unk_0x268 = 0;
        }
    }

    angle = 0;
    distance = lbl_8053BFAC;
    direction = 0;
    player = 0;
    fn_801EEC98(self, self->mId, &angle, &direction, &distance, &player, 0, 0);
    if (self->mVelocity.z > lbl_8053C008) {
        if (player >= 0) {
            self->mPos.x += JMASSin(angle);
            self->mPos.y += JMASCos(angle);
        }
    } else {
        self->mFlags &= ~1;
        self->mFlags |= 0x10;
    }

    self->mVelocity.z -= lbl_8053BFE0;
    self->mPos += self->mVelocity;
    if (self->mPos.z <= lbl_8053BFAC) {
        if (self->mFlags & 8) {
            self->unk_0x257 = 0;
            fn_800FB6E0(self, 0);
        } else {
            self->mVelocity.x = self->unk_0x257;
            self->mVelocity.y = lbl_8053C018 * self->unk_0x257;
            self->mVelocity.z = lbl_8053BFAC;
            self->mPos.z = lbl_8053BFAC;
            self->mState = 5;
            self->unk_0x234 = 25;
        }
        UnkClass_800F8210_start(&self->unk_0x290, self->mLayer, self->mPos, 1);
        fn_802D79E8(fn_802D6A9C(), self->mLayer, 0, lbl_8053BFA8, lbl_8053BFAC);
        fn_801F0E34(self, 0x4002C, 0);
        fn_80134DE4(lbl_8053AAF8, 2, 0);
        fn_8013CC50(self->mLayer, &self->mPos, 0x4E6, 0, 0, 0, 0, 1, lbl_8053BFCC);
        fn_8013CC50(self->mLayer, &self->mPos, 0x4E7, 0, 0, 0, 0, 1, lbl_8053BFCC);
        fn_8013CC50(self->mLayer, &self->mPos, 0x4E8, 0, 0, 0, 0, 1, lbl_8053BFCC);
        fn_8013CC50(self->mLayer, &self->mPos, 0x4E9, 0, 0, 0, 0, 1, lbl_8053BFCC);
    }
}
#pragma cplusplus reset
