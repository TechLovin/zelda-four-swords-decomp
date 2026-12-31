/* Functions from 0x800309B8 to 0x80030B78, found by decomp-toolkit. */
#include "common.h"

/* Looks like JAudio's JASInstParam as seen by the instrument effects */
typedef struct JASInstParam {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 unk_0x10;
} JASInstParam;

/* Looks like JAudio's JASInstSense: scales a parameter by the key or the velocity of a note */
typedef struct JASInstSense {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 mTarget;
    /* 0x08 */ u8 mSource; /* 1: velocity, 2: key */
    /* 0x09 */ u8 mCenter;
    /* 0x0C */ f32 mLow;
    /* 0x10 */ f32 mHigh;
} JASInstSense;

extern const f32 lbl_8053B1D0; /* 127.0f */
extern const f32 lbl_8053B1D4; /* 1.0f */
extern const f64 lbl_8053B1D8; /* 0.5 */
