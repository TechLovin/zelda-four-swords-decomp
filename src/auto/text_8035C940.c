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
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mFlags;
} JPABaseEmitter;

typedef struct UnkTarget_8035C940 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x240 - 0x234];
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x254 - 0x244];
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258; /* step of 0x240 */
    /* 0x25C */ f32 unk_0x25C; /* step of 0x254 */
} UnkTarget_8035C940;

typedef struct UnkClass_8035E394 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x234 - 0x11D];
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0x23C - 0x238];
    /* 0x23C */ s32 mTargetId;
    /* 0x240 */ u8 unk_0x240[0x244 - 0x240];
    /* 0x244 */ s32 mStepTimer;
    /* 0x248 */ s32 mStepValue;
    /* 0x24C */ s32 mStepIndex;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254[0x274 - 0x254];
    /* 0x274 */ JPABaseEmitter* mEmitter1;
    /* 0x278 */ JPABaseEmitter* mEmitter2;
} UnkClass_8035E394;

extern const s32 lbl_80472730[6];
extern const f32 lbl_80542910; /* 1.5f */
extern const f32 lbl_80542914; /* 350.0f */
extern const f32 lbl_80542918; /* 1765.0f */
extern const f32 lbl_8054291C; /* 130.0f */
extern const f32 lbl_80542920; /* 125.0f */
extern const f32 lbl_80542924; /* 1781.0f */
extern const f32 lbl_80542928; /* 100.0f */
extern const f32 lbl_8054292C; /* 110.0f */

u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
u8 fn_8035C15C(UnkClass_8035E394* self, s32 sequence);
void fn_8035C1C4(UnkClass_8035E394* self, s32 sequence, s32 arg2);

static inline void deleteEmitter(JPABaseEmitter** emitter) {
    JPABaseEmitter* e = *emitter;
    if (e != NULL) {
        e->mFlags |= 1;
        e->unk_0x24 = 1;
        *emitter = NULL;
    }
}

static inline void setTargetState(UnkTarget_8035C940* target, s32 state) {
    target->mState = state;
    if (target->mState == 5) {
        target->unk_0x258 = (lbl_80542918 - target->unk_0x240) / lbl_8054291C;
        target->unk_0x25C = (target->unk_0x254 - lbl_80542920) / lbl_8054291C;
    } else {
        target->unk_0x258 = (lbl_80542924 - target->unk_0x240) / lbl_80542928;
        target->unk_0x25C = (target->unk_0x254 - lbl_8054292C) / lbl_80542928;
    }
}

void fn_8035C940(UnkClass_8035E394* self) {
    if (self->mEmitter1 != NULL) {
        fn_8013CB44(self->mEmitter1, &self->mPos, -1, -1, 1);
    }
    if (self->mEmitter2 != NULL) {
        fn_8013CB44(self->mEmitter2, &self->mPos, -1, -1, 1);
    }
    if (fn_8035C15C(self, 10) == TRUE) {
        fn_8035C1C4(self, 10, lbl_80472730[self->mParams & 7]);
    }
    if (self->unk_0x234 == 0) {
        self->mPos.z += lbl_80542910;
        if (self->mPos.z >= lbl_80542914) {
            if ((self->mParams & 7) == 0) {
                UnkTarget_8035C940* target = fn_801F666C(fn_801F856C(), self->mTargetId);
                if (target != NULL) {
                    setTargetState(target, 5);
                }
            }
            deleteEmitter(&self->mEmitter1);
            deleteEmitter(&self->mEmitter2);
            self->unk_0x11C = 0;
        }
    }
}
