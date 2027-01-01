// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

/* JSystem's JAudio2 types (names inferred from JSystem). */
struct JASTrack;
struct JASAudioReseter;
struct Vec;

struct JAISoundID {
    JAISoundID(u32 id) { mId.mFull = id; }
    JAISoundID(const JAISoundID& other) { mId.mFull = other.mId.mFull; }
    operator u32() const { return mId.mFull; }

    /* 0x0 */ union {
        u32 mFull;
        struct {
            u8 mSectionID;
            u8 mGroupID;
            u16 mWaveID;
        } mInfo;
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
    /* 0x0 */ f32 mIncrement;
    /* 0x4 */ f32 mTarget;
    /* 0x8 */ u32 mRemainingSteps;
}; // size 0xC

struct JAISoundParamsMove {
    /* 0x00 */ JASSoundParams mParams;
    /* 0x14 */ JAITransition mVolume;
    /* 0x20 */ JAITransition mPitch;
    /* 0x2C */ JAITransition mFxMix;
    /* 0x38 */ JAITransition mPan;
    /* 0x44 */ JAITransition mDolby;
}; // size 0x50

class JAISeq {
public:
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20();
    virtual JASTrack* getChildTrack(s32 index); // 0x24
};

class JAISound {
public:
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual JAISeq* asSeq(); // 0x18
    virtual void vfunc_1C();
    virtual JASTrack* getTrack(); // 0x20

    JAISoundID getID() const { return mSoundID; }

    /* 0x04 */ u8 unk_0x04[0x14];
    /* 0x18 */ JAISoundID mSoundID;
    /* 0x1C */ u8 unk_0x1C[0x2C];
    /* 0x48 */ JAISoundParamsMove mMove;
};

struct JAISoundHandle {
    bool isSoundAttached() const { return mSound != 0; }
    JAISound* operator->() const { return mSound; }

    /* 0x0 */ JAISound* mSound;
}; // size 0x4

class JAISoundMgr {
public:
    virtual void vfunc_08();
    virtual bool startSound(JAISoundID id, JAISoundHandle* handle, const Vec* pos); // 0x0C
};

class JAUSoundObject {
public:
    /* 0x00 */ u8 unk_0x00[0x8];
    /* vtable pointer at 0x08 */
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual JAISoundHandle* startSound(JAISoundID id); // 0x14
};

/* The object lbl_8053AF80 points at (see text_80459AE4.c) */
struct UnkStruct_8053AF80 {
    /* 0x00 */ s32 unk_0x00; /* frame counter */
    /* 0x04 */ u8 unk_0x04;
    /* 0x05 */ u8 unk_0x05[0x23];
    /* 0x28 */ JAUSoundObject* mSoundObject;
    /* 0x2C */ JASAudioReseter* mReseter;
    /* 0x30 */ JAISoundMgr* mSoundMgr;
    /* 0x34 */ u8 unk_0x34[0x18];
    /* 0x4C */ f32 unk_0x4C; /* volume of the sound at 0x80 */
    /* 0x50 */ f32 unk_0x50; /* volume of the sound at 0x84 */
    /* 0x54 */ f32 unk_0x54; /* extra factor on unk_0x4C */
    /* 0x58 */ u32 unk_0x58; /* playing sound ID */
    /* 0x5C */ u32 unk_0x5C; /* sound ID to start once the playing one has stopped */
    /* 0x60 */ u32 unk_0x60; /* last requested sound ID */
    /* 0x64 */ s32 unk_0x64; /* frames since the fade out started, -1: none */
    /* 0x68 */ u8 unk_0x68;
    /* 0x69 */ u8 unk_0x69; /* mutes the sound at 0x80 */
    /* 0x6A */ u8 unk_0x6A;
    /* 0x6B */ u8 unk_0x6B;
    /* 0x6C */ u8 unk_0x6C;
    /* 0x6D */ u8 unk_0x6D;
    /* 0x6E */ u8 unk_0x6E[0x7];
    /* 0x75 */ u8 unk_0x75;
    /* 0x78 */ u32 unk_0x78; /* frames unk_0x75 has been set in a row */
    /* 0x7C */ u8 unk_0x7C;  /* audio reset requested */
    /* 0x80 */ JAISoundHandle unk_0x80;
    /* 0x84 */ JAISoundHandle unk_0x84;
    /* 0x88 */ u8 unk_0x88;
    /* 0x89 */ u8 unk_0x89;
    /* 0x8A */ u8 unk_0x8A;
    /* 0x8B */ u8 unk_0x8B; /* slowed down and lowered music */
    /* 0x8C */ u8 unk_0x8C;
    /* 0x8D */ u8 unk_0x8D;
    /* 0x8E */ u8 unk_0x8E;
};

extern "C" {
extern u32 lbl_8053A250; /* steps to reach the volume */
extern u32 lbl_8053A254; /* steps to reach the volume */
extern u32 lbl_8053A25C; /* fade out steps */
extern const f32 lbl_80543EB0; /* 0.0f */
extern const f32 lbl_80543EB4; /* 1.0f */
extern const f32 lbl_80543EC0;

BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
void fn_800262AC(JAISoundParamsMove* self, f32 value, u32 count); /* JAISoundParamsMove::moveVolume */
s32 fn_8002A664(JASAudioReseter* self);
void fn_80037F1C(JASTrack* track, u8 paused);            /* JASTrack::pause */
void fn_800380C4(JASTrack* track, u32 index, u16 value); /* JASTrack::writePortApp */
void fn_8003C0D0(JAISoundMgr* self);
void fn_8003C110(JAISoundMgr* self);
void fn_8003C150(JAISoundMgr* self);
void fn_8045815C(UnkStruct_8053AF80* self, u8 arg1);
void fn_80458880(void* self, u32 arg1, s8 arg2);
u8 fn_8045A0D8(void);
}

class JASCriticalSection {
public:
    JASCriticalSection() { mLevel = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mLevel); }

private:
    BOOL mLevel;
};

