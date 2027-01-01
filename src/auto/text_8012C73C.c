// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class UnkClass_8012B0D8 {
public:
    typedef void (UnkClass_8012B0D8::*StateFunc)();

    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x250 - 0x234];
    /* 0x250 */ s32 unk_0x250; // timer
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258; // frames until the music starts
    /* 0x25C */ u8 unk_0x25C[0x2BC - 0x25C];
    /* 0x2BC */ s32 unk_0x2BC; // timer
    /* 0x2C0 */ u8 unk_0x2C0[0x3F0 - 0x2C0];
    /* 0x3F0 */ s32 unk_0x3F0; // timer
    /* 0x3F4 */ u8 unk_0x3F4[0x404 - 0x3F4];
    /* 0x404 */ u8 unk_0x404;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x85];
    /* 0x85 */ u8 unk_0x85;
};

struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x17C];
    /* 0x17C */ u8 unk_0x17C;
};

struct UnkStruct_8053AB10_30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x28C - 0x285];
    /* 0x28C */ f32 unk_0x28C;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x30 - 0x28];
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
};

struct UnkStruct_8053AF80 {
    /* 0x00 */ u8 unk_0x00[0x58];
    /* 0x58 */ u32 unk_0x58; // sound ID of the current music
};

/* where the 0xC8-byte entries start is a guess */
struct UnkEntry_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ u32 unk_0x14; // 4 bits for each of 8 indices
    /* 0x18 */ u8 unk_0x18[0xB0];
}; // size 0xC8

struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ s32 mIndex;
    /* 0x14 */ UnkEntry_8050EC80 mEntries[43];
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
}; // only the start is known

extern "C" {
extern UnkClass_8012B0D8::StateFunc lbl_8049E6EC[11];
extern UnkStruct_8050EC80 lbl_8050EC80; // the save data
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AD30;
extern UnkStruct_8053AF80* lbl_8053AF80;
extern const f32 lbl_8053CBF8;

void fn_80119958(void* self);
void* fn_80119DD0(void); /* returns a lazily constructed singleton */
u32 fn_80309C4C(void* self, u32 mask, s32 playerCount);
s32 fn_80387494(s32 arg0);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);
}

// Same code as fn_8019CE40, inlined here.
static inline BOOL isStageBitSet(s32 index, s32 bit) {
    u32 mask;

    if (index < 0 || index > 7) {
        return FALSE;
    }
    if (bit < 0 || bit > 3) {
        return FALSE;
    }
    mask = 1 << (index * 4 + bit);
    return (mask & lbl_8050EC80.mEntries[lbl_8050EC80.mIndex].unk_0x14) != 0;
}

static inline void startFade(UnkStruct_8053AB10_30* fade) {
    if (fade->unk_0x284 == 0) {
        fade->unk_0x284 = 1;
        fade->unk_0x28C = lbl_8053CBF8;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8012C73C(UnkClass_8012B0D8* self) {
    if (self->unk_0x258 != 0) {
        self->unk_0x258--;
    } else if (lbl_8053AF80->unk_0x58 != 0x0100001C) {
        fn_80458FF0(lbl_8053AF80, 0x0100001C, 0, 0);
    }
    if (self->unk_0x3F0 != 0) {
        self->unk_0x3F0--;
    }
    if (self->unk_0x2BC != 0) {
        self->unk_0x2BC--;
    }
    if (self->unk_0x250 != 0) {
        self->unk_0x250--;
    }

    startFade(lbl_8053AB10->unk_0x30);
    lbl_8053AB10->unk_0x24->unk_0x17C = 1;

    if (isStageBitSet(lbl_80529DEC.unk_0x118, lbl_80529DEC.unk_0x11C) && self->mState >= 3 && self->mState <= 9) {
        lbl_8053AAF8->unk_0x85 = 2;
        if (fn_80309C4C(lbl_8053AD30, 0x1000, -1)) {
            self->unk_0x404 = 1;
            fn_80387494(0);
            fn_80119958(fn_80119DD0());
            self->mState = 9;
            self->unk_0x250 = 0;
        }
    }

    (self->*lbl_8049E6EC[self->mState])();
}
#pragma cplusplus reset
