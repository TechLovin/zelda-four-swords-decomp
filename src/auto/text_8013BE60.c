// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class JKRHeap;
class JUTTexture;

/* Only the virtual destructor (vtable slot 0x08) is known. */
class UnkClass_8013BE60 {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkClass_8013BE60();
};

struct UnkStruct_8013BE60 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ JKRHeap* mHeap;
    /* 0x08 */ u8 unk_0x08[0x8];
    /* 0x10 */ UnkClass_8013BE60* unk_0x10;
    /* 0x14 */ UnkClass_8013BE60* unk_0x14;
    /* 0x18 */ UnkClass_8013BE60* unk_0x18;
    /* 0x1C */ UnkClass_8013BE60* unk_0x1C;
    /* 0x20 */ UnkClass_8013BE60* unk_0x20;
    /* 0x24 */ UnkClass_8013BE60* unk_0x24;
    /* 0x28 */ UnkClass_8013BE60* unk_0x28;
    /* 0x2C */ UnkClass_8013BE60* unk_0x2C;
    /* 0x30 */ UnkClass_8013BE60* unk_0x30;
    /* 0x34 */ JUTTexture* mTexture;
};

extern "C" {
extern void* lbl_8049F108[]; /* vtable */

void fn_8008383C(JKRHeap* heap);                /* virtual call, probably JKRHeap::freeAll */
void dtor_80092364(JUTTexture* self, s16 flag); /* JUTTexture::~JUTTexture */
void dtor_80084580(void* ptr);                  /* operator delete */
}

/* destructor */
extern "C" UnkStruct_8013BE60* fn_8013BE60(UnkStruct_8013BE60* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049F108;
        delete self->unk_0x1C;
        delete self->unk_0x30;
        delete self->unk_0x2C;
        delete self->unk_0x28;
        delete self->unk_0x24;
        delete self->unk_0x20;
        dtor_80092364(self->mTexture, 1);
        delete self->unk_0x18;
        delete self->unk_0x14;
        delete self->unk_0x10;
        fn_8008383C(self->mHeap);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus reset
