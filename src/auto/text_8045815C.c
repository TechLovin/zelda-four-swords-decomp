// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on

extern "C" {
extern f32 lbl_8053A268;       /* 0.7f: slowed down tempo */
extern u32 lbl_8053A26C;       /* 5: steps to reach it */
extern const f32 lbl_80543EB0; /* 0.0f */
extern const f32 lbl_80543EB4; /* 1.0f */
extern const f32 lbl_80543EC4; /* slowed down pitch */
}

/* JSystem's JAudio2 types (names inferred from JSystem). */
struct JASTrack;

struct JAISoundID {
    JAISoundID(u32 id) { mFull = id; }
    JAISoundID(const JAISoundID& other) { mFull = other.mFull; }
    operator u32() const { return mFull; }

    /* 0x0 */ union {
        u32 mFull;
        struct {
            u8 mSection;
            u8 mGroup;
            u16 mWave;
        } mParts;
    };
}; // size 0x4

struct JASSoundParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mFxMix;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 mDolby;
}; // size 0x14

struct JAITransition {
    void zero() {
        mIncrement = lbl_80543EB0;
        mRemainingSteps = 0;
        mTarget = lbl_80543EB0;
    }

    void set(f32 target, f32 value, u32 steps) {
        mRemainingSteps = steps;
        mIncrement = (target - value) / mRemainingSteps;
        mTarget = target;
    }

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

struct JAITempoMgr {
    void setTempo(f32 tempo) {
        mTempo = tempo;
        mTransition.zero();
    }

    void moveTempo(f32 tempo, u32 steps) {
        if (steps == 0) {
            setTempo(tempo);
        } else {
            mTransition.set(tempo, mTempo, steps);
        }
    }

    /* 0x0 */ f32 mTempo;
    /* 0x4 */ JAITransition mTransition;
}; // size 0x10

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
    virtual void vfunc_24();
    virtual JAITempoMgr* getTempoMgr(); // 0x28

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

/* The object lbl_8053AF80 points at (see text_80458FF0.c) */
struct UnkStruct_8053AF80 {
    /* 0x00 */ u8 unk_0x00[0x80];
    /* 0x80 */ JAISoundHandle unk_0x80;
    /* 0x84 */ JAISoundHandle unk_0x84;
    /* 0x88 */ u8 unk_0x88[0x3];
    /* 0x8B */ u8 unk_0x8B; /* slowed down and lowered music */
};

extern "C" {
BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
void fn_80026304(JAISoundParamsMove* self, f32 value, u32 count); /* JAISoundParamsMove::movePitch */
void fn_8002635C(JAISoundParamsMove* self, f32 value, u32 count); /* JAISoundParamsMove::moveFxMix */
void fn_800380C4(JASTrack* track, u32 index, u16 value);          /* JASTrack::writePortApp */
}

class JASCriticalSection {
public:
    JASCriticalSection() { mLevel = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mLevel); }

private:
    BOOL mLevel;
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8045815C(UnkStruct_8053AF80* self, u8 arg1) {
    self->unk_0x8B = arg1;
    if (!self->unk_0x80.isSoundAttached() && !self->unk_0x84.isSoundAttached()) {
        return;
    }

    JAISoundID id(0xFFFFFFFF);
    if (self->unk_0x80.isSoundAttached()) {
        id = self->unk_0x80->getID();
    }
    if (self->unk_0x84.isSoundAttached()) {
        id = self->unk_0x84->getID();
    }
    if (id.mFull == 0x1000002 || id.mFull == 0x1000023 || id.mFull == 0x100002D || id.mFull == 0x1000001) {
        return;
    }

    if (self->unk_0x80.isSoundAttached()) {
        id = self->unk_0x80->getID();
    }
    switch ((s32)id.mFull) {
    case 0x1000004:
    case 0x100000D:
        return;
    }

    if (arg1) {
        if (self->unk_0x80.isSoundAttached()) {
            JAITempoMgr* tempoMgr = self->unk_0x80->getTempoMgr();
            if (tempoMgr) {
                tempoMgr->moveTempo(lbl_8053A268, lbl_8053A26C);
            }
        }
    } else {
        if (self->unk_0x80.isSoundAttached()) {
            JAITempoMgr* tempoMgr = self->unk_0x80->getTempoMgr();
            if (tempoMgr) {
                tempoMgr->setTempo(lbl_80543EB4);
            }
        }
    }

    if (arg1) {
        fn_80026304(&self->unk_0x80->mMove, lbl_80543EC4, 0);
    } else {
        fn_80026304(&self->unk_0x80->mMove, lbl_80543EB4, 0);
    }
    if (arg1) {
        fn_8002635C(&self->unk_0x80->mMove, lbl_80543EB4, 0);
    } else {
        fn_8002635C(&self->unk_0x80->mMove, lbl_80543EB0, 0);
    }

    JAISeq* seq;
    if (self->unk_0x84.isSoundAttached()) {
        seq = self->unk_0x84->asSeq();
    } else {
        seq = self->unk_0x80->asSeq();
    }
    if (seq) {
        JASCriticalSection cs;
        for (s32 i = 0; i < 16; i++) {
            JASTrack* track = seq->getChildTrack(i);
            if (track) {
                fn_800380C4(track, 0, arg1);
            }
        }
        self->unk_0x8B = arg1;
    }
}
#pragma cplusplus reset
