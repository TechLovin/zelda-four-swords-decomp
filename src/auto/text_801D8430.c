// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

class UnkActor_801D8430 {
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
    /* 0x2C */ virtual u8 unkVirtual_0x2C(f32 arg0, f32 arg1, f32 arg2);

    /* 0x004 */ u8 unk_0x004[0xC - 0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
};

struct UnkStruct_8053AB10_20 {
    /* 0x000 */ u8 unk_0x000[0x216];
    /* 0x216 */ u8 unk_0x216;
};

struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x1D4];
    /* 0x1D4 */ f32 unk_0x1D4;
    /* 0x1D8 */ f32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC[0x840 - 0x1DC];
    /* 0x840 */ u8 unk_0x840;
    /* 0x844 */ f32 unk_0x844;
    /* 0x848 */ f32 unk_0x848;
    /* 0x84C */ f32 unk_0x84C;
    /* 0x850 */ f32 unk_0x850;
    /* 0x854 */ f32 unk_0x854;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_20* unk_0x20;
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053F1CC; /* 0.0f */
extern const f32 lbl_8053F1D0; /* -16.0f */
extern const f32 lbl_8053F1D4; /* 50.0f */
extern const f32 lbl_8053F1D8; /* 1.0f */
extern const f32 lbl_8053F1DC; /* -1.0f */

void fn_801CDD58(UnkActor_801D8430* self);
}

static inline void setCameraTarget(UnkStruct_8053AB10_24* camera, const f32& x, const f32& y) {
    if (camera->unk_0x840 == 0) {
        camera->unk_0x840 = 1;
        camera->unk_0x844 = camera->unk_0x84C = x;
        camera->unk_0x848 = camera->unk_0x850 = y;
        camera->unk_0x854 = lbl_8053F1D8;
        camera->unk_0x1D4 = lbl_8053F1DC;
        camera->unk_0x1D8 = lbl_8053F1DC;
    }
}

extern "C" void fn_801D8430(UnkActor_801D8430* self) {
    if (self->unkVirtual_0x2C(lbl_8053F1CC, lbl_8053F1D0, lbl_8053F1D4)) {
        setCameraTarget(lbl_8053AB10->unk_0x24, self->mPosX, self->mPosY);
        lbl_8053AB10->unk_0x20->unk_0x216 = 1;
    } else {
        fn_801CDD58(self);
    }
}
