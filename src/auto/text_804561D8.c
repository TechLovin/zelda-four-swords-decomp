// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

/* JSystem's JAudio2 types (names inferred from JSystem). */
struct JAISoundIDInfo {
    /* 0x0 */ u8 mSectionID;
    /* 0x1 */ u8 mGroupID;
    /* 0x2 */ u16 mWaveID;
};

struct JAISoundID {
    union {
        /* 0x0 */ u32 mFull;
        /* 0x0 */ JAISoundIDInfo mInfo;
    } mId;
}; // size 0x4

struct JASSoundParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mFxMix;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 mDolby;
}; // size 0x14

struct JAITransition {
    /* 0x00 */ f32 mIncrement;
    /* 0x04 */ f32 mTarget;
    /* 0x08 */ u32 mRemainingSteps;
}; // size 0xC

struct JAISoundParamsMove {
    /* 0x00 */ JASSoundParams mParams;
    /* 0x14 */ JAITransition mVolume;
    /* 0x20 */ JAITransition mFxMix;
    /* 0x2C */ JAITransition mPitch;
    /* 0x38 */ JAITransition mPan;
    /* 0x44 */ JAITransition mDolby;
}; // size 0x50

struct JAISound {
    /* 0x00 */ u8 unk_0x00[0x48];
    /* 0x48 */ JAISoundParamsMove mMove;
};

struct JAISoundHandle {
    bool isSoundAttached() const { return mSound != 0; }
    JAISound* operator->() const { return mSound; }

    /* 0x0 */ JAISound* mSound;
}; // size 0x4

struct JAUSoundObject {
    /* 0x00 */ u8 unk_0x00[0x44];
    /* 0x44 */ u8 unk_0x44;
};

struct UnkStruct_8053AF80 {
    /* 0x00 */ u8 unk_0x00[0x6];
    /* 0x06 */ u8 unk_0x06;
};

extern "C" {
extern UnkStruct_8053AF80* lbl_8053AF80;
extern const f32 lbl_80543E68; /* 0.0f */
extern const f32 lbl_80543E6C;
extern const f32 lbl_80543E70; /* 1.0f */
extern const f32 lbl_80543E80;
extern const f32 lbl_80543E84;

void fn_800262AC(JAISoundParamsMove* self, f32 value, u32 count); /* JAISoundParamsMove::moveVolume */
void fn_800263B4(JAISoundParamsMove* self, f32 value, u32 count);
JAISoundHandle* fn_80456334(JAUSoundObject* self, JAISoundID id, u32 fadeTime);
}

extern "C" void fn_804561D8(JAUSoundObject* self, JAISoundID id, u8 position, u32 fadeTime, u8 arg4) {
    f32 pan;
    f32 volume;

    self->unk_0x44 = arg4;
    JAISoundID soundID = id;
    JAISoundHandle* handle = fn_80456334(self, soundID, fadeTime);

    if (handle->isSoundAttached()) {
        switch (position) {
        case 0:
        case 1:
            pan = lbl_80543E84;
            volume = lbl_80543E6C;
            break;
        case 2:
            pan = lbl_80543E70;
            volume = lbl_80543E6C;
            break;
        case 3:
            pan = lbl_80543E68;
            volume = lbl_80543E6C;
            break;
        case 4:
        default:
            pan = lbl_80543E84;
            volume = lbl_80543E68;
            break;
        }

        fn_800263B4(&(*handle)->mMove, pan, 0);
        if (arg4) {
            fn_800262AC(&(*handle)->mMove, lbl_80543E70, 0);
        } else {
            fn_800262AC(&(*handle)->mMove, volume, 0);
        }

        if (self->unk_0x44 != 1) {
            if (lbl_8053AF80->unk_0x06 == 1) {
                fn_800262AC(&(*handle)->mMove, lbl_80543E80, 0);
            } else {
                fn_800262AC(&(*handle)->mMove, volume, 0);
            }
        }
    }
}
