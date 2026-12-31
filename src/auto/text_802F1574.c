// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

void* fn_804578F4(void* self, const void* pos, s32 arg2, s32 arg3); /* constructor */
u8 fn_801B7550(void);
s32 fn_80237060(s32 index);

#pragma cplusplus on
class UnkClass_804578F4 {
public:
    UnkClass_804578F4(const void* pos, s32 arg1, s32 arg2) { fn_804578F4(this, pos, arg1, arg2); }

    /* 0x00 */ u8 unk_0x00[0x5C];
}; // size 0x5C

struct UnkClass_802F1574 {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x113];
    /* 0x230 */ UnkClass_804578F4* unk_0x230;
    /* 0x234 */ s32 unk_0x234[4];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x10];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ u8 unk_0x260[0x4];
    /* 0x264 */ s32 unk_0x264[4];
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802F1574(UnkClass_802F1574* self) {
    self->unk_0x258 = fn_801B7550();
    self->unk_0x25C = self->unk_0x258;
    if (fn_80237060(0) == 2) {
        self->unk_0x11C = 0;
    } else {
        self->unk_0x244 = 0;
    }
    for (s32 i = 0; i < 4; i++) {
        self->unk_0x234[i] = 0;
        self->unk_0x264[i] = 2;
    }
    self->unk_0x230 = new UnkClass_804578F4(0, 0, 8);
}
#pragma cplusplus reset
