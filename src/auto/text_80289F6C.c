// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
/* Class, slot and parameter names follow JSystem (inferred) */
class JKRArchive {
public:
    /* 0x08 */ virtual ~JKRArchive();
    /* 0x0C */ virtual void unmount();
    /* 0x10 */ virtual bool becomeCurrent(const char* path);
    /* 0x14 */ virtual void* getResource(const char* path);
    /* 0x18 */ virtual void* getResource(u32 type, const char* name);
};

struct ResTIMG {
    /* 0x0 */ u8 format;
    /* 0x1 */ u8 transparency;
    /* 0x2 */ u16 width;
    /* 0x4 */ u16 height;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkVec2 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;

    void set(f32 newX, f32 newY) {
        x = newX;
        y = newY;
    }
};

struct UnkStruct_80289F6C {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ f32 unk_0x00C;
    /* 0x010 */ f32 unk_0x010;
    /* 0x014 */ u8 unk_0x014[0x90 - 0x14];
    /* 0x090 */ u32 unk_0x090; /* placement parameters */
    /* 0x094 */ u8 unk_0x094[0x108 - 0x94];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ UnkVec2 unk_0x230; /* unk_0x238 in texture repeats */
    /* 0x238 */ UnkVec2 unk_0x238; /* size */
    /* 0x240 */ ResTIMG* unk_0x240;
    /* 0x244 */ u8 unk_0x244;

    /* length in tiles */
    s32 getLength() const { return (unk_0x090 >> 7) & 0x1F; }
    /* 0, 1: along y; 2, 3: along x */
    s32 getDirection() const { return (unk_0x090 >> 12) & 0x1F; }
    s32 getParam17() const { return (unk_0x090 >> 17) & 0x1F; }
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const char* lbl_8053A198;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80289F6C(UnkStruct_80289F6C* self) {
    if (self->getLength() == 0) {
        self->unk_0x090 |= 1 << 7;
    }
    if (self->getParam17() == 0) {
        self->unk_0x090 |= 1 << 17;
    }

    self->unk_0x240 = (ResTIMG*)lbl_8053AAF8->unk_0xA4->getResource('????', lbl_8053A198);
    self->unk_0x108 = 0;

    switch (self->getDirection()) {
    case 0:
        break;
    case 1:
        self->unk_0x00C += 16.0f;
        break;
    case 2:
        break;
    case 3:
        self->unk_0x010 += 16.0f;
        break;
    }

    if (self->getDirection() < 2) {
        self->unk_0x238.set(0.0f, 16.0f * self->getLength());
    } else {
        self->unk_0x238.set(16.0f * self->getLength(), 0.0f);
    }

    self->unk_0x230.set(self->unk_0x238.x / self->unk_0x240->width, self->unk_0x238.y / self->unk_0x240->height);
    self->unk_0x244 = 0;
}
#pragma cplusplus reset
