/* Functions from 0x801A3944 to 0x801A3A2C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor801A3944 {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u32 mResTag;
    /* 0x238 */ u32 mResId;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244[5];
    /* 0x258 */ s32 unk_0x258[5];
    /* 0x26C */ s32 unk_0x26C[5];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ s32 unk_0x284;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ s32 unk_0x28C;
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ s32 unk_0x294;
} UnkActor801A3944;

typedef struct UnkActor2 {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x230 - 0x94];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u32 mResTag;
    /* 0x238 */ u32 mResId;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244[3][5];
    /* 0x280 */ s32 unk_0x280[3];
    /* 0x28C */ s32 unk_0x28C[3];
} UnkActor2;

/* pairs of resource tag and id */
extern u32 lbl_804A2C80[];

static inline void setState(UnkActor801A3944* actor, s32 state) {
    actor->unk_0x230 = state;
}

void fn_801A3944(UnkActor801A3944* actor) {
    s32 index;
    s32 i;

    actor->unk_0x28C = 0;
    actor->unk_0x290 = 0;
    actor->unk_0x294 = 0;
    actor->unk_0x280 = 0;
    actor->unk_0x284 = 0;
    actor->unk_0x288 = 0;

    index = (actor->mParams & 0xFF) * 2;
    actor->mResTag = 0;
    actor->mResId = 0;
    if ((actor->mParams & 0xFF) != 0xFF) {
        actor->mResTag = lbl_804A2C80[index];
        actor->mResId = lbl_804A2C80[index + 1];
    }

    if (((actor->mParams >> 8) & 0xF) == 0) {
        actor->unk_0x23C = 0;
    } else {
        actor->unk_0x23C = 1;
    }

    actor->unk_0x240 = (actor->mParams >> 12) & 0xF;
    if (actor->unk_0x240 == 0) {
        actor->unk_0x240 = 3;
    }

    for (i = 0; i < 15; i++) {
        actor->unk_0x244[i] = -1;
    }
    setState(actor, 0);
}
