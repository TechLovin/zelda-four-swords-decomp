// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct JPAEmitterManager;
struct JPABaseEmitter;

struct Vec3f {
    Vec3f() {}
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

/* Same actor as in text_8014CFBC.c */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x060[4];
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ s16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0xB0 - 0x96];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x230 - 0xB4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x24C - 0x238];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x27C - 0x250];
    /* 0x27C */ f32 unk_0x27C; // effect scale
    /* 0x280 */ u8 unk_0x280[0x294 - 0x280];
    /* 0x294 */ JPABaseEmitter* unk_0x294;
    /* 0x298 */ JPABaseEmitter* unk_0x298;
} UnkActor;

extern "C" {
extern void* lbl_8053AAF8;
extern void* lbl_8053AC98;
extern s32 lbl_8049F760[9];
extern const f32 lbl_8053D128; // 0.0f
extern const f32 lbl_8053D130;
extern const f32 lbl_8053D134; // 8.0f
extern const f32 lbl_8053D174; // 2.0f
extern const f32 lbl_8053D17C; // 16.0f
extern const f32 lbl_8053D180;
extern const f32 lbl_8053D184;
extern const f32 lbl_8053D188;
extern const f32 lbl_8053D1A4; // 4.0f

void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
void fn_80134DE4(void* self, s32 arg1, s32 arg2);
UnkStruct_8053AB10_0x28* fn_8013C824(void);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_8014D330(UnkActor* self);
void fn_8014D868(UnkActor* self, const Vec3f* pos);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_8029EDB8(void* arg0, const Vec3f* pos, s32 arg2, s32 layer, Vec3f* outPos);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
}

static inline u8 breakTile(const Vec3f& pos, s32 layer, Vec3f* outPos) {
    return fn_8029EDB8(lbl_8053AC98, &pos, 0, layer, outPos);
}

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline s32 UnkActor_getParams(const UnkActor* self) {
    return self->mParams;
}

void fn_8014D330(UnkActor* self) {
    Vec3f outPos;
    s32 i;
    s32 j;

    self->mVelocity.x = self->mVelocity.y = self->mVelocity.z = lbl_8053D128;
    self->unk_0x0B0 = 0;
    fn_802D79E8(fn_802D6A9C(), self->mLayer, 0, lbl_8053D1A4, lbl_8053D128);
    fn_80134DE4(lbl_8053AAF8, 1, 0);
    self->unk_0x094 = 1;

    if (self->mParams == 8 || self->mParams == 9) {
        self->unk_0x27C = lbl_8053D174;
    }

    if (self->unk_0x294 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, self->unk_0x294);
        self->unk_0x294 = 0;
    }
    if (self->unk_0x298 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, self->unk_0x298);
        self->unk_0x298 = 0;
    }

    fn_8013CC50(self->mLayer, &self->mPos, 0x59, 1, 1, NULL, NULL, 1, self->unk_0x27C);
    fn_8013CC50(self->mLayer, &self->mPos, 0x5A, 1, 1, NULL, NULL, 1, self->unk_0x27C);
    fn_8013CC50(self->mLayer, &self->mPos, 0x5B, 1, 1, NULL, NULL, 1, self->unk_0x27C);
    if (self->mParams == 8 || self->mParams == 9) {
        fn_8013CC50(self->mLayer, &self->mPos, 0x5C, 1, 1, NULL, NULL, 1, lbl_8053D130);
    }
    fn_801F0E34(self, 0x30001, 0);

    self->unk_0x24C = 0;
    self->unk_0x234 = lbl_8049F760[self->unk_0x24C];

    outPos.x = outPos.y = outPos.z = lbl_8053D128;

    if (UnkActor_getParams(self) != 7 && UnkActor_getParams(self) != 13 && UnkActor_getParams(self) != 11) {
        self->unk_0x060[0] = lbl_8053D180;
        self->unk_0x060[1] = lbl_8053D180;
        self->unk_0x060[2] = lbl_8053D17C;
        self->unk_0x060[3] = lbl_8053D17C;
        if (UnkActor_getParams(self) == 8 || UnkActor_getParams(self) == 9) {
            self->unk_0x060[0] = lbl_8053D184;
            self->unk_0x060[1] = lbl_8053D184;
            self->unk_0x060[2] = lbl_8053D188;
            self->unk_0x060[3] = lbl_8053D188;
        }
    }

    if (self->mParams != 12) {
        if (self->mParams != 8 && self->mParams != 9) {
            if (fn_8029EDB8(lbl_8053AC98, &self->mPos, 0, self->mLayer, &outPos) == TRUE) {
                fn_8014D868(self, &outPos);
            }
        } else {
            // the four tiles around the actor
            for (i = 0; i < 2; i++) {
                f32 offsetX = lbl_8053D17C * i;

                for (j = 0; j < 2; j++) {
                    Vec3f pos;

                    Vec3f_set(&pos, self->mPos.x - lbl_8053D134 + offsetX,
                              self->mPos.y - lbl_8053D134 + lbl_8053D17C * j, self->mPos.z);
                    if (fn_8029EDB8(lbl_8053AC98, &pos, 0, self->mLayer, &outPos) == TRUE) {
                        fn_8014D868(self, &outPos);
                    }
                }
            }
        }
    } else {
        fn_8029EDB8(lbl_8053AC98, &self->mPos, 0, self->mLayer, &outPos);
    }

    self->mState = 5;
}
