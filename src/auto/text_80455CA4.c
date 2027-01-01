// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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

typedef struct JAISound {
    /* 0x00 */ u8 unk_0x00[0x48];
    /* 0x48 */ JAISoundParamsMove mMove;
} JAISound;

typedef struct JAISoundHandle {
    /* 0x0 */ JAISound* mSound;
} JAISoundHandle;

typedef struct UnkScreenPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkScreenPos;

typedef union JAISoundID {
    u32 mId;
    u8 mBytes[4];
} JAISoundID;

typedef struct UnkSoundObject {
    /* 0x00 */ u8 unk_0x00[0x44];
    /* 0x44 */ u8 unk_0x44;
} UnkSoundObject;

typedef struct UnkStruct_8053AF80 {
    /* 0x0 */ u8 unk_0x00[0x6];
    /* 0x6 */ u8 unk_0x06;
} UnkStruct_8053AF80;

extern UnkStruct_8053AF80* lbl_8053AF80;

extern const f32 lbl_80543E68; /* 0.0f */
extern const f32 lbl_80543E6C;
extern const f32 lbl_80543E70;
extern const f32 lbl_80543E74;
extern const f32 lbl_80543E78;
extern const f32 lbl_80543E7C;
extern const f32 lbl_80543E80;

void fn_800262AC(JAISoundParamsMove* self, f32 value, u32 count); /* move volume */
void fn_800263B4(JAISoundParamsMove* self, f32 value, u32 count); /* move pan */