inline bool isResetDone(UnkStruct_8053AF80* self) {
    return self->unk_0x7C && fn_8002A664(self->mReseter);
}

inline void updateReset(UnkStruct_8053AF80* self) {
    if (self->unk_0x7C && fn_8002A664(self->mReseter)) {
        fn_8003C150(self->mSoundMgr);
    }
}

inline void updateVolume(UnkStruct_8053AF80* self) {
    if (self->unk_0x84.isSoundAttached()) {
        self->unk_0x54 = lbl_80543EB0;
        if (self->unk_0x80.isSoundAttached()) {
            fn_800262AC(&self->unk_0x80->mMove, self->unk_0x4C * self->unk_0x54, lbl_8053A250);
        }
    } else {
        if (self->unk_0x69 == 1) {
            self->unk_0x54 = lbl_80543EB0;
        } else if (self->unk_0x8B == 1) {
            JAISoundID id(0xFFFFFFFF);
            if (self->unk_0x80.isSoundAttached()) {
                id = self->unk_0x80->getID();
            }
            switch ((s32)(u32)id) {
            case 0x1000001:
            case 0x1000002:
            case 0x1000004:
            case 0x100000D:
            case 0x1000023:
            case 0x100002D:
                self->unk_0x54 = lbl_80543EB4;
                break;
            default:
                self->unk_0x54 = lbl_80543EC0;
                break;
            }
        } else {
            self->unk_0x54 = lbl_80543EB4;
        }
        if (self->unk_0x80.isSoundAttached()) {
            fn_800262AC(&self->unk_0x80->mMove, self->unk_0x4C * self->unk_0x54, lbl_8053A254);
        }
    }
}

/* Same code as fn_80458408 (text_80458408.c), which is inlined here. */
inline void setTrackPause(UnkStruct_8053AF80* self, s32 soundId, u8 enabled) {
    JAISound* sound = self->unk_0x80.mSound;

    if (sound) {
        switch (soundId) {
        case 0x100001A: {
            JAISeq* seq = sound->asSeq();
            if (seq) {
                JASCriticalSection cs;
                for (s32 i = 0; i < 16; i++) {
                    JASTrack* track = seq->getChildTrack(i);
                    if (track) {
                        if (enabled) {
                            if (i == 2) {
                                fn_80037F1C(track, TRUE);
                            } else {
                                fn_80037F1C(track, FALSE);
                            }
                        } else {
                            if (i == 2 || i == 7) {
                                fn_80037F1C(track, FALSE);
                            } else {
                                fn_80037F1C(track, TRUE);
                            }
                        }
                    }
                }
            }
            break;
        }
        }
    }
}

