// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkAnim {
    /* 0x00 */ u8 unk_0x0[0x38];
} UnkAnim;

typedef struct UnkActor_80111CC0 {
    /* 0x000 */ u8 pad_0x0[0x230];
    /* 0x230 */ u8 unk_0x230;
    /* 0x234 */ s32 mType;
    /* 0x238 */ s32 mState;
    /* 0x23C */ u8 unk_0x23C[0x2F4 - 0x23C];
    /* 0x2F4 */ UnkAnim mAnims[2];
} UnkActor_80111CC0;

void fn_8010DF78(void);
void fn_8010F4DC(UnkActor_80111CC0* self);
void fn_8011093C(UnkActor_80111CC0* self);
void fn_80110E9C(UnkActor_80111CC0* self);
void fn_801D1C18(UnkAnim* anim);

void fn_80111CC0(UnkActor_80111CC0* self) {
    fn_8010DF78();
    switch (self->mType) {
        case 3:
            break;
        case 0:
        case 1:
            fn_80110E9C(self);
            break;
        case 2:
            fn_8011093C(self);
            break;
    }
    fn_801D1C18(&self->mAnims[0]);
    fn_801D1C18(&self->mAnims[1]);
    if (self->unk_0x230) {
        fn_8010F4DC(self);
    }
}
