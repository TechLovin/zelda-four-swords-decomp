// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkVec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3f; // size 0xC

/* Derived from the 0x5C-byte object built by fn_804578F4. */
typedef struct UnkStruct_8045B46C {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ const void* unk_0x08; /* vtable */
    /* 0x0C */ u8 unk_0x0C[0xC];
    /* 0x18 */ const void* unk_0x18; /* second base's vtable */
    /* 0x1C */ u8 unk_0x1C[0x40];
    /* 0x5C */ u8 unk_0x5C;
} UnkStruct_8045B46C;

extern const u8 lbl_804B20F8[]; /* vtables: the second base's starts at 0x24 */

void* fn_804578F4(void* self, const UnkVec3f* pos, s32 arg2, s32 arg3);

#pragma exceptions on
UnkStruct_8045B46C* fn_8045B46C(UnkStruct_8045B46C* self, u8 arg1, const UnkVec3f* pos, s32 arg3, s32 arg4) {
    fn_804578F4(self, pos, arg3, arg4);
    self->unk_0x08 = lbl_804B20F8;
    self->unk_0x18 = lbl_804B20F8 + 0x24;
    self->unk_0x5C = arg1;
    return self;
}
