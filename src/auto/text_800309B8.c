/* Functions from 0x800309B8 to 0x80030B78, found by decomp-toolkit. */
#include "common.h"

/* Same struct as in text_80030BD0.c */
typedef struct JASSoundParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 unk_0x10;
} JASSoundParams; // size 0x14

/* Looks like JAudio's JASInstSense: scales a parameter by the key or the velocity of a note */
typedef struct JASInstSense {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 mTarget;
    /* 0x08 */ u8 mSource; /* 1: velocity, 2: key */
    /* 0x09 */ u8 mCenter;
    /* 0x0C */ f32 mLow;
    /* 0x10 */ f32 mHigh;
} JASInstSense;

void fn_800309B8(JASInstSense* self, s32 key, s32 velocity, JASSoundParams* params) {
    f32 value;
    s32 source = 0;

    switch (self->mSource) {
        case 1:
            source = velocity;
            break;
        case 2:
            source = key;
            break;
    }

    if (self->mCenter == 127 || self->mCenter == 0) {
        value = self->mLow + source * (self->mHigh - self->mLow) / 127.0f;
    } else if (source < self->mCenter) {
        value = self->mLow + (1.0f - self->mLow) * ((f32)source / (f32)self->mCenter);
    } else {
        value = 1.0f + (self->mHigh - 1.0f) * ((f32)(source - self->mCenter) / (f32)(127 - self->mCenter));
    }

    switch (self->mTarget) {
        case 0:
            params->mVolume *= value;
            break;
        case 1:
            params->mPitch *= value;
            break;
        case 2:
            params->mPan += value - 0.5;
            break;
        case 3:
            params->unk_0x04 += value;
            break;
        case 4:
            params->unk_0x10 += value;
            break;
    }
}

void fn_80030B64(JASInstSense* self, s32 source, s32 center, f32 low, f32 high) {
    self->mSource = source;
    self->mCenter = center;
    self->mLow = low;
    self->mHigh = high;
}
