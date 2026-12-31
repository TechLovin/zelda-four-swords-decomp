// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80129598 UnkActor_80129598;

typedef struct UnkActorVtbl_80129598 {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ u8 (*unk_0x34)(UnkActor_80129598* self);
    /* 0x38 */ void* unk_0x38;
    /* 0x3C */ s32 (*unk_0x3C)(UnkActor_80129598* self);
} UnkActorVtbl_80129598;

struct UnkActor_80129598 {
    /* 0x000 */ UnkActorVtbl_80129598* vtbl;
    /* 0x004 */ u8 unk_0x004[0x1A0 - 0x004];
    /* 0x1A0 */ s32 mActorType; /* four characters, e.g. 'CRTL' */
    /* 0x1A4 */ u8 unk_0x1A4[0x230 - 0x1A4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mTimer;
    /* 0x23C */ s32 mTargetId; /* id of the actor spawned by fn_80129200, -1 if none */
};

void fn_8012952C(UnkActor_80129598* self, s32 state);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

/* TRUE once the spawned actor is gone or its id belongs to another kind of actor */
static inline u8 isTargetLost(s32 id) {
    UnkActor_80129598* actor;

    if (id < 0) {
        return TRUE;
    }

    actor = fn_801F666C(fn_801F856C(), id);
    if (actor == NULL) {
        return TRUE;
    }

    switch (actor->mActorType) {
        case 'CRTL':
        case 'LSTI':
        case 'NNJN':
            break;
        default:
            return TRUE;
    }
    return FALSE;
}

void fn_80129598(UnkActor_80129598* self) {
    s32 limit;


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
