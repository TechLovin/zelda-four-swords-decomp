// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct UnkVec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();

    /* 0x004 */ u8 unk_0x4[0x3C - 0x4];
    /* 0x03C */ UnkVec2 velocity;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 unk_0x48[0x248 - 0x48];
    /* 0x248 */ s32 unk_0x248; // state
    /* 0x24C */ u8 unk_0x24C[0x278 - 0x24C];
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ u8 unk_0x27C[0x2B4 - 0x27C];
    /* 0x2B4 */ f32 unk_0x2B4;
    /* 0x2B8 */ f32 unk_0x2B8;
};

extern "C" {
extern const f32 lbl_8053EFB8; /* -0.2f */
extern const f32 lbl_8053F964; /* 0.0f */
extern const f32 lbl_8053F970; /* 0.3f */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8020A2C0(UnkActor* self) {
    switch (self->unk_0x248) {
        case 3:
            self->unk_0x44 += lbl_8053F970 * lbl_8053EFB8;
            break;
        case 1:
        case 5:
        case 7:
        case 8:
        case 9:
            switch (self->unk_0x278) {
                case 2:
                case 6:
                    self->velocity.x = self->unk_0x2B4;
                    self->velocity.y = self->unk_0x2B8;
                    break;
                default:
                    self->velocity.x = lbl_8053F964;
                    self->velocity.y = lbl_8053F964;
                    break;
            }
            self->unk_0x44 += lbl_8053EFB8;
            break;
        default:
            self->velocity.x = lbl_8053F964;
            self->velocity.y = lbl_8053F964;
            self->unkVirtual_0x84();
            break;
    }
}
#pragma cplusplus reset