/* Starts the sound at unk_0x5C once the playing one has faded out */
inline void updatePendingSound(UnkStruct_8053AF80* self) {
    if (self->unk_0x68 && self->unk_0x64 >= 0) {
        if (self->unk_0x64 >= lbl_8053A25C) {
            if (!self->unk_0x04) {
                self->mSoundMgr->startSound(self->unk_0x5C, &self->unk_0x80, 0);
                fn_8045815C(self, self->unk_0x8B);

                switch (self->unk_0x5C) {
                case 0x100001A:
                    setTrackPause(self, self->unk_0x5C, FALSE);
                    break;
                case 0x100000D:
                case 0x1000021:
                case 0x1000024:
                    self->unk_0x4C = lbl_80543EB4;
                    break;
                }

                if (self->unk_0x80.isSoundAttached()) {
                    fn_800262AC(&self->unk_0x80->mMove, self->unk_0x4C * self->unk_0x54, 0);
                    if (self->unk_0x8D) {
                        fn_800380C4(self->unk_0x80->getTrack(), 0, 1);
                    }
                }
            }
            self->unk_0x58 = self->unk_0x5C;
            self->unk_0x5C = 0;
            self->unk_0x64 = -1;
        } else {
            self->unk_0x64++;
        }
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80459674(UnkStruct_8053AF80* self) {
    if (self->unk_0x6B) {
        self->unk_0x6B--;
    }

    if (self->unk_0x7C) {
        if (isResetDone(self)) {
            fn_8003C150(self->mSoundMgr);
        }
    }

    if (self->unk_0x84.isSoundAttached()) {
        self->unk_0x54 = lbl_80543EB0;
        if (self->unk_0x80.isSoundAttached()) {
            fn_800262AC(&self->unk_0x80->mMove, self->unk_0x4C * self->unk_0x54, lbl_8053A250);
        }
    } else {
        if (self->unk_0x69 == 1) {
            self->unk_0x54 = lbl_80543EB0;
        } else if (self->unk_0x8B == 1) {
            JAISoundID id(0xFFFFFFFF);
            if (self->unk_0x80.isSoundAttached()) {
                id = self->unk_0x80->getID();
            }
            switch ((s32)(u32)id) {
            case 0x1000001:
            case 0x1000002:
            case 0x1000004:
            case 0x100000D:
            case 0x1000023:
            case 0x100002D:
                self->unk_0x54 = lbl_80543EB4;
                break;
            default:
                self->unk_0x54 = lbl_80543EC0;
                break;
            }
        } else {
            self->unk_0x54 = lbl_80543EB4;
        }
        if (self->unk_0x80.isSoundAttached()) {
            fn_800262AC(&self->unk_0x80->mMove, self->unk_0x4C * self->unk_0x54, lbl_8053A254);
        }
    }

    if (self->unk_0x68 && self->unk_0x64 >= 0) {
        if (self->unk_0x64 >= lbl_8053A25C) {
            if (!self->unk_0x04) {
                self->mSoundMgr->startSound(self->unk_0x5C, &self->unk_0x80, 0);
                fn_8045815C(self, self->unk_0x8B);

                switch (self->unk_0x5C) {
                case 0x100001A:
                    setTrackPause(self, self->unk_0x5C, FALSE);
                    break;
                case 0x100000D:
                case 0x1000021:
                case 0x1000024:
                    self->unk_0x4C = lbl_80543EB4;
                    break;
                }

                if (self->unk_0x80.isSoundAttached()) {
                    fn_800262AC(&self->unk_0x80->mMove, self->unk_0x4C * self->unk_0x54, 0);
                    if (self->unk_0x8D) {
                        fn_800380C4(self->unk_0x80->getTrack(), 0, 1);
                    }
                }
            }
            self->unk_0x58 = self->unk_0x5C;
            self->unk_0x5C = 0;
            self->unk_0x64 = -1;
        } else {
            self->unk_0x64++;
        }
    }

    JAISoundMgr* soundMgr = self->mSoundMgr;
    fn_8003C0D0(soundMgr);
    fn_8003C110(soundMgr);
    self->unk_0x00++;

    if (self->unk_0x6C) {
        self->unk_0x6C--;
    }
    if (self->unk_0x6A) {
        fn_80458880(self, 0x48, -1);
        self->unk_0x6A = 0;
    }
    if (self->unk_0x6D && !self->unk_0x8E && !fn_8045A0D8()) {
        self->unk_0x6D--;
    }
    if (self->unk_0x89 && !self->unk_0x80.isSoundAttached()) {
        self->unk_0x89 = 0;
    }
    if (!self->unk_0x80.isSoundAttached()) {
        self->unk_0x58 = 0;
        self->unk_0x5C = 0;
        self->unk_0x60 = 0;
    }

    if (self->unk_0x75) {
        self->unk_0x78++;
        if (self->unk_0x78 > 45) {
            self->mSoundObject->startSound(0x30089);
        }
    } else {
        self->unk_0x78 = 0;
    }
    self->unk_0x75 = 0;
}
#pragma cplusplus reset
