/* Functions from 0x80456154 to 0x804561D8, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec; // size 0xC

/* Starts with JAudio's JAUSoundObject (size 0x18). */
typedef struct UnkSoundObject {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ Vec* mPosition;
    /* 0x18 */ u8 unk_0x18[0x1C];
    /* 0x34 */ Vec* unk_0x34; /* the position to follow */
    /* 0x38 */ Vec unk_0x38;  /* its copy, with y and z swapped */
    /* 0x44 */ u8 unk_0x44[0xC];
    /* 0x50 */ u8 unk_0x50;
    /* 0x51 */ u8 unk_0x51;
} UnkSoundObject;

void fn_80456154(UnkSoundObject* self) {
    Vec* position = self->unk_0x34;
    f32 y;

    if (position != NULL) {
        self->unk_0x38.x = position->x;
        self->unk_0x38.y = position->y;
        self->unk_0x38.z = position->z;
        self->mPosition = &self->unk_0x38;
    } else {
        self->mPosition = NULL;
    }

    if (self->mPosition != NULL) {
        y = self->mPosition->y;
        self->mPosition->y = self->mPosition->z;
        self->mPosition->z = y;
    }

    if (self->unk_0x50 != 0) {
        self->unk_0x50--;
    }
    if (self->unk_0x51 != 0) {
        self->unk_0x51--;
    }
}
