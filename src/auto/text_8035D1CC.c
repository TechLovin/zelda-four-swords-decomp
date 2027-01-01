// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xBC];
    /* 0xBC */ u8 mColorR;
    /* 0xBD */ u8 mColorG;
    /* 0xBE */ u8 mColorB;
} JPABaseEmitter;

/* same actor as in text_8035D7BC.c */
typedef struct UnkClass_8035E394 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234; /* state timer */
    /* 0x238 */ s32 mSubState;
    /* 0x23C */ s32 mTargetId;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 mStepTimer;
    /* 0x248 */ s32 mStepValue;
    /* 0x24C */ s32 mStepIndex;
    /* 0x250 */ s32 unk_0x250; /* first sprite of the animation */
    /* 0x254 */ u8 unk_0x254[0x274 - 0x254];
    /* 0x274 */ JPABaseEmitter* mEmitter1;
    /* 0x278 */ JPABaseEmitter* mEmitter2;
} UnkClass_8035E394;

/* the direction tables defined in text_8035D7BC.c, reached from the first one */
typedef struct UnkTables_80472718 {
    /* 0x00 */ s32 unk_0x00[6];
    /* 0x18 */ s32 unk_0x18[6]; /* first sprites */
    /* 0x30 */ s16 unk_0x30[6]; /* angles */
    /* 0x3C */ s16 unk_0x3C[6]; /* effect ids */
    /* 0x48 */ s16 unk_0x48[6]; /* effect ids */
    /* 0x54 */ u8 unk_0x54[6][3]; /* emitter colors */
} UnkTables_80472718;

extern const UnkTables_80472718 lbl_80472718;
const s32 lbl_80472730[6] = { 0x1D0, 0x1E2, 0x1D6, 0x1DC, 0x1E8, 0x1EE };
const s16 lbl_80472748[6] = { -0x800, -0x1C00, -0x7800, -0x2C00, -0x6400, -0x5400 };
const u16 lbl_80472754[6] = { 0x24, 0x28, 0x20, 0x26, 0x2A, 0x22 }; /* effect ids */
const u16 lbl_80472760[6] = { 0x25, 0x29, 0x21, 0x27, 0x2B, 0x23 }; /* effect ids */
const u8 lbl_8047276C[6][3] = { /* emitter colors */
    { 0x4B, 0xFF, 0x2D }, { 0xFF, 0x41, 0x37 }, { 0x2D, 0x78, 0xFF },
    { 0xDC, 0x1E, 0xDC }, { 0xC8, 0xA0, 0x28 }, { 0x1E, 0xA0, 0xBE },
};
extern const f32 lbl_80542954;
extern const f32 lbl_80542968;
extern const f32 lbl_8054296C;
extern const f32 lbl_80542970;

u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkClass_8035E394* actor, u32 soundId, s32 arg2);
u8 fn_8035C15C(UnkClass_8035E394* self, s32 sequence);
void fn_8035C1C4(UnkClass_8035E394* self, s32 sequence, s32 arg2);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void JPABaseEmitter_setColor(JPABaseEmitter* emitter, u8 r, u8 g, u8 b) {
    emitter->mColorR = r;
    emitter->mColorG = g;
    emitter->mColorB = b;
}

static inline void updateEmitters(UnkClass_8035E394* self) {
    if (self->mEmitter1 != NULL) {
        fn_8013CB44(self->mEmitter1, &self->mPos, -1, -1, 1);
    }
    if (self->mEmitter2 != NULL) {
        fn_8013CB44(self->mEmitter2, &self->mPos, -1, -1, 1);
    }
    if (fn_8035C15C(self, 10) == TRUE) {
        fn_8035C1C4(self, 10, lbl_80472730[self->mParams & 7]);
    }
}

void fn_8035D1CC(UnkClass_8035E394* self) {
    if (self->unk_0x234 <= 0x128) {
        if (self->unk_0x234 == 0x128) {
            Vec3f savedPos;

            self->unk_0x240 = 3;
            Vec3f_copy(&savedPos, &self->mPos);
            self->mPos.z += lbl_80542968;
            fn_8013CC50(self->mLayer, &self->mPos, lbl_80472718.unk_0x3C[self->mParams & 7], 0, 0, NULL, NULL, 1, lbl_80542954);
            self->mPos.z += lbl_8054296C;
            fn_8013CC50(self->mLayer, &self->mPos, lbl_80472718.unk_0x48[self->mParams & 7], 0, 0, NULL, NULL, 1, lbl_80542954);
            Vec3f_copy(&self->mPos, &savedPos);
            fn_801F0E34(self, 0x400D9, 0);
        } else if (self->unk_0x234 < 0x100) {
            if (self->unk_0x234 == 0xFF) {
                self->unk_0x240 = 2;
                updateEmitters(self);
                self->mPos.z = lbl_80542970;
                self->mEmitter1 = fn_8013CC50(self->mLayer, &self->mPos, 0x32C, -1, -1, NULL, NULL, 1, lbl_80542954);
                self->mEmitter2 = fn_8013CC50(self->mLayer, &self->mPos, 0x184, -1, -1, NULL, NULL, 1, lbl_80542954);
                if (self->mEmitter1 != NULL) {
                    JPABaseEmitter_setColor(self->mEmitter1, lbl_8047276C[self->mParams & 7][0],
                                            lbl_8047276C[self->mParams & 7][1], lbl_8047276C[self->mParams & 7][2]);
                }
                self->mStepValue = 0;
                self->unk_0x250 = lbl_80472730[self->mParams & 7];
            } else {
                updateEmitters(self);
                if (self->mSubState == 1) {
                    self->mState = 3;
                    self->unk_0x234 = 0xA0;
                    self->mSubState = 0;
                }
            }
        }
    }
}
