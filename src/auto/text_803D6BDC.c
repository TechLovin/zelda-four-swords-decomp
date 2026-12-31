// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803D6BDC {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230; // state
    /* 0x234 */ s32 unk_0x234; // player index, -1 for none
} UnkStruct_803D6BDC;

typedef struct UnkActor_803D6BDC {
    /* 0x000 */ u8 unk_0x000[0x1A0];
    /* 0x1A0 */ u32 unk_0x1A0;
} UnkActor_803D6BDC;

typedef struct UnkManager_803D6BDC {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor_803D6BDC* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkManager_803D6BDC;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82; // one bit per player
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x1A8];
    /* 0x1A8 */ s32 unk_0x1A8;
    /* 0x1AC */ u8 unk_0x1AC[0x240 - 0x1AC];
    /* 0x240 */ u8 unk_0x240;
    /* 0x241 */ u8 unk_0x241[0x354 - 0x241];
} UnkStruct_80529DEC; // size 0x354

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;

UnkManager_803D6BDC* fn_801F856C(void); /* actor manager */
u8 fn_80236B50(s32 index);
u8 fn_80239F10(void);
void fn_802B3A48(UnkActor_803D6BDC* actor);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);

static inline s32 getCount(const UnkManager_803D6BDC* self) { return self->mCount; }

void fn_803D6BDC(UnkStruct_803D6BDC* self) {
    if (fn_80239F10()) {
        s32 i;
        s32 count;
        s32 j;

        for (i = 0; i < 4; i++) {
            if ((lbl_8053AAF8->unk_0x82 & (u8)(1 << i)) && !fn_80236B50(i)) {
                self->unk_0x234 = i;
            }
        }
        if (self->unk_0x234 >= 0) {
            lbl_80529DEC.unk_0x1A8 = self->unk_0x234;
        } else {
            lbl_80529DEC.unk_0x1A8 = 4;
        }

        count = getCount(fn_801F856C());
        for (j = 0; j < count; j++) {
            UnkActor_803D6BDC* actor = fn_801F856C()->mActors[j];

            if (actor != NULL && actor->unk_0x1A0 == 'SWEV') {
                fn_802B3A48(actor);
            }
        }
        fn_802D7440(fn_802D6A9C(), 0);
        lbl_80529DEC.unk_0x240 = 1;
        self->unk_0x230 = 1;
    }
}
