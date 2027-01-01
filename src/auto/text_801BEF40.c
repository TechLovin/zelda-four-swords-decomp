// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct Vec3f {
    Vec3f(f32 newX, f32 newY, f32 newZ) {
        x = newX;
        y = newY;
        z = newZ;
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
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    bool isInside(const Vec3f& pos) const { return pos.x >= x0 && pos.y >= y0 && pos.x < x1 && pos.y < y1; }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ TBox2 unk_0xCC; // layers 0-7
    /* 0xDC */ TBox2 unk_0xDC; // layers 8 and up

    const TBox2& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }
};

struct UnkEffect;
struct UnkActor;

// Same actor as in text_801BF380.c
struct UnkActor {
    virtual void unk_0x08();
    virtual void unk_0x0C();
    virtual void unk_0x10();
    virtual void unk_0x14();
    virtual void unk_0x18();
    virtual void unk_0x1C();
    virtual void unk_0x20();
    virtual void unk_0x24();
    virtual void unk_0x28();
    virtual void unk_0x2C();
    virtual void unk_0x30();
    virtual void unk_0x34();
    virtual void unk_0x38();
    virtual void unk_0x3C();
    virtual void unk_0x40();
    virtual void unk_0x44();
    virtual void unk_0x48();
    virtual bool isBlocked(s32 layer, const Vec3f& pos); // 0x4C
    virtual void unk_0x50();
    virtual void start(); // 0x54

    u32 checkFlags(u32 flags) const { return mFlags & flags; }
    void setFlags(u32 flags) { mFlags |= flags; }

    const Vec3f& getPos() const { return mPos; }
    inline void hitTiles();

    /* 0x000 vtable */
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x80 - 0x48];
    /* 0x080 */ TBox2 unk_0x080; // relative to mPos
    /* 0x090 */ u8 unk_0x090[0x94 - 0x90];
    /* 0x094 */ u16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0x114 - 0x96];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x11C - 0x118];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ u32 mFlags; // 0x400: started, 0x2000: to be deleted
    /* 0x234 */ u8 unk_0x234[0x24C - 0x234];
    /* 0x24C */ s32 unk_0x24C; // frames
    /* 0x250 */ u8 unk_0x250[0x2A8 - 0x250];
    /* 0x2A8 */ UnkEffect* mEmitter;
};

extern "C" {
extern f32 lbl_80534C00[]; // atan table
extern void* lbl_8053AC98;
extern const f32 lbl_8053ED00; // 1.0f
extern const f32 lbl_8053ED04; // 32768.0f / 3.1415927f
extern const f32 lbl_8053ED08; // 3.1415927f / 180.0f
extern const f32 lbl_8053ED0C; // 180.0f / 32768.0f

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
u8 fn_8013CAA4(UnkEffect* self, f32 angle);
u8 fn_8013CB44(UnkEffect* self, const Vec3f* pos, s32 arg2, s32 arg3, u8 arg4);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
u8 fn_801CCC78(Vec3f* pos, s32 layer);
void fn_801EE434(void* arg0);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);
void fn_802A20F0(void* self, Vec3f* pos, s32 arg2, s32 layer, s32 arg4, s32 arg5);
UnkScene* fn_802D6A9C(void);
void fn_801BEF40(UnkActor* self);
}

static inline s16 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053ED04;
}

static inline f32 angleToDegrees(s16 angle) {
    return lbl_8053ED0C * angle;
}

// Hits the tiles under the four corners of the box
inline void UnkActor::hitTiles() {
    Vec3f pos(mPos);

    pos.x = mPos.x + unk_0x080.x0;
    for (s32 i = 0; i < 2; i++) {
        pos.y = mPos.y + unk_0x080.y0;
        for (s32 j = 0; j < 2; j++) {
            if (fn_801CCC78(&pos, mLayer)) {
                fn_802A20F0(lbl_8053AC98, &pos, -1, mLayer, 0, 0);
            }
            pos.y += unk_0x080.y1 - unk_0x080.y0;
        }
        pos.x += unk_0x080.x1 - unk_0x080.x0;
    }
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801BEF40(UnkActor* self) {
    if (self->checkFlags(0x2000)) {
        fn_801EE434(self->mEmitter);
        self->mEmitter = 0;
        self->unk_0x11C = 0;
        return;
    }

    self->unk_0x24C++;
    if (self->unk_0x24C < 0) {
        self->unk_0x24C = 0;
    }

    if (!self->checkFlags(0x400)) {
        self->setFlags(0x400);
        self->start();
        return;
    }

    self->mPos += self->mVelocity;
    if (self->mEmitter != 0) {
        s32 arg3 = 1;
        if (self->unk_0x24C < 2) {
            arg3 = self->unk_0x094;
        }
        fn_8013CB44(self->mEmitter, &self->mPos, 0, arg3, 1);
        fn_8013CAA4(self->mEmitter, lbl_8053ED08 * angleToDegrees(atan2Angle(self->mVelocity.x, self->mVelocity.y)));
    }

    if (!fn_802D6A9C()->getLayerBox(self->mLayer).isInside(self->getPos())) {
        self->setFlags(0x2000);
        return;
    }

    if (self->isBlocked(self->mLayer, Vec3f(self->mPos.x + self->unk_0x080.x0, self->mPos.y + self->unk_0x080.y0, self->mPos.z)) ||
        self->isBlocked(self->mLayer, Vec3f(self->mPos.x + self->unk_0x080.x1, self->mPos.y + self->unk_0x080.y0, self->mPos.z)) ||
        self->isBlocked(self->mLayer, Vec3f(self->mPos.x + self->unk_0x080.x0, self->mPos.y + self->unk_0x080.y1, self->mPos.z)) ||
        self->isBlocked(self->mLayer, Vec3f(self->mPos.x + self->unk_0x080.x1, self->mPos.y + self->unk_0x080.y1, self->mPos.z))) {
        self->hitTiles();
        fn_8013CC50(self->mLayer, &self->mPos, 0x1E, 0, -1, 0, 0, 1, lbl_8053ED00);
        fn_8013CC50(self->mLayer, &self->mPos, 0x1F, 0, 0, 0, 0, 1, lbl_8053ED00);
        fn_801F0E34(self, 0x30061, 0);
        self->setFlags(0x2000);
        return;
    }

    fn_801F2B7C(self, self->unk_0x114, -1, 1);
}
#pragma cplusplus reset
