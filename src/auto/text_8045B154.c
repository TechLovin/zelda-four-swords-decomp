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
    u8 getGroupID() const { return mId.mInfo.mGroupID; }

    union {
        /* 0x0 */ u32 mFull;
        /* 0x0 */ JAISoundIDInfo mInfo;
    } mId;
}; // size 0x4

struct JAISoundParamsMove {
    /* 0x00 */ u8 unk_0x00[0x50];
}; // size 0x50

struct JAISound;
extern "C" void fn_800256C8(JAISound* self, u32 fadeCount); /* JAISound::stop */

struct JAISound {
    const JAISoundID& getID() const { return mSoundID; }
    void stop(u32 fadeCount) { fn_800256C8(this, fadeCount); }

    /* 0x00 */ u8 unk_0x00[0x18];
    /* 0x18 */ JAISoundID mSoundID;
    /* 0x1C */ u8 unk_0x1C[0x48 - 0x1C];
    /* 0x48 */ JAISoundParamsMove mMove;
};

struct JAISoundHandle {
    bool isSoundAttached() const { return mSound != 0; }
    JAISound* operator->() const { return mSound; }

    /* 0x0 */ JAISound* mSound;
}; // size 0x4

class UnkSoundObject {
public:
    s32 getNumHandles() const { return mNumHandles; }
    JAISoundHandle* getHandle(s32 index) { return &mHandles[index]; }

    /* 0x00 */ JAISoundHandle* mHandles;
    /* 0x04 */ u32 mNumHandles;
    /* 0x08 vtable */
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual JAISoundHandle* startSound(JAISoundID id);

    /* 0x0C */ u8 unk_0x0C[0x5C - 0xC];
    /* 0x5C */ s8 unk_0x5C; /* index in the pitch table, probably the player */
};

struct JAISeMgr;

struct UnkSoundPlayer {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ JAISeMgr* mSeMgr;
};

struct Random {
    u32 next() { return mSeed = mSeed * 0x19660D + 0x3C6EF35F; }

    /* 0x0 */ u32 mSeed;
};

extern "C" {
extern f32 lbl_80539D44[]; /* __float_epsilon */
extern const f32 lbl_80491680[4]; /* pitches */
extern const f32 lbl_80543EE8; /* 1.0f */
extern UnkSoundPlayer* lbl_8053AF80;
extern s8 lbl_8053AF88; /* lbl_8053AF8C is initialised */
extern Random lbl_8053AF8C;

void fn_80023274(JAISeMgr* self, JAISoundID id);                       /* stops a sound effect */
JAISoundHandle* fn_80026060(UnkSoundObject* self, JAISoundID id);      /* JAISoundHandles::getHandleSoundID */
void fn_80026304(JAISoundParamsMove* self, f32 value, u32 count);      /* JAISoundParamsMove::movePitch */
void fn_80093338(Random* self, u32 seed);
JAISoundHandle* fn_80456334(UnkSoundObject* self, JAISoundID id, u32 fadeTime);
}

/* [0, max) */
static inline f32 Random_getFloatMax(Random* self, f32 max) {
    union {
        u32 u;
        f32 f;
    } value;

    value.u = (self->next() >> 9) | 0x3F800000;
    return max * (value.f - 1.0f);
}

static inline f32 epsilon() { return lbl_80539D44[0]; }

/* about -max to max */
static inline f32 Random_getFloatRange(Random* self, f32 max) {
    f32 limit = 1.0f - epsilon();
    f32 value = Random_getFloatMax(self, 2.0f * max);

    return value - max * limit;
}

extern "C" JAISoundHandle* fn_8045B154(UnkSoundObject* self, JAISoundID id) {
    s32 soundID = id;
    u8 groupID = id.getGroupID();
    JAISeMgr* seMgr = lbl_8053AF80->mSeMgr;

    switch (soundID) {
    case 0x20036:
        break;
    case 0x20037:
        self->startSound(0x10002);
        break;
    case 0x2001F:
    case 0x20035:
    case 0x20054:
    case 0x20055:
    case 0x20056:
    case 0x2005F:
        fn_80023274(seMgr, 0x10003);
        break;
    case 0x20029:
        self->startSound(0x10009);
        break;
    case 0x20032:
        fn_80023274(seMgr, 0x20032);
        break;
    case 0x20049:
        if (fn_80026060(self, id) != 0) {
            return 0;
        }
        break;
    }

    if (groupID == 1) {
        for (s32 i = 0; i < self->getNumHandles(); i++) {
            JAISound* sound = self->getHandle(i)->mSound;
            if (sound != 0) {
                JAISoundID playingID = sound->getID();
                if (playingID.getGroupID() == 1 && playingID != 0x10009 && playingID != 0x1000D) {
                    sound->stop(0);
                    break;
                }
            }
        }
    }

    JAISoundHandle* handle = fn_80456334(self, id, 0);
    if (handle == 0) {
        return 0;
    }
    if (!handle->isSoundAttached()) {
        return handle;
    }

    if (id != 0x20033 && id != 0x20049) {
        if (!lbl_8053AF88) {
            fn_80093338(&lbl_8053AF8C, 0);
            lbl_8053AF88 = 1;
        }

        s32 index = self->unk_0x5C;
        if (index >= 0 && index < 4) {
            if (groupID == 1) {
                fn_80026304(&(*handle)->mMove, lbl_80491680[index], 0);
            } else if (groupID == 2) {
                fn_80026304(&(*handle)->mMove, 1.0f + Random_getFloatRange(&lbl_8053AF8C, 0.015f), 0);
            }
        }
    }
    return handle;
}
