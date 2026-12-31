// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkVec2_80226AE0 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_80226AE0;

#pragma cplusplus on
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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, s32 arg1);
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual s32 unkVirtual_0x3C();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x08[4];
    /* 0x00C */ UnkVec2_80226AE0 mPos;
    /* 0x014 */ u8 unk_0x14[0x230 - 0x14];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u16 mTile;
};

extern "C" {
void fn_801F5930(UnkActor* self);
s32 fn_80226850(UnkVec2_80226AE0* pos, s32 layer); /* the tile at a position */
}
#pragma cplusplus reset

#pragma exceptions on

#pragma cplusplus on
extern "C" void fn_8012F02C(UnkActor* self) {
    fn_801F5930(self);

    switch (self->mState) {
    case 0:
        if (self->mTile != (u16)fn_80226850(&self->mPos, self->mLayer)) {
            if (self->unkVirtual_0x3C() > 0) {
                self->unkVirtual_0x30(0xFF, 1);
            }
            self->mState = 1;
        }
        break;
    case 1:
        break;
    }
}
#pragma cplusplus reset
