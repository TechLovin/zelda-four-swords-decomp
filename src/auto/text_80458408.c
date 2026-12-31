// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JASTrack JASTrack;

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern void fn_80037F1C(JASTrack* track, u8 paused); // JASTrack::pause

#pragma cplusplus on
class JASCriticalSection {
public:
    JASCriticalSection() { mLevel = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mLevel); }

private:
    BOOL mLevel;
};

/* JAudio2's JAISeq */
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

/* JAudio2's JAISound */
class JAISound {
public:
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual JAISeq* asSeq(); // 0x18
};
#pragma cplusplus reset

typedef struct JAISound JAISound;

typedef struct UnkSoundOwner {
    /* 0x00 */ u8 unk_0x0[0x80];
    /* 0x80 */ JAISound* mSound;
} UnkSoundOwner;

#pragma cplusplus on
extern "C" void fn_80458408(UnkSoundOwner* self, s32 soundId, u8 enabled) {
    JAISound* sound = self->mSound;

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
#pragma cplusplus reset
