// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor_8035B81C {
    /* 0x000 */ u8 pad_0x000[0x238];
    /* 0x238 */ s32 unk_0x238;
} UnkActor_8035B81C;

typedef struct UnkStruct_8035B81C {
    /* 0x000 */ u8 pad_0x000[0x230];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 pad_0x234[0xC];
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ u8 pad_0x244[0x10];
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ u8 pad_0x260[0x18];
    /* 0x278 */ s32 mId;
} UnkStruct_8035B81C;

#pragma exceptions on
extern const f32 lbl_805428D8; /* 1765.0f */
extern const f32 lbl_805428DC; /* 125.0f */
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
void fn_8035B81C(UnkStruct_8035B81C* self) {
    s32 count = 0;

    if (self->unk_0x240 < lbl_805428D8) {
        self->unk_0x240 += self->unk_0x258;
    } else {
        self->unk_0x240 = lbl_805428D8;
        count = 1;
    }

    if (self->unk_0x254 > lbl_805428DC) {
        self->unk_0x254 -= self->unk_0x25C;
    } else {
        self->unk_0x254 = lbl_805428DC;
        count++;
    }

    if (count >= 2) {
        UnkActor_8035B81C* actor = fn_801F666C(fn_801F856C(), self->mId);
        if (actor != NULL) {
            actor->unk_0x238 = 1;
        }
        self->mState++;
    }
}
