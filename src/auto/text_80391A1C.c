// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
struct UnkStruct_80391A1C;
class UnkClass_803973E8;

extern "C" {
extern const u8 lbl_804AF490[];   /* vtable */
extern const char lbl_804756D8[]; /* "gc_four_swords_text_e.bmg" */
extern const char lbl_804756F4[]; /* "gc_four_swords_text_ek.bmg" */

UnkClass_803973E8* fn_803973E8(UnkClass_803973E8* self, UnkStruct_80391A1C* owner, s32 arg2, const char* fileName); /* constructor */
}

class UnkClass_803973E8 {
public:
    UnkClass_803973E8(UnkStruct_80391A1C* owner, s32 arg1, const char* fileName) { fn_803973E8(this, owner, arg1, fileName); }

    /* 0x000 */ u8 unk_0x000[0x3C4];
}; // size 0x3C4

struct UnkStruct_80391A1C {
    /* 0x00 */ const void* unk_0x00; /* vtable */
    /* 0x04 */ u8 unk_0x04[0x18 - 0x4];
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ u8 unk_0x20[0x44 - 0x20];
    /* 0x44 */ u8 unk_0x44;
    /* 0x48 */ UnkClass_803973E8* unk_0x48;
    /* 0x4C */ UnkClass_803973E8* unk_0x4C;
};
#pragma cplusplus reset

#pragma exceptions on
#pragma cplusplus on
extern "C" UnkStruct_80391A1C* fn_80391A1C(UnkStruct_80391A1C* self, s32 arg1) {
    self->unk_0x00 = lbl_804AF490;
    self->unk_0x18 = arg1;
    self->unk_0x48 = new UnkClass_803973E8(self, self->unk_0x18, lbl_804756D8);
    self->unk_0x4C = new UnkClass_803973E8(self, self->unk_0x18, lbl_804756F4);
    self->unk_0x44 = 0;
    self->unk_0x1C = 1;
    return self;
}
#pragma cplusplus reset
