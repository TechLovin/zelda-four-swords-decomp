// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
};

struct UnkActor {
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
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ u8 unk_0x004[0x60 - 0x4];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x11C - 0x10C];
    /* 0x11C */ u8 unk_0x11C; /* active */
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053FD40;
extern const f32 lbl_8053FD44;
extern const f32 lbl_8053FD48;

void fn_801D0ED0(UnkActor* self);
void fn_801F3668(UnkActor* self);
void fn_8021D3AC(UnkActor* self);
}

void fn_8021D3AC(UnkActor* self) {
    fn_801D0ED0(self);

    if (lbl_8053AAF8->unk_0x7E != 0) {
        if ((self->mParams >> 1) & 1) {
            self->unk_0x11C = FALSE;
            return;
        }
    } else if (self->mParams & 1) {
        self->unk_0x11C = FALSE;
        return;
    }

    self->unk_0x60 = lbl_8053FD40;
    self->unk_0x64 = lbl_8053FD40;
    self->unk_0x68 = lbl_8053FD44;
    self->unk_0x6C = lbl_8053FD44;
    self->unk_0x70 = self->unk_0x60;
    self->unk_0x74 = self->unk_0x64;
    self->unk_0x78 = self->unk_0x68;
    self->unk_0x7C = self->unk_0x6C;
    self->unk_0x80 = lbl_8053FD40;
    self->unk_0x84 = lbl_8053FD40;
    self->unk_0x88 = lbl_8053FD44;
    self->unk_0x8C = lbl_8053FD44;
    self->unk_0xB0 = 0;
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x380;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x248 = 0;
    self->unk_0x250 = -1;
    self->unk_0x24C = 0;
    self->unk_0x254 = lbl_8053FD48;
    self->unk_0x258 = lbl_8053FD48;

    if (self->unkVirtual_0x34()) {
        fn_801F3668(self);
    }
}
