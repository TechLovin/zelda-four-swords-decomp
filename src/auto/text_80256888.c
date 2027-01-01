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

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct ResTIMG {
    /* 0x0 */ u8 format;
    /* 0x1 */ u8 transparency;
    /* 0x2 */ u16 width;
    /* 0x4 */ u16 height;
};

struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
};

struct UnkVec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;

    void set(f32 l, f32 t, f32 r, f32 b) {
        left = l;
        top = t;
        right = r;
        bottom = b;
    }
};

struct UnkActor_80256888 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ UnkVec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ UnkVec3f mBasePos;
    /* 0x030 */ u8 unk_0x030[0x60 - 0x30];
    /* 0x060 */ UnkRect mRect;
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0x108 - 0x9C];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s16 unk_0x238;
    /* 0x23A */ s16 mAngle;
    /* 0x23C */ ResTIMG* mTexture;

    s32 getType() const { return mParams & 0x7F; }
    s32 getVariant() const { return (mParams >> 17) & 0x1F; }
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const char* lbl_804A6F48[9]; /* texture names, by type */
extern SinCosEntry lbl_8052EBC0[];  /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_805400B4;      /* 64.0f */
}

extern "C" void fn_80256888(UnkActor_80256888* self) {
    if (((self->mParams >> 17) & 0x1F) == 0) {
        self->mParams |= 0x20000;
    }
    self->mTexture = (ResTIMG*)lbl_8053AAF8->unk_0xA4->getResource('????', lbl_804A6F48[self->getType()]);
    self->mRect.set(-self->mTexture->width / 2, -self->mTexture->height / 2, self->mTexture->width / 2,
                    self->mTexture->height / 2);
    self->unk_0x108 = 0;
    self->unk_0x230 = 0;
    self->unk_0x238 = 0;
    self->mAngle = 0;
    if (self->getType() == 8) {
        self->mPos.x = lbl_805400B4 * lbl_8052EBC0[(u16)self->mAngle >> 5].cos + self->mBasePos.x;
        self->mPos.y = lbl_805400B4 * lbl_8052EBC0[(u16)self->mAngle >> 5].sin + self->mBasePos.y;
    }
    if (self->getType() == 6 || self->getType() == 7) {
        self->unk_0x234 = 60;
    } else {
        self->unk_0x234 = 0;
    }
    if (self->getType() == 7) {
        self->mDirection = 3;
    } else {
        self->mDirection = 0;
    }
}
#pragma cplusplus reset
