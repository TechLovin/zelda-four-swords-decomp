// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* Same object as the one constructed in text_801D686C.c. */
typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0xF0];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x124];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x14];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x1FC];
    /* 0x448 */ u8 unk_0x448[0x1C];
    /* 0x464 */ u8 unk_0x464[0x60];
    /* 0x4C4 */ u8 unk_0x4C4[0x68];
    /* 0x52C */ u8 unk_0x52C[0xA2];
    /* 0x5CE */ u8 unk_0x5CE;
} UnkActor;

extern const f32 lbl_8053F0EC; /* 90.0f */

void fn_801CE2BC(UnkActor* self, s32 arg1);
void fn_801D6E20(void* self, Vec3f* pos);
void fn_801E4D88(UnkActor* self);
void fn_801E5754(UnkActor* self);
void fn_801EB418(void* self, Vec3f* pos);
u8 fn_801EB648(void* self);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
void fn_8021798C(void* self);

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void fn_801D5180(UnkActor* self, s32 arg1) {
    Vec3f pos;
    u8 isVisible;

    if (!(self->mFlags & 0x2000)) {
        switch (self->mState) {
            case 1:
            case 2:
            case 3:
                fn_801F0E34(self, 0x4005E, 0);
                break;
        }
        if (self->unk_0x5CE != 0) {
            self->unk_0x5CE--;
            if (self->unk_0x5CE == 0) {
                self->mFlags |= 0x4000;
            }
        }
        pos.x = self->mPos.x;
        pos.y = self->mPos.y;
        pos.z = lbl_8053F0EC;
        fn_801EB418(self->unk_0x464, &pos);
        if (fn_801EB648(self->unk_0x464)) {
            fn_801F0E34(self, 0x40051, 0);
        }
        fn_801E5754(self);
        fn_801E4D88(self);
    } else {
        fn_801D6E20(self->unk_0x4C4, &self->mPos);
        if (self->unk_0x108 > 0 && !(self->mFlags & 7) && self->mState != 11 && self->mState != 23) {
            fn_801F0E34(self, 0x4005E, 0);
            switch (self->mState) {
                case 12:
                case 13:
                    fn_801F0E34(self, 0x4005F, 0);
                    break;
            }
        }
    }

    isVisible = FALSE;
    switch (self->mState) {
        case 6:
        case 7:
            isVisible = TRUE;
            break;
        default:
            if (!(self->mFlags & 7)) {
                isVisible = TRUE;
            }
            break;
    }
    if (isVisible) {
        fn_801CE2BC(self, arg1);
    }
    fn_8021798C(self->unk_0x448);
}
