// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

/* JSystem's JAudio2 types (names inferred from JSystem). */
class JAISoundID {
public:
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }
    operator u32() const { return mId; }

    /* 0x0 */ u32 mId;
}; // size 0x4

struct JAISoundParamsMove;

struct JAISound {
    /* 0x00 */ u8 unk_0x00[0x18];
    /* 0x18 */ JAISoundID mSoundID;
    /* 0x1C */ u8 unk_0x1C[0x2C];
    /* 0x48 */ u8 mMove[0x50]; /* JAISoundParamsMove */
}; // size 0x98

struct JAISoundHandle {
    bool isSoundAttached() const { return mSound != 0; }
    JAISound* operator->() const { return mSound; }

    /* 0x0 */ JAISound* mSound;
}; // size 0x4

class JAISoundStarter {
public:
    /* 0x08 */ virtual ~JAISoundStarter();
    /* 0x0C */ virtual bool startSound(JAISoundID id, JAISoundHandle* handle, const void* position);
};

struct UnkSoundPlayer {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ u8 unk_0x04;
    /* 0x05 */ u8 unk_0x05;
    /* 0x06 */ u8 unk_0x06[0x2A];
    /* 0x30 */ JAISoundStarter* mStarter;
    /* 0x34 */ u8 unk_0x34[0x1C];
    /* 0x50 */ f32 mVolume;
    /* 0x54 */ u8 unk_0x54[0x30];
    /* 0x84 */ JAISoundHandle mHandle;
};

extern "C" void fn_800262AC(JAISoundParamsMove* self, f32 value, u32 count); /* JAISoundParamsMove::moveVolume */

extern "C" void fn_80458F04(UnkSoundPlayer* self, u32 id) {
    if (self->unk_0x04 == 0) {
        if (self->unk_0x05 == 1 && self->mHandle.isSoundAttached() && id == self->mHandle->mSoundID) {
            return;
        }
        self->mStarter->startSound(id, &self->mHandle, 0);
        if (self->mHandle.isSoundAttached()) {
            fn_800262AC((JAISoundParamsMove*)self->mHandle->mMove, self->mVolume, 0);
        }
    }
}
#pragma cplusplus reset
