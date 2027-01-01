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

    Vec3f& operator+=(const Vec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
        return *this;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

static inline Vec3f operator+(const Vec3f& a, const Vec3f& b) {
    Vec3f sum(a);

    sum += b;
    return sum;
}

struct Rect {
    void set(f32 left_, f32 top_, f32 right_, f32 bottom_) {
        left = left_;
        top = top_;
        right = right_;
        bottom = bottom_;
    }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
};

struct UnkActor_8035B0E0 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect mRect; // relative to mPos
    /* 0x070 */ u8 unk_0x070[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x108 - 0x94];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s16 unk_0x230;
    /* 0x234 */ ResTIMG* mTexture;
    /* 0x238 */ s16 unk_0x238;
    /* 0x23A */ s16 unk_0x23A;
    /* 0x23C */ s16 unk_0x23C;
    /* 0x23E */ s16 unk_0x23E;
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ u8 unk_0x244;
    /* 0x245 */ u8 unk_0x245;
    /* 0x246 */ u8 unk_0x246[4];
    /* 0x24A */ u8 unk_0x24A[4];
    /* 0x24E */ u8 unk_0x24E;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254[0x258 - 0x254];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C[4];
    /* 0x26C */ s32 unk_0x26C[4];

    s32 getType() const { return mParams & 0x7F; }
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AC98;
extern const char* lbl_8053A1B8[2]; /* texture names by type */
extern const u16 lbl_80542868;      /* 0x360 */
extern const f32 lbl_8054286C;      /* 0.0f */
extern const f32 lbl_80542870;      /* 16.0f */

void fn_802A381C(void* self, const Vec3f* pos, s32 layer, s32 tile);
}

static inline void fillTiles(UnkActor_8035B0E0* self, const Vec3f& start, u16 tile) {
    s32 i;
    s32 j;
    Vec3f pos(start);

    self->unk_0x258 = 0;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 6; j++) {
            fn_802A381C(lbl_8053AC98, &pos, self->mLayer, tile);
            pos.y += 16.0f;
        }
        pos.y = start.y;
        pos.x += 16.0f;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8035B0E0(UnkActor_8035B0E0* self) {
    self->mTexture = (ResTIMG*)lbl_8053AAF8->unk_0xA4->getResource('????', lbl_8053A1B8[self->getType()]);
    self->mRect.set(-self->mTexture->width / 2, -self->mTexture->height / 2, self->mTexture->width / 2,
                    self->mTexture->height / 2);
    self->unk_0x108 = 0;
    self->unk_0x230 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23A = 0;
    self->unk_0x23C = 0;
    self->unk_0x23E = 24;
    self->unk_0x240 = 0.0f;
    self->unk_0x244 = 0;
    self->unk_0x245 = 0;
    self->unk_0x24E = 0;
    for (s32 i = 0; i < 4; i++) {
        self->unk_0x246[i] = 0;
        self->unk_0x24A[i] = 0;
    }
    self->unk_0x250 = 0;
    self->unk_0x26C[0] = 0;
    for (s32 i = 0; i < 4; i++) {
        self->unk_0x25C[i] = 0;
    }
    for (s32 i = 0; i < 4; i++) {
        self->unk_0x26C[i] = 0;
    }

    Vec3f start(self->mPos + Vec3f(self->mRect.left, self->mRect.top, 0.0f));
    Vec3f pos(start);
    u16 tile = lbl_80542868;

    self->unk_0x258 = 0;
    for (s32 i = 0; i < 6; i++) {
        for (s32 j = 0; j < 6; j++) {
            fn_802A381C(lbl_8053AC98, &pos, self->mLayer, tile);
            pos.y += 16.0f;
        }
        pos.y = start.y;
        pos.x += 16.0f;
    }
}
#pragma cplusplus reset
