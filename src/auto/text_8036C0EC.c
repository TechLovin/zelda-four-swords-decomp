// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkActor_8036C0EC {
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
    /* 0x60 */ virtual void setState(s32 state);

    /* 0x004 */ u8 unk_0x004[0x23C - 0x004];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ u8 unk_0x240[0x270 - 0x240];
    /* 0x270 */ u8 unk_0x270;
};

typedef struct UnkObject_8011921C {
    /* 0x00 */ u8 unk_0x00[0x08];
    /* 0x08 */ s32 mFrame;
} UnkObject_8011921C;

extern "C" {
UnkObject_8011921C* fn_8011921C(void);
void fn_8036C0EC(UnkActor_8036C0EC* self);
}

void fn_8036C0EC(UnkActor_8036C0EC* self) {
    s32 frame = fn_8011921C()->mFrame;
    s32 state;

    if (self->unk_0x270 == 1) {
        return;
    }

    if (self->unk_0x23C == 4) {
        if (frame == 0) {
            state = 0x2;
        } else if (frame == 150) {
            state = 0x3;
        } else if (frame == 510) {
            state = 0x4;
        } else if (frame == 810) {
            state = 0x5;
        } else if (frame == 1010) {
            state = 0xE;
        } else if (frame == 1310) {
            state = 0xF;
        } else if (frame == 1460) {
            state = 0x10;
        } else if (frame == 1760) {
            state = 0x11;
        } else {
            return;
        }
    } else {
        if (frame == 0) {
            state = 0x15;
        } else if (frame == 150) {
            state = 0x16;
        } else if (frame == 510) {
            state = 0x17;
        } else if (frame == 810) {
            state = 0x18;
        } else if (frame == 1010) {
            state = 0x1A;
        } else if (frame == 1310) {
            state = 0x1B;
        } else if (frame == 1460) {
            state = 0x1C;
        } else if (frame == 1760) {
            state = 0x26;
        } else {
            return;
        }
    }

    self->setState(state);
}
