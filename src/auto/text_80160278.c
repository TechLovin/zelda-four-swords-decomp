// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JUTTexture JUTTexture;

typedef struct UnkStruct_80160278 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x28C];
    /* 0x290 */ JUTTexture* unk_0x290;
    /* 0x294 */ JUTTexture* unk_0x294;
} UnkStruct_80160278;

extern u8 lbl_804A03A8[]; /* vtable */

void dtor_80084580(void* ptr);                   /* operator delete */
void dtor_80092364(JUTTexture* self, s16 flag); /* JUTTexture::~JUTTexture */

UnkStruct_80160278* fn_80160278(UnkStruct_80160278* self, s16 flag) {
    if (self != NULL) {
        self->vtable = lbl_804A03A8;
        dtor_80092364(self->unk_0x294, 1);
        dtor_80092364(self->unk_0x290, 1);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
