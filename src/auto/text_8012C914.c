// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }
    Vec3f(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    Vec3f& operator=(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
        return *this;
    }

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

static inline Vec3f operator+(const Vec3f& a, const Vec3f& b) {
    Vec3f sum(a);

    sum += b;
    return sum;
}

/* same class as in text_8012C73C.c */
struct UnkClass_8012B0D8 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x070[0x230 - 0x70];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ Vec3f unk_0x238; // center of the camera range
    /* 0x244 */ u8 unk_0x244[0x248 - 0x244];
    /* 0x248 */ f32 unk_0x248; // half height of the camera range
    /* 0x24C */ u8 unk_0x24C[0x250 - 0x24C];
    /* 0x250 */ s32 unk_0x250; // timer
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258; // frames until the music starts
    /* 0x25C */ Vec3f unk_0x25C[6]; // on an ellipse around mPos
    /* 0x2A4 */ s32 unk_0x2A4[6];
    /* 0x2BC */ s32 unk_0x2BC; // timer
    /* 0x2C0 */ s32 unk_0x2C0;
    /* 0x2C4 */ s32 unk_0x2C4;
    /* 0x2C8 */ u8 unk_0x2C8[0x388 - 0x2C8];
    /* 0x388 */ s32 unk_0x388[4];
    /* 0x398 */ s32 unk_0x398[4];
    /* 0x3A8 */ s32 unk_0x3A8[4];
    /* 0x3B8 */ u8 unk_0x3B8[0x3F4 - 0x3B8];
    /* 0x3F4 */ f32 unk_0x3F4; // top of the screen the actor is on
    /* 0x3F8 */ f32 unk_0x3F8; // middle of that screen
    /* 0x3FC */ f32 unk_0x3FC;
    /* 0x400 */ f32 unk_0x400;
    /* 0x404 */ u8 unk_0x404;
};

struct SinCosEntry {
    f32 sin;
    f32 cos;
};

struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x179];
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 unk_0x17A[0x1D4 - 0x17A];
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
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
};

struct UnkStruct_8053AF80 {
    /* 0x00 */ u8 unk_0x00[0x58];
    /* 0x58 */ u32 unk_0x58; // sound ID of the current music
};

extern "C" {
extern const s32 lbl_804650B0[6];
extern const s16 lbl_804650D4[6];  /* angles */
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AD70;
extern UnkStruct_8053AF80* lbl_8053AF80;

void fn_80119998(void* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void* fn_80119DD0(void); /* returns a lazily constructed singleton */
void fn_8037AE00(void* self);
void fn_80458F9C(void* self, u32 fadeCount);
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

static inline void setCameraRange(UnkStruct_8053AB10_24* camera, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (camera->unk_0x840 == 0) {
        camera->unk_0x840 = 1;
        camera->unk_0x844 = x0;
        camera->unk_0x848 = y0;
        camera->unk_0x84C = x1;
        camera->unk_0x850 = y1;
        camera->unk_0x854 = 1.0f;
        camera->unk_0x1D4 = -1.0f;
        camera->unk_0x1D8 = -1.0f;
    }
}

static inline void focusCamera(const UnkClass_8012B0D8* self) {
    f32 bottom;
    f32 top;
    f32 x = self->unk_0x238.x;
    f32 y = self->unk_0x238.y;
    f32 halfHeight = self->unk_0x248;

    top = y - halfHeight;
    bottom = y + halfHeight;
    lbl_8053AB10->unk_0x24->unk_0x179 = 1;
    setCameraRange(lbl_8053AB10->unk_0x24, x, top, x, bottom);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8012C914(UnkClass_8012B0D8* self) {
    s32 i;

    fn_8037AE00(lbl_8053AD70);

    self->unk_0x3F4 = 384.0f * (s32)(self->mPos.y / 384.0f);
    self->unk_0x3F8 = 512.0f * (s32)(self->mPos.x / 512.0f) + 256.0f;
    self->mPos.x = self->unk_0x3F8;
    self->mPos.y = 250.0f + self->unk_0x3F4;
    self->mState = 0;
    self->unk_0x234 = 0;
    self->unk_0x248 = 130.0f;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x238.set(self->unk_0x3F8, 384.0f + self->unk_0x3F4 - 102.0f, 0.0f);
    self->unk_0x3FC = self->unk_0x400 = 0.0f;

    for (i = 0; i < 6; i++) {
        s16 angle = lbl_804650D4[i];

        self->unk_0x25C[i] = self->mPos + Vec3f(55.0f * cosShort(angle), 35.0f * sinShort(angle), 0.0f);
        self->unk_0x2A4[i] = lbl_804650B0[i];
    }
    self->unk_0x2BC = 0;
    self->unk_0x2C0 = 8;
    self->unk_0x2C4 = 0;

    self->unk_0x60 = -8.0f;
    self->unk_0x64 = -8.0f;
    self->unk_0x68 = 8.0f;
    self->unk_0x6C = 8.0f;

    if (lbl_8053AF80->unk_0x58 != 0x0100001C) {
        fn_80458F9C(lbl_8053AF80, 60);
        self->unk_0x258 = 60;
    }
    self->unk_0x404 = 0;
    for (i = 0; i < 4; i++) {
        self->unk_0x388[i] = 0;
        self->unk_0x398[i] = 0;
        self->unk_0x3A8[i] = 0;
    }

    fn_80119998(fn_80119DD0(), 150, 0, 0, 0, 0, 110, 0);
    self->unk_0x250 = 60;

    focusCamera(self);
}
#pragma cplusplus reset
