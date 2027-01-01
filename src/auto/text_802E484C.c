// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
extern "C" {
struct UnkStruct_8016A3AC {
    /* 0x000 */ u8 unk_0x000[0x1EF];
    /* 0x1EF */ u8 unk_0x1EF;
    /* 0x1F0 */ u8 unk_0x1F0[0x2];
    /* 0x1F2 */ u8 unk_0x1F2;
    /* 0x1F3 */ u8 unk_0x1F3;
    /* 0x1F4 */ u8 unk_0x1F4;
    /* 0x1F5 */ u8 unk_0x1F5;
};

UnkStruct_8016A3AC* fn_8016A3AC(void);
void* fn_80084370(u32 size); /* operator new */
void dtor_80084580(void* ptr); /* operator delete */
void* fn_804578F4(void* self, const void* pos, s32 arg2, s32 arg3); /* constructor */
}

class UnkClass_804578F4 {
public:
    void* operator new(u32 size) { return fn_80084370(size); }
    UnkClass_804578F4(const void* pos, s32 arg1, s32 arg2) { fn_804578F4(this, pos, arg1, arg2); }

    /* 0x00 */ u8 unk_0x00[0x5C];
}; // size 0x5C

class UnkBase_802E484C {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual void unk_vfunc_0x08();
    /* 0x0C */ virtual void unk_vfunc_0x0C();
    /* 0x10 */ virtual void unk_vfunc_0x10();
    /* 0x14 */ virtual void unk_vfunc_0x14();
};

class UnkClass_802E484C : public UnkBase_802E484C {
public:
    /* 0x004 */ u8 unk_0x004[0x8C];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x19C];
    /* 0x230 */ UnkClass_804578F4* unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285;
    /* 0x286 */ u8 unk_0x286;
    /* 0x287 */ u8 unk_0x287;
    /* 0x288 */ u8 unk_0x288;
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802E484C(UnkClass_802E484C* self) {
    self->unk_0x234 = (self->mParams >> 26) & 1;
    self->unk_0x238 = (self->mParams >> 25) & 1;
    self->unk_0x23C = (self->mParams >> 24) & 1;
    self->unk_0x240 = (self->mParams >> 23) & 1;
    self->unk_0x248 = (self->mParams >> 22) & 1;
    self->unk_0x24C = (self->mParams >> 21) & 1;
    self->unk_0x250 = (self->mParams >> 20) & 1;
    self->unk_0x254 = (self->mParams >> 19) & 1;
    self->unk_0x25C = (self->mParams >> 18) & 1;
    self->unk_0x260 = (self->mParams >> 17) & 1;
    self->unk_0x264 = (self->mParams >> 16) & 1;
    self->unk_0x268 = (self->mParams >> 15) & 1;
    self->unk_0x270 = (self->mParams >> 14) & 1;
    self->unk_0x278 = (self->mParams >> 13) & 1;
    self->unk_0x27C = (self->mParams >> 12) & 1;
    self->unk_0x280 = (self->mParams >> 11) & 1;

    self->unk_0x284 = fn_8016A3AC()->unk_0x1F2;
    if (self->unk_0x240 != 0) {
        self->unk_0x244 = 0xFF;
    }
    fn_8016A3AC()->unk_0x1F2 = self->unk_0x284;

    self->unk_0x285 = fn_8016A3AC()->unk_0x1F3;
    if (self->unk_0x254 != 0) {
        self->unk_0x258 = 0xFF;
    }
    fn_8016A3AC()->unk_0x1F3 = self->unk_0x285;

    self->unk_0x286 = fn_8016A3AC()->unk_0x1F4;
    if (self->unk_0x268 != 0) {
        self->unk_0x26C = 0xFF;
    }
    fn_8016A3AC()->unk_0x1F4 = self->unk_0x286;

    self->unk_0x287 = fn_8016A3AC()->unk_0x1F5;
    if (self->unk_0x270 != 0) {
        self->unk_0x274 = 0xFF;
    }
    fn_8016A3AC()->unk_0x1F5 = self->unk_0x287;

    self->unk_0x288 = fn_8016A3AC()->unk_0x1EF;
    if (self->unk_0x280 != 0) {
        self->unk_0x288 = 0xFF;
    }
    fn_8016A3AC()->unk_0x1EF = self->unk_0x288;

    self->unk_0x230 = new UnkClass_804578F4(0, 0, 8);
    self->unk_vfunc_0x14();
}
#pragma cplusplus reset
