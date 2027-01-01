// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x10];
    /* 0x60 */ s32 unk_0x60;
    /* 0x64 */ u8 unk_0x64[0x1B];
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0x8];
    /* 0x88 */ u8 unk_0x88;
    /* 0x89 */ u8 unk_0x89[0x6F];
    /* 0xF8 */ s32 unk_0xF8; /* seconds */
    /* 0xFC */ u8 unk_0xFC;  /* frames */
};

/* same object as in text_8040384C.c */
struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x118];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ s32 unk_0x11C;
    /* 0x120 */ u8 unk_0x120[0x30];
    /* 0x150 */ s32 unk_0x150[4];
    /* 0x160 */ s32 unk_0x160[4];
    /* 0x170 */ s32 unk_0x170[4];
    /* 0x180 */ s32 unk_0x180[4];
    /* 0x190 */ s32 unk_0x190[4];
    /* 0x1A0 */ u8 unk_0x1A0[0x10];
    /* 0x1B0 */ s32 unk_0x1B0;
    /* 0x1B4 */ u8 unk_0x1B4[0x60];
    /* 0x214 */ u8 unk_0x214;
    /* 0x215 */ u8 unk_0x215;
    /* 0x216 */ u8 unk_0x216[0x34];
    /* 0x24A */ u8 unk_0x24A; /* one bit per player */
    /* 0x24B */ u8 unk_0x24B[0xD];
}; /* size = 0x258 */

class UnkClass_8013A538_Member {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
};

/* constructed by fn_8013A538 */
struct UnkClass_8013A27C {
    /* 0x00 */ void** mVtable;
    /* 0x04 */ void* unk_0x04;
    /* 0x08 */ void* unk_0x08;
    /* 0x0C */ UnkClass_8013A538_Member* unk_0x0C;
    /* 0x10 */ u8 unk_0x10[0x10];
    /* 0x20 */ void* unk_0x20;
    /* 0x24 */ void* unk_0x24;
    /* 0x28 */ u8 unk_0x28[4];
    /* 0x2C */ void* unk_0x2C;
    /* 0x30 */ void* mHeap;
    /* 0x34 */ s32 mFrame;
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AC98;

void* fn_8011921C(void); /* returns a lazily constructed singleton */
void fn_80118E20(void* self);
void fn_80136364(UnkStruct_8053AAF8* self);
void fn_80136500(UnkStruct_8053AAF8* self);
void fn_8016DCEC(void* self);
void fn_8016DE30(void* self);
void fn_80190DC8(void* self);
void fn_801914C4(void* self);
void fn_801F871C(void* self);
s32 fn_8023587C(s32 index);
s32 fn_80235A30(s32 index);
s32 fn_80235ACC(s32 index);
s32 fn_80236100(s32 index);
s32 fn_80237774(s32 index); /* health */
void fn_8023F390(void);
void fn_802A3A0C(void* self);
void fn_8038D570(void);
void fn_8044B960(void* self);
}

static inline bool isActive(const UnkStruct_8053AAF8* self) {
    return self->unk_0x4C == 0xB ? true : self->unk_0x88 == 2;
}

/* the values below are kept as they are in this stage */
static inline bool isStatusLocked(void) {
    if (lbl_8053AAF8->unk_0x7F && lbl_80529DEC.unk_0x118 == 9 && lbl_80529DEC.unk_0x11C == 3) {
        return true;
    }
    return false;
}

static inline void setUnk150(s32 player, s32 value) {
    if (!isStatusLocked()) {
        lbl_80529DEC.unk_0x150[player] = value;
    }
}

static inline void setUnk160(s32 player, s32 value) {
    if (!isStatusLocked()) {
        lbl_80529DEC.unk_0x160[player] = value;
    }
}

static inline void setUnk170(s32 player, s32 value) {
    if (!isStatusLocked()) {
        lbl_80529DEC.unk_0x170[player] = value;
    }
}

static inline void setUnk180(s32 player, s32 value) {
    if (!isStatusLocked()) {
        lbl_80529DEC.unk_0x180[player] = value;
    }
}

static inline void setUnk190(s32 player, s32 value) {
    if (!isStatusLocked()) {
        lbl_80529DEC.unk_0x190[player] = value;
    }
}

static inline void setSeconds(s32 seconds) {
    if (!isStatusLocked()) {
        lbl_80529DEC.unk_0x1B0 = seconds;
    }
}

static inline void setFrames(u8 frames) {
    if (!isStatusLocked()) {
        lbl_80529DEC.unk_0x214 = frames;
    }
}

static inline void setUnk215(u8 value) {
    if (!isStatusLocked()) {
        lbl_80529DEC.unk_0x215 = value;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80139D9C(UnkClass_8013A27C* self) {
    s32 mode = lbl_8053AAF8->unk_0x4C;

    if ((mode == 7 && lbl_8053AAF8->unk_0x60 >= 4) || isActive(lbl_8053AAF8) ||
        (!lbl_8053AAF8->unk_0x7F && (mode == 0xA || mode == 0xC))) {
        fn_80136500(lbl_8053AAF8);
        self->unk_0x0C->unkVirtual_0x10();
        fn_8023F390();
        fn_801914C4(self->unk_0x20);
        fn_8016DE30(self->unk_0x24);
        fn_801F871C(self->unk_0x08);
        fn_80190DC8(self->unk_0x20);
        fn_8016DCEC(self->unk_0x24);
        fn_802A3A0C(lbl_8053AC98);
        fn_8038D570();
        fn_80136364(lbl_8053AAF8);
        if (self->unk_0x2C != NULL) {
            fn_8044B960(self->unk_0x2C);
        }
    } else {
        fn_8023F390();
        fn_802A3A0C(lbl_8053AC98);
    }

    fn_80118E20(fn_8011921C());
    self->mFrame++;

    for (int i = 0; i < 4; i++) {
        setUnk150(i, fn_80236100(i));
        setUnk160(i, fn_80237774(i));
        setUnk170(i, fn_80235A30(i));
        setUnk180(i, fn_8023587C(i));
        setUnk190(i, fn_80235ACC(i));
    }

    setSeconds(lbl_8053AAF8->unk_0xF8);
    setFrames(lbl_8053AAF8->unk_0xFC);

    if (!(lbl_80529DEC.unk_0x24A & 1) && !(lbl_80529DEC.unk_0x24A & 2) && !(lbl_80529DEC.unk_0x24A & 4) &&
        !(lbl_80529DEC.unk_0x24A & 8)) {
        setUnk215(1);
    } else {
        setUnk215(0);
    }
}
#pragma cplusplus reset
