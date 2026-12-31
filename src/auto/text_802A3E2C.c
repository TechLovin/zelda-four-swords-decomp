// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
struct UnkVec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

class UnkClass_804578F4 {
public:
    UnkClass_804578F4(const UnkVec3f* pos, s32 arg1, s32 arg2); /* fn_804578F4 */

    /* 0x00 */ u8 unk_0x00[0x5C];
}; // size 0x5C

struct UnkStruct_802A3E2C {
    /* 0x0 */ const void* unk_0x0; /* vtable */
    /* 0x4 */ UnkClass_804578F4* unk_0x4;
};

extern "C" {
extern const u8 lbl_804A7C98[]; /* vtable */
extern UnkStruct_802A3E2C* lbl_8053AC98; /* the instance */
}
#pragma cplusplus reset

#pragma exceptions on
#pragma cplusplus on
extern "C" UnkStruct_802A3E2C* fn_802A3E2C(UnkStruct_802A3E2C* self) {
    self->unk_0x0 = lbl_804A7C98;
    lbl_8053AC98 = self;
    self->unk_0x4 = new UnkClass_804578F4(0, 0, 8);
    return self;
}
#pragma cplusplus reset
