// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;

/* An animation is a list of these, ended by a negative frame. */
typedef struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
} AnimFrame;

typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0x90];
    /* 0x090 */ u32 unk_0x090; /* parameters */
    /* 0x094 */ u8 unk_0x094[0x11D - 0x94];
    /* 0x11D */ u8 unk_0x11D;
    /* 0x11E */ u8 unk_0x11E[0x234 - 0x11E];
    /* 0x234 */ s32 mType;
    /* 0x238 */ s32 mState;
    /* 0x23C */ u8 unk_0x23C[0x244 - 0x23C];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x250 - 0x24C];
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ u8 unk_0x258[0x2F4 - 0x258];
    /* 0x2F4 */ u8 anim[0x32C - 0x2F4]; /* AnimPlayer */
    /* 0x32C */ u8 anim2[0x38];         /* AnimPlayer */
} Actor;

extern const AnimFrame* lbl_8049D1A0[26];
extern const AnimFrame* lbl_80539EF8[2];
extern const f32 lbl_8053C55C; /* 0.0f */

void fn_8010DF98(Actor* self);
void fn_8010E2D4(Actor* self, s32 state);
void fn_8010E7E8(Actor* self, s32 state);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);

/* same as fn_8010F478 */
static inline void setState(Actor* self, s32 state) {
    switch (self->mType) {
        case 3:
            break;
        case 0:
        case 1:
            fn_8010E7E8(self, state);
            break;
        case 2:
            fn_8010E2D4(self, state);
            break;
    }
    self->mState = state;
}

void fn_80111E38(Actor* self) {
    fn_8010DF98(self);
    self->mType = self->unk_0x090 & 0xFF;
    self->unk_0x244 = (self->unk_0x090 >> 8) & 0xF;
    self->unk_0x248 = (self->unk_0x090 >> 12) & 0xF;
    self->unk_0x254 = (self->unk_0x090 >> 17) & 0x1F;
    self->unk_0x250 = (self->unk_0x090 >> 22) & 0x1F;
    fn_801D2608((AnimPlayer*)self->anim, lbl_8049D1A0, 26);
    fn_801D22DC((AnimPlayer*)self->anim, 8, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053C55C);
    fn_801D2608((AnimPlayer*)self->anim2, lbl_80539EF8, 2);
    fn_801D22DC((AnimPlayer*)self->anim2, 0, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim2, lbl_8053C55C);
    if (self->mType == 2) {
        if (fn_802D800C(fn_802D6A9C(), self->unk_0x250)) {
            setState(self, 0x3D);
        } else {
            self->unk_0x11D = 0;
        }
    }
}
