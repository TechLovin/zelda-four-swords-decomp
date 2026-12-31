// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec3_80362B14 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3_80362B14;

typedef struct UnkStruct_80362B14 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x4];
    /* 0x0C */ UnkVec3_80362B14 mPos;
} UnkStruct_80362B14;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_80474C10[]; /* "fune.bti" */

void* fn_804032E8(u32 type, const char* name); /* gets a resource from the archive at lbl_80529DEC + 0x10 */
void fn_802F745C(void* arg0, UnkVec3_80362B14* pos, void* timg, void* arg3); /* draws a texture at pos */

void fn_80362B14(UnkStruct_80362B14* self) {
    void* timg = fn_804032E8('TIMG', lbl_80474C10);

    if (self->unk_0x04 < 8) {
        fn_802F745C(lbl_8053AB10->unk_0x20, &self->mPos, timg, NULL);
    }
}
