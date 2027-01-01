// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8011921C {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
    /* 0x2 */ u8 unk_0x2;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8; // frame counter
} UnkClass_8011921C;

struct UnkActor_80114860;

typedef struct UnkActorVtable_80114860 {
    /* 0x00 */ u8 unk_0x00[0x60];
    /* 0x60 */ void (*setState)(struct UnkActor_80114860* self, s32 state);
} UnkActorVtable_80114860;

typedef struct UnkActor_80114860 {
    /* 0x000 */ const UnkActorVtable_80114860* vtable;
    /* 0x004 */ u8 unk_0x004[0x238 - 0x4];
    /* 0x238 */ s32 mType;
} UnkActor_80114860;

#pragma cplusplus on
class UnkClass_80114860 {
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

    /* 0x004 */ u8 unk_0x004[0x238 - 0x4];
    /* 0x238 */ s32 mType;
};

extern "C" {
extern const s32 lbl_8046486C[18]; // frame each state starts at

UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
}

static inline s32 UnkClass_8011921C_getFrame(const UnkClass_8011921C* self) {
    return self->unk_0x8;
}
#pragma cplusplus reset

void fn_80114860(UnkActor_80114860* self) {
    s32 frame = UnkClass_8011921C_getFrame(fn_8011921C());

    switch (self->mType) {
    case 0:
        if (frame == lbl_8046486C[2]) {
            self->vtable->setState(self, 2);
        } else if (frame == lbl_8046486C[3]) {
            self->vtable->setState(self, 3);
        } else if (frame == lbl_8046486C[4]) {
            self->vtable->setState(self, 4);
        } else if (frame == lbl_8046486C[5]) {
            self->vtable->setState(self, 5);
        } else if (frame == lbl_8046486C[6]) {
            self->vtable->setState(self, 6);
        } else if (frame == lbl_8046486C[7]) {
            self->vtable->setState(self, 7);
        } else if (frame == lbl_8046486C[9]) {
            self->vtable->setState(self, 9);
        } else if (frame == lbl_8046486C[11]) {
            self->vtable->setState(self, 11);
        } else if (frame == lbl_8046486C[12]) {
            self->vtable->setState(self, 12);
        } else if (frame == lbl_8046486C[13]) {
            self->vtable->setState(self, 13);
        } else if (frame == lbl_8046486C[14]) {
            self->vtable->setState(self, 14);
        } else if (frame == lbl_8046486C[15]) {
            self->vtable->setState(self, 15);
        } else if (frame == lbl_8046486C[16]) {
            self->vtable->setState(self, 16);
        } else if (frame == lbl_8046486C[17]) {
            self->vtable->setState(self, 17);
        }
        break;
    default:
        if (frame == lbl_8046486C[2]) {
            self->vtable->setState(self, 2);
        } else if (frame == lbl_8046486C[3]) {
            self->vtable->setState(self, 3);
        } else if (frame == lbl_8046486C[4]) {
            self->vtable->setState(self, 4);
        } else if (frame == lbl_8046486C[5]) {
            self->vtable->setState(self, 5);
        } else if (frame == lbl_8046486C[6]) {
            self->vtable->setState(self, 6);
        } else if (frame == lbl_8046486C[7]) {
            self->vtable->setState(self, 7);
        } else if (frame == lbl_8046486C[9]) {
            self->vtable->setState(self, 9);
        } else if (frame == lbl_8046486C[10]) {
            self->vtable->setState(self, 10);
        }
        break;
    }
}
