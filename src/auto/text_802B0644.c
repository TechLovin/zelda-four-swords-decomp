// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mStatus;
} JPABaseEmitter;

#pragma cplusplus on

struct UnkActor {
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

    /* 0x000 vtable */
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x230 - 0x70];
    /* 0x230 */ s32 mState;
    /* 0x234 */ JPABaseEmitter* unk_0x234;
    /* 0x238 */ JPABaseEmitter* unk_0x238;
    /* 0x23C */ JPABaseEmitter* unk_0x23C;
    /* 0x240 */ JPABaseEmitter* unk_0x240;
    /* 0x244 */ JPABaseEmitter* unk_0x244;
    /* 0x248 */ s32 mSwitches[3];
    /* 0x254 */ s32 unk_0x254; // 1 while active
};

extern "C" {
extern const f32 lbl_805409A0; // 1.0f
extern const f32 lbl_805409A4; // -1.0f
extern const f32 lbl_805409A8; // -56.0f
extern const f32 lbl_805409AC; // 56.0f

JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2B20(UnkActor* self, s32 arg1);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void becomeInvalidEmitter(JPABaseEmitter* emitter) {
    emitter->mStatus |= 1;
    emitter->mMaxFrame = 1;
}

static inline void deleteEmitter(JPABaseEmitter** emitter) {
    if (*emitter != NULL) {
        becomeInvalidEmitter(*emitter);
        *emitter = 0;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802B0644(UnkActor* self) {
    switch (self->mState) {
    case 0:
        if (self->unkVirtual_0x34() || fn_802D800C(fn_802D6A9C(), self->mSwitches[0]) ||
            fn_802D800C(fn_802D6A9C(), self->mSwitches[1]) || fn_802D800C(fn_802D6A9C(), self->mSwitches[2])) {
            self->unk_0x254 = 1;
            if (self->unk_0x238 == NULL) {
                self->unk_0x238 = fn_8013CC50(self->mLayer, &self->mPos, 0xBE, 0, 0, NULL, NULL, 1, lbl_805409A0);
            }
            if (self->unk_0x23C == NULL) {
                self->unk_0x23C = fn_8013CC50(self->mLayer, &self->mPos, 0xBF, 0, 0, NULL, NULL, 1, lbl_805409A0);
            }
            if (self->unk_0x240 == NULL) {
                self->unk_0x240 = fn_8013CC50(self->mLayer, &self->mPos, 0xC0, 0, 0, NULL, NULL, 1, lbl_805409A0);
            }
            if (self->unk_0x234 == NULL) {
                self->unk_0x234 = fn_8013CC50(self->mLayer, &self->mPos, 0xBD, 0, 0, NULL, NULL, 1, lbl_805409A0);
            }
            if (self->unk_0x244 == NULL) {
                self->unk_0x244 = fn_8013CC50(self->mLayer, &self->mPos, 0x54A, 0, 0, NULL, NULL, 1, lbl_805409A0);
            }
            fn_801F0E34(self, 0x30005, 0);
            fn_801F0E34(self, 0x30023, 0);
            self->mState = 1;
        }
        break;
    case 1:
        if (!self->unkVirtual_0x34() && !fn_802D800C(fn_802D6A9C(), self->mSwitches[0]) &&
            !fn_802D800C(fn_802D6A9C(), self->mSwitches[1]) && !fn_802D800C(fn_802D6A9C(), self->mSwitches[2])) {
            self->unk_0x254 = 0;
            deleteEmitter(&self->unk_0x238);
            deleteEmitter(&self->unk_0x23C);
            deleteEmitter(&self->unk_0x240);
            deleteEmitter(&self->unk_0x234);
            deleteEmitter(&self->unk_0x244);
            UnkRect_set(&self->unk_0x060, lbl_805409A0, lbl_805409A0, lbl_805409A4, lbl_805409A4);
            self->mState = 0;
        } else {
            UnkRect_set(&self->unk_0x060, lbl_805409A8, lbl_805409A8, lbl_805409AC, lbl_805409AC);
            fn_801F2B20(self, 0);
        }
        break;
    }
}
#pragma cplusplus reset
