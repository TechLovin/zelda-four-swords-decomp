// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

/* JSystem's JAudio2 types (names inferred from JSystem). */
struct JASTrack;
struct Vec;

struct JAISoundID {
    JAISoundID(u32 id) { mFull = id; }

    /* 0x0 */ u32 mFull;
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

    /* 0x04 */ u8 unk_0x04[0x44];
    /* 0x48 */ JAISoundParamsMove mMove;
};

struct JAISoundHandle {
    bool isSoundAttached() const { return mSound != 0; }
    JAISound* operator->() const { return mSound; }

    /* 0x0 */ JAISound* mSound;
}; // size 0x4

class JAISoundStarter {
public:
    virtual void vfunc_08();
    virtual bool startSound(JAISoundID id, JAISoundHandle* handle, const Vec* pos); // 0x0C
};

/* The object lbl_8053AF80 points at (see text_80459AE4.c) */
struct UnkStruct_8053AF80 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ u8 unk_0x04;
    /* 0x05 */ u8 unk_0x05[0x2B];
    /* 0x30 */ JAISoundStarter* mStarter;
    /* 0x34 */ u8 unk_0x34[0x18];
    /* 0x4C */ f32 unk_0x4C; /* volume of the sound at 0x80 */
    /* 0x50 */ f32 unk_0x50; /* volume of the sound at 0x84 */
    /* 0x54 */ f32 unk_0x54; /* extra factor on unk_0x4C */
    /* 0x58 */ u32 unk_0x58; /* playing sound ID */
    /* 0x5C */ u32 unk_0x5C; /* sound ID to start once the playing one has stopped */
    /* 0x60 */ u32 unk_0x60; /* last requested sound ID */
    /* 0x64 */ s32 unk_0x64;
    /* 0x68 */ u8 unk_0x68;
    /* 0x69 */ u8 unk_0x69[0x7];
    /* 0x70 */ u32 unk_0x70;
    /* 0x74 */ u8 unk_0x74[0xC];
    /* 0x80 */ JAISoundHandle unk_0x80;
    /* 0x84 */ JAISoundHandle unk_0x84;
    /* 0x88 */ u8 unk_0x88;
    /* 0x89 */ u8 unk_0x89;
    /* 0x8A */ u8 unk_0x8A;
    /* 0x8B */ u8 unk_0x8B;
    /* 0x8C */ u8 unk_0x8C;
    /* 0x8D */ u8 unk_0x8D;
};

extern "C" {
BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
void fn_800256C8(JAISound* self, u32 fadeCount);                  /* JAISound::stop */
void fn_800262AC(JAISoundParamsMove* self, f32 value, u32 count); /* JAISoundParamsMove::moveVolume */
void fn_80037F1C(JASTrack* track, u8 paused);                     /* JASTrack::pause */
void fn_800380C4(JASTrack* track, u32 index, u16 value);          /* JASTrack::writePortApp */
void fn_8045815C(UnkStruct_8053AF80* self, u8 arg1);

extern u32 lbl_8053A25C; /* fade out steps */
extern const f32 lbl_80543EB4;
}

class JASCriticalSection {
public:
    JASCriticalSection() { mLevel = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mLevel); }

private:
    BOOL mLevel;
};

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
