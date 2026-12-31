/* Functions from 0x8045560C to 0x804556A4, found by decomp-toolkit. */
#include "common.h"

/* Field names are inferred from fn_804556A4, which draws the active entries */
typedef struct UnkEntry_8045560C {
    /* 0x00 */ f32 mX;
    /* 0x04 */ f32 mY;
    /* 0x08 */ f32 mScale;
    /* 0x0C */ u32 mColor;
    /* 0x10 */ u8 mPictureIndex;
    /* 0x11 */ u8 mActive;
} UnkEntry_8045560C; // size 0x14

typedef struct UnkClass_8045560C {
    /* 0x00 */ void* vtable;
    /* 0x04 */ void* mPictures[11];
    /* 0x30 */ UnkEntry_8045560C mEntries[128];
} UnkClass_8045560C;

void fn_8045560C(UnkClass_8045560C* self) {
    s32 i;

    for (i = 0; i < 128; i++) {
        self->mEntries[i].mActive = 0;
    }
}
