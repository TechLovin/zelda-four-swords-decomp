// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

// Actor linked to this one (0x388).
typedef struct UnkActor_80212ECC {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ u32 mFlags;
} UnkActor_80212ECC;

typedef struct UnkActor_80211C94 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x248 - 0x18];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ u8 unk_0x250[0x2AC - 0x250];
    /* 0x2AC */ s32 unk_0x2AC; /* what ends the active states: 3 = flag cleared, 4 = no player in range */
    /* 0x2B0 */ s32 unk_0x2B0; /* flag to watch */
    /* 0x2B4 */ u8 unk_0x2B4[0x2B8 - 0x2B4];
    /* 0x2B8 */ s32 unk_0x2B8; /* flag to set */
    /* 0x2BC */ u8 unk_0x2BC[0x388 - 0x2BC];
    /* 0x388 */ s32 unk_0x388; /* actor id */
    /* 0x38C */ u8 unk_0x38C[0x3A0 - 0x38C];
    /* 0x3A0 */ f32 unk_0x3A0;
} UnkActor_80211C94;

s32 fn_801D05F8(UnkActor_80211C94* self, Vec3f* pos, f32 range);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_80212ECC(UnkActor_80212ECC* self);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);

static inline void setFlag(s32 flag, u8 set) {
    if (flag != 0) {
        fn_802D8050(fn_802D6A9C(), flag, set, 0xFF);
    }
}

static inline void UnkActor_leaveState(UnkActor_80211C94* self) {
    switch (self->mState) {
        case 1: {
            s32 id = self->unk_0x388;

            if (id >= 0) {
                UnkActor_80212ECC* actor = fn_801F666C(fn_801F856C(), id);

                if (actor != NULL) {
                    fn_80212ECC(actor);
                }
            }
            setFlag(self->unk_0x2B8, 1);
            break;
        }
        case 6:
            setFlag(self->unk_0x2B8, 0);
            break;
    }
}

static inline void UnkActor_enterState6(UnkActor_80211C94* self) {
    s32 id;

    UnkActor_leaveState(self);
    id = self->unk_0x388;
    if (id >= 0) {
        UnkActor_80212ECC* actor = fn_801F666C(fn_801F856C(), id);

        if (actor != NULL) {
            actor->mFlags |= 0x4000;
        }
    }
    self->mStateTimer = 0;
    self->mState = 6;
}

static inline BOOL isFlagCleared(s32 flag) {
    return flag != 0 && !fn_802D800C(fn_802D6A9C(), flag);
}

void fn_80211C94(UnkActor_80211C94* self) {
    switch (self->mState) {
        case 2:
        case 3:
        case 4:
        case 5:
            if (self->unk_0x2AC == 3) {
                s32 flag = self->unk_0x2B0;

                if (flag != 0 && !fn_802D800C(fn_802D6A9C(), flag)) {
                    UnkActor_enterState6(self);
                    break;
                }
            }
            if (self->unk_0x2AC == 4 && fn_801D05F8(self, &self->mPos, self->unk_0x3A0) < 0) {
                UnkActor_enterState6(self);
            }
            break;
    }
}
