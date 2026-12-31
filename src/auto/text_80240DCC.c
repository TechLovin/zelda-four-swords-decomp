// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct UnkActor;

extern "C" {
void* fn_802D6A9C(void);
bool fn_802D7804(void* scene, s32 id, s32 arg2);
bool fn_80240DCC(UnkActor* self);
}

static inline bool isIdSetOrNone(s32 id) {
    bool result = true;
    if (id != 8 && !fn_802D7804(fn_802D6A9C(), id, 1)) {
        result = false;
    }
    return result;
}

struct UnkActor {
    /* 0x0000 */ u8 pad_0x0[0x3B4];
    /* 0x03B4 */ s32 unk_0x3B4;
    /* 0x03B8 */ u8 pad_0x3B8[0xCE4 - 0x3B8];
    /* 0x0CE4 */ s32 unk_0xCE4;
    /* 0x0CE8 */ u8 unk_0xCE8;
    /* 0x0CE9 */ u8 pad_0xCE9[0x1240 - 0xCE9];
    /* 0x1240 */ struct UnkStateMachine {
        /* 0x0 */ s32 mState;
        /* 0x4 */ s32 mNextState;

        bool isState(const s32& state) const {
            bool result = false;
            if (mState == state || mNextState == state) {
                result = true;
            }
            return result;
        }
    } unk_0x1240;

    bool isState(s32 state) const { return unk_0x1240.isState(state); }
    bool hasId() const {
        bool result = false;
        if (unk_0xCE8 != 0 && unk_0x3B4 != 8) {
            result = true;
        }
        return result;
    }
    bool isIdUnset() const {
        bool result = false;
        if (hasId() && !fn_802D7804(fn_802D6A9C(), unk_0x3B4, 1)) {
            result = true;
        }
        return result;
    }
    bool isReady() const {
        bool result = false;
        if (isIdUnset() && isIdSetOrNone(unk_0xCE4)) {
            result = true;
        }
        return result;
    }
    bool isState49OrReady() const {
        bool result = true;
        if (!isState(0x49) && !isReady()) {
            result = false;
        }
        return result;
    }
};

bool fn_80240DCC(UnkActor* self) {
    return self->isState49OrReady();
}
