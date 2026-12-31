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

class JAISoundID {
public:
    JAISoundID(u32 id) { mId.mFull = id; }
    JAISoundID(const JAISoundID& other) { mId.mFull = other.mId.mFull; }
    operator u32() const { return mId.mFull; }

    union {
        /* 0x0 */ u32 mFull;
        /* 0x0 */ JAISoundIDInfo mInfo;
    } mId;
}; // size 0x4

struct JASTrack;

class JAISound {
public:
    /* 0x0 vtable */
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual JASTrack* getTrack();
};

struct JAISoundHandle {
    bool isSoundAttached() const { return mSound != 0; }
    JAISound* operator->() const { return mSound; }

    /* 0x0 */ JAISound* mSound;
}; // size 0x4

class UnkSoundObject {
public:
    /* 0x0 */ JAISoundHandle* mHandles;
    /* 0x4 */ u32 mNumHandles;
    /* 0x8 vtable */
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual JAISoundHandle* startSound(JAISoundID id);
};

struct UnkSoundPlayer;

extern "C" {
extern JAISoundID lbl_8052DEE0[106];
extern UnkSoundPlayer* lbl_8053AF80;

void fn_800380C4(JASTrack* track, u32 index, u16 value);
JAISoundHandle* fn_80456334(UnkSoundObject* self, JAISoundID id, u32 fadeTime);
void fn_80458880(UnkSoundPlayer* self, u32 id, s8 index);
void fn_80458F04(UnkSoundPlayer* self, u32 id);
void fn_80458FF0(UnkSoundPlayer* self, u32 id, u8 arg2, u8 arg3);
}
