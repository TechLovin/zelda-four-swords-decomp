// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct ResTIMG;

struct J2DPicture {
    J2DPicture(const ResTIMG* img); /* fn_80097800 */

    /* 0x000 */ u8 unk_0x000[0x168];
};

struct UnkClass_802ACBE8 {
    /* 0x00 */ void** mVtable;
    /* 0x04 */ J2DPicture* mPicture;
    /* 0x08 */ u8 unk_0x08[4];
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
};

extern "C" {
extern void* lbl_804A8390[];      /* vtable */
extern const char lbl_8046C8A0[]; /* "kk_black.bti" */
extern UnkClass_802ACBE8* lbl_8053ACA0;

void* fn_804030C4(u32 type, const char* name); /* gets a resource from the archive */
}

static inline const ResTIMG* getTexture(const char* name) {
    return (const ResTIMG*)fn_804030C4('TIMG', name);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkClass_802ACBE8* fn_802ACBE8(UnkClass_802ACBE8* self) {
    self->mVtable = lbl_804A8390;
    lbl_8053ACA0 = self;

    ResTIMG* img = (ResTIMG*)fn_804030C4('TIMG', lbl_8046C8A0);
    self->mPicture = new J2DPicture(img);
    self->unk_0x0C = 0;
    self->unk_0x10 = 0;
    self->unk_0x14 = 0;
    self->unk_0x18 = 0;
    return self;
}
#pragma cplusplus reset
