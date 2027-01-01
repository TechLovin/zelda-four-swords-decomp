// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct Box2f {
    /* 0x0 */ f32 minX;
    /* 0x4 */ f32 minY;
    /* 0x8 */ f32 maxX;
    /* 0xC */ f32 maxY;
} Box2f; // size 0x10

typedef struct UnkAnim {
    /* 0x0 */ u8 unk_0x0[0x4];
} UnkAnim; // size unknown

typedef struct UnkEffect {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mStatus;
} UnkEffect;

#pragma cplusplus on

class Actor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Box2f unk_0x060; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x234 - 0x70];
    /* 0x234 */ s32 mState;
    /* 0x238 */ u8 unk_0x238[0x254 - 0x238];
    /* 0x254 */ UnkEffect* unk_0x254;
    /* 0x258 */ UnkEffect* unk_0x258;
    /* 0x25C */ UnkAnim mAnim;
};

struct UnkStruct_801186B0 {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
    /* 0x2 */ u8 unk_0x2;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
};

struct UnkStruct_80119E5C;

struct UnkStruct_801902C0 {
    /* 0x000 */ u8 unk_0x000[0x7A8];
    /* 0x7A8 */ u8 unk_0x7A8;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
};

struct UnkStruct_8053AB10_30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x28C - 0x285];
    /* 0x28C */ f32 unk_0x28C;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053C7B8;
extern const f32 lbl_8053C7D0;
extern const f32 lbl_8053C7D4;

void fn_8010DF78(Actor* self);
BOOL fn_801186B0(UnkStruct_801186B0* self, s32 arg1);
void fn_8011888C(UnkStruct_801186B0* self, Actor* actor);
UnkStruct_801186B0* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_80119998(UnkStruct_80119E5C* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
UnkStruct_80119E5C* fn_80119DD0(void); /* returns a lazily constructed singleton */
void fn_8011A4BC(Actor* self);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
UnkStruct_801902C0* fn_801902C0(void);
void fn_801D1C18(UnkAnim* anim);
s32 fn_8023AF14(const Box2f* box, s32 layer, f32 arg2, u8 arg3); /* index of the player in the box, or -1 */
}

static inline void Box2f_moveX(Box2f* box, f32 x) {
    box->minX += x;
    box->maxX += x;
}

static inline void Box2f_moveY(Box2f* box, f32 y) {
    box->minY += y;
    box->maxY += y;
}

static inline void Actor_getBox(const Actor* self, Box2f* box) {
    box->minX = self->unk_0x060.minX;
    box->minY = self->unk_0x060.minY;
    box->maxX = self->unk_0x060.maxX;
    box->maxY = self->unk_0x060.maxY;
    box->minX += self->mPos.x;
    box->maxX += self->mPos.x;
    box->minY += self->mPos.y;
    box->maxY += self->mPos.y;
}

static inline void UnkStruct_801902C0_setUnk7A8(UnkStruct_801902C0* self, u8 value) {
    self->unk_0x7A8 = value;
}

static inline void UnkEffect_stop(UnkEffect* self) {
    self->mStatus |= 1;
    self->unk_0x24 = 1;
}

static inline u8 isPlayerBitSet(s32 index) {
    u8 result;

    if (index < 0) {
        return FALSE;
    }
    result = TRUE;
    if (!(lbl_8053AAF8->unk_0x82 & (u8)(1 << index))) {
        result = FALSE;
    }
    return result;
}

static inline BOOL setUnk28C(f32 value) {
    UnkStruct_8053AB10_30* self = lbl_8053AB10->unk_0x30;
    u8 result = FALSE;

    if (self->unk_0x284 == 0) {
        self->unk_0x284 = result = TRUE;
        self->unk_0x28C = value;
    }
    return result;
}

extern "C" void fn_8011AD50(Actor* self) {
    fn_8010DF78(self);
    UnkStruct_801902C0_setUnk7A8(fn_801902C0(), 1);

    switch (self->mState) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            if (self->unkVirtual_0x34()) {
                if (self->unk_0x254 == NULL) {
                    self->unk_0x254 = fn_8013CC50(self->mLayer, &self->mPos, 0x111, 0, 0, NULL, NULL, 1, lbl_8053C7B8);
                }
                if (self->unk_0x258 == NULL) {
                    self->unk_0x258 = fn_8013CC50(self->mLayer, &self->mPos, 0x112, 0, 0, NULL, NULL, 1, lbl_8053C7B8);
                }
            } else {
                if (self->unk_0x254 != NULL) {
                    UnkEffect_stop(self->unk_0x254);
                    self->unk_0x254 = 0;
                }
                if (self->unk_0x258 != NULL) {
                    UnkEffect_stop(self->unk_0x258);
                    self->unk_0x258 = 0;
                }
            }
            if (!fn_8011921C()->unk_0x0) {
                Box2f box;

                Actor_getBox(self, &box);
                if (isPlayerBitSet(fn_8023AF14(&box, self->mLayer, lbl_8053C7D0, 0))) {
                    fn_8011888C(fn_8011921C(), self);
                    fn_801186B0(fn_8011921C(), 14);
                    fn_80119998(fn_80119DD0(), 180, 0, 2, 0, 1, 60, 0);
                    self->mState = 3;
                }
            }
            break;
    }

    setUnk28C(lbl_8053C7D4);
    fn_801D1C18(&self->mAnim);
    fn_8011A4BC(self);
}
