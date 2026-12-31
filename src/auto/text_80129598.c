// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkActor_80129598 {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual bool unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual s32 unkVirtual_0x3C();

    /* 0x004 */ u8 unk_0x004[0x1A0 - 0x004];
    /* 0x1A0 */ s32 mActorType; /* four characters, e.g. 'CRTL' */
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mTimer;
    /* 0x23C */ s32 mTargetId; /* id of the actor spawned by fn_80129200, -1 if none */
};

extern "C" {
void fn_8012952C(UnkActor_80129598* self, s32 state);
void fn_80129598(UnkActor_80129598* self);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
}

/* true once the spawned actor is gone or its id belongs to another kind of actor */
static inline bool isTargetLost(s32 id) {
    UnkActor_80129598* actor;

    if (id < 0) {
        return true;
    }

    actor = (UnkActor_80129598*)fn_801F666C(fn_801F856C(), id);
    if (actor == NULL) {
        return true;
    }

    switch (actor->mActorType) {
        case 'CRTL':
        case 'LSTI':
        case 'NNJN':
            break;
        default:
            return true;
    }
    return false;
}

void fn_80129598(UnkActor_80129598* self) {
    s32 limit;

    if (self->unkVirtual_0x3C() > 0 && !self->unkVirtual_0x34()) {
        return;
    }

    switch (self->mState) {
        case 0:
            if (isTargetLost(self->mTargetId)) {
                fn_8012952C(self, 1);
            }
            break;
        case 1:
            limit = 600;
            self->mTimer++;
            if (self->unk_0x234 == 2) {
                limit = 300;
            }
            if (self->mTimer >= limit) {
                fn_8012952C(self, 2);
            }
            break;
        case 2:
            fn_8012952C(self, 0);
            break;
    }
}
