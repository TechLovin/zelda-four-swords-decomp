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

struct UnkStruct_802E73B4 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ UnkClass_804578F4* unk_0x230;
    /* 0x234 */ s32 unk_0x234;
};
#pragma cplusplus reset

#pragma exceptions on
#pragma cplusplus on
extern "C" void fn_802E73B4(UnkStruct_802E73B4* self) {
    self->unk_0x234 = 60;
    self->unk_0x230 = new UnkClass_804578F4(0, 0, 8);
}
#pragma cplusplus reset
