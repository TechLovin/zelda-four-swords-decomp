// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 UnkStruct_8053AAF8;

typedef struct UnkStruct_801C1374 {
    /* 0x00 */ u16 mFlags;
    /* 0x02 */ u8 unk_0x2[0x2];
    /* 0x04 */ u16 mDuration;
    /* 0x06 */ u8 unk_0x6[0x2];
    /* 0x08 */ u16 mTimer;
    /* 0x0A */ u8 unk_0xA[0x46];
    /* 0x50 */ s32 mActorId; // -1: none
} UnkStruct_801C1374;

#pragma cplusplus on

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_80138B7C(UnkStruct_8053AAF8* arg0);
void fn_8022ADCC(void);
void* fn_802D6A9C(void);
void fn_802D6BC8(void* self, u8 value);
void fn_802D7440(void* self, s32 arg1);
}

static inline s32 getTimer(UnkStruct_801C1374* self) {
    return self->mTimer;
}

static inline bool isValidId(s32 id) {
    return id >= 0;
}

static inline u8 hasActor(UnkStruct_801C1374* self) {
    return isValidId(self->mActorId) ? TRUE : FALSE;
}

extern "C" void fn_801C1374(UnkStruct_801C1374* self, bool arg1) {
    bool active = isValidId(self->mActorId);

    self->mTimer++;

    if (self->mTimer == self->mDuration && (!active || arg1)) {
        if (arg1) {
            self->mFlags |= 0x200;
        }

        fn_802D7440(fn_802D6A9C(), 1);
        fn_80138B7C(lbl_8053AAF8);
        fn_802D6BC8(fn_802D6A9C(), 0);

        if (!hasActor(self)) {
            fn_8022ADCC();
        }
    } else if (active && getTimer(self) == 3) {
        self->mFlags |= 0x100;
    }
}
