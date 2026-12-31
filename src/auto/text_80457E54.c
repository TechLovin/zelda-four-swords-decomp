// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
extern "C" {
extern f32 lbl_8053A268;       /* 0.7f: slowed down tempo */
extern u32 lbl_8053A26C;       /* 5: steps to reach it */
extern const f32 lbl_80543EB0; /* 0.0f */
extern const f32 lbl_80543EB4; /* 1.0f */
}

/* JSystem's JAudio2 (names inferred from JAudio2) */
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

struct JAISound {
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual JAITempoMgr* getTempoMgr();
};

struct UnkSoundOwner {
    /* 0x00 */ u8 unk_0x0[0x80];
    /* 0x80 */ JAISound* mSound;
    /* 0x84 */ u8 unk_0x84[0x8];
    /* 0x8C */ u8 unk_0x8C;
};

extern "C" void fn_80458744(UnkSoundOwner* self, s32 state);
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80457E54(UnkSoundOwner* self, u8 arg1) {
    self->unk_0x8C = arg1;
    if (arg1) {
        fn_80458744(self, 2);
        if (self->mSound) {
            JAITempoMgr* tempoMgr = self->mSound->getTempoMgr();
            if (tempoMgr) {
                tempoMgr->moveTempo(lbl_8053A268, lbl_8053A26C);
            }
        }
    } else {
        fn_80458744(self, 0);
        if (self->mSound) {
            JAITempoMgr* tempoMgr = self->mSound->getTempoMgr();
            if (tempoMgr) {
                tempoMgr->setTempo(lbl_80543EB4);
            }
        }
    }
}
#pragma cplusplus reset
