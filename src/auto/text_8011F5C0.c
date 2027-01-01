// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPart {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mStatus;
} UnkPart;

/* same actor as in text_8011FAF0.c */
typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0xB0];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x230 - 0xB4];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mFlag;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 unk_0x241;
    /* 0x242 */ u8 unk_0x242[0x244 - 0x242];
    /* 0x244 */ UnkPart* mParts[3];
    /* 0x250 */ UnkPart* unk_0x250;
    /* 0x254 */ UnkPart* unk_0x254;
} Actor;

void fn_8011EEEC(Actor* self);
void fn_801F0D20(Actor* self, u32 soundId);
void fn_801F0E34(Actor* self, u32 soundId, s32 arg2);
void fn_801F3668(Actor* self);
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);

static inline void setFlag(s32 flag, u8 set) {
    if (flag > 0) {
        fn_802D8050(fn_802D6A9C(), flag, set, 0xFF);
    }
}

static inline void UnkPart_remove(UnkPart* self) {
    if (self != NULL) {
        self->mStatus |= 1;
        self->unk_0x24 = 1;
    }
}

void fn_8011F5C0(Actor* self, s32 state) {
    s32 i;

    self->mState = state;
    switch (state) {
        case 0:
            self->unk_0x0B0 = 0x0A040304;
            if (self->unk_0x240) {
                for (i = 0; i < 3; i++) {
                    self->mParts[i]->mStatus &= ~4;
                }
                self->unk_0x250->mStatus &= ~4;
                self->unk_0x254->mStatus &= ~4;
                setFlag(self->mFlag, FALSE);
            }
            break;
        case 1:
            fn_8011EEEC(self);
            for (i = 0; i < 3; i++) {
                self->mParts[i]->mStatus |= 4;
            }
            self->unk_0x250->mStatus |= 4;
            self->unk_0x254->mStatus |= 4;
            self->unk_0x23C = 0;
            break;
        case 2:
            fn_801F0E34(self, 0x50011, 0);
            self->unk_0x0B0 = 0;
            setFlag(self->mFlag, TRUE);
            break;
        case 3:
            if (!self->unk_0x241) {
                fn_801F0E34(self, 0x50011, 0);
            }
            self->unk_0x23C = 0;
            fn_8011EEEC(self);
            for (i = 0; i < 3; i++) {
                UnkPart_remove(self->mParts[i]);
            }
            UnkPart_remove(self->unk_0x250);
            UnkPart_remove(self->unk_0x254);
            break;
        case 4:
            setFlag(self->mFlag, TRUE);
            if (!self->unk_0x241) {
                fn_801F0D20(self, 3);
            }
            fn_801F3668(self);
            break;
    }
}
