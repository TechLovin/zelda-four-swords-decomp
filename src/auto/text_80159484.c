// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JUTTexture JUTTexture;

// Owns a JUTTexture.
typedef struct UnkObject_80159484 {
    /* 0x0 */ void* vtable;
    /* 0x4 */ u8 unk_0x4[0x4];
    /* 0x8 */ JUTTexture* mTexture;
} UnkObject_80159484;

void dtor_80092364(JUTTexture* self, s16 flag); /* JUTTexture::~JUTTexture */
void dtor_80084580(void* ptr);                  /* operator delete */

extern void* lbl_804A0160[]; /* vtable */

void* fn_80159484(UnkObject_80159484* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_804A0160;
        dtor_80092364(self->mTexture, 1);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
