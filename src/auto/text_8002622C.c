/* Functions from 0x8002622C to 0x8002648C, found by decomp-toolkit. */
#include "common.h"

/* JAISoundInfo: abstract, one global instance */
typedef struct JAISoundInfo {
    /* 0x0 */ void* vtable;
} JAISoundInfo;

typedef struct JASSoundParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mFxMix;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 mDolby;
} JASSoundParams; /* size: 0x14 */

typedef struct JAISoundParamTransition {
    /* 0x0 */ f32 mStep;
    /* 0x4 */ f32 mTarget;
    /* 0x8 */ u32 mCount;
} JAISoundParamTransition; /* size: 0xC */

typedef struct JAISoundParamsMove {
    /* 0x00 */ JASSoundParams mParams;
    /* 0x14 */ JAISoundParamTransition mVolume;
    /* 0x20 */ JAISoundParamTransition mPitch;
    /* 0x2C */ JAISoundParamTransition mFxMix;
    /* 0x38 */ JAISoundParamTransition mPan;
    /* 0x44 */ JAISoundParamTransition mDolby;
} JAISoundParamsMove; /* size: 0x50 */

extern u8 lbl_80491808[];           /* JAISoundInfo vtable */
extern JAISoundInfo* lbl_8053A294;  /* JAISoundInfo global instance */

/* JAISoundStarter (name inferred from JAudio2's file order): abstract, one global instance */
typedef struct JAISoundStarter {
    /* 0x0 */ void* vtable;
} JAISoundStarter;

extern u8 lbl_80491830[];             /* JAISoundStarter vtable */
extern JAISoundStarter* lbl_8053A2A0; /* JAISoundStarter global instance */

void dtor_80084580(void* ptr); /* operator delete */

static inline void JAISoundParamTransition_set(JAISoundParamTransition* self, f32 target, f32 start, u32 count) {
    self->mCount = count;
    self->mStep = (target - start) / self->mCount;
    self->mTarget = target;
}

JAISoundInfo* fn_8002622C(JAISoundInfo* self, u8 setInstance) {
    if (setInstance) {
        lbl_8053A294 = self;
    }
    self->vtable = lbl_80491808;
    return self;
}

JAISoundInfo* fn_80026248(JAISoundInfo* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80491808;
        if (self != NULL && lbl_8053A294 == self) {
            lbl_8053A294 = NULL;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_800262AC(JAISoundParamsMove* self, f32 value, u32 count) {
    if (count == 0) {
        self->mParams.mVolume = value;
        self->mVolume.mCount = 0;
    } else {
        JAISoundParamTransition_set(&self->mVolume, value, self->mParams.mVolume, count);
    }
}

void fn_80026304(JAISoundParamsMove* self, f32 value, u32 count) {
    if (count == 0) {
        self->mParams.mPitch = value;
        self->mPitch.mCount = 0;
    } else {
        JAISoundParamTransition_set(&self->mPitch, value, self->mParams.mPitch, count);
    }
}

void fn_8002635C(JAISoundParamsMove* self, f32 value, u32 count) {
    if (count == 0) {
        self->mParams.mFxMix = value;
        self->mFxMix.mCount = 0;
    } else {
        JAISoundParamTransition_set(&self->mFxMix, value, self->mParams.mFxMix, count);
    }
}

void fn_800263B4(JAISoundParamsMove* self, f32 value, u32 count) {
    if (count == 0) {
        self->mParams.mPan = value;
        self->mPan.mCount = 0;
    } else {
        JAISoundParamTransition_set(&self->mPan, value, self->mParams.mPan, count);
    }
}

JAISoundStarter* fn_8002640C(JAISoundStarter* self, u8 setInstance) {
    if (setInstance) {
        lbl_8053A2A0 = self;
    }
    self->vtable = lbl_80491830;
    return self;
}

JAISoundStarter* fn_80026428(JAISoundStarter* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80491830;
        if (self != NULL && lbl_8053A2A0 == self) {
            lbl_8053A2A0 = NULL;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

