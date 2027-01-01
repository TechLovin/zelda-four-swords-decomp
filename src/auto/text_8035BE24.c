// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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

/* a part spawned by the actor below */
struct UnkPart_8035BE24 {
    /* 0x000 */ u8 unk_0x000[0x23C];
    /* 0x23C */ s32 unk_0x23C; // id of the actor it belongs to
};

/* same actor as in text_8035BB20.c */
struct UnkActor_8035BE24 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 unk_0x234[0x23C - 0x234];
    /* 0x23C */ Vec3f unk_0x23C; // center of the camera range
    /* 0x248 */ u8 unk_0x248[0x254 - 0x248];
    /* 0x254 */ f32 unk_0x254; // half height of the camera range
    /* 0x258 */ u8 unk_0x258[0x278 - 0x258];
    /* 0x278 */ s32 unk_0x278; // id of the 'EZLD' actor
    /* 0x27C */ s32 unk_0x27C[6]; // ids of the 'EMIK' actors
    /* 0x294 */ s32 unk_0x294; // id of the 'ELNK' actor
};

struct UnkStruct_8053AAF8;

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

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_805428D4; /* 0.0f */
extern const f32 lbl_805428EC; /* 1.0f */
extern const f32 lbl_805428F4; /* -1.0f */
extern const f32 lbl_805428F8; /* -37.0f */
extern const f32 lbl_805428FC; /* -48.0f */
extern const f32 lbl_80542900; /* 200.0f */

void fn_801365C8(UnkStruct_8053AAF8* self, u8 arg1);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f& pos, s32 params, s32 arg5, s32 arg6);
s32 fn_80230498(s32 index, const Vec3f& pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
}

static inline void setCameraRange(UnkStruct_8053AB10_24* camera, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (camera->unk_0x840 == 0) {
        camera->unk_0x840 = 1;
        camera->unk_0x844 = x0;
        camera->unk_0x848 = y0;
        camera->unk_0x84C = x1;
        camera->unk_0x850 = y1;
        camera->unk_0x854 = lbl_805428EC;
        camera->unk_0x1D4 = lbl_805428F4;
        camera->unk_0x1D8 = lbl_805428F4;
    }
}

static inline UnkPart_8035BE24* getPart(s32 id) {
    return (UnkPart_8035BE24*)fn_801F666C(fn_801F856C(), id);
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8035BE24(UnkActor_8035BE24* self) {
    s32 zeldaId;
    s32 id;
    s32 i;

    fn_801365C8(lbl_8053AAF8, 0);

    lbl_8053AB10->unk_0x24->unk_0x179 = 1;
    setCameraRange(lbl_8053AB10->unk_0x24, self->unk_0x23C.x, self->unk_0x23C.y - self->unk_0x254,
                   self->unk_0x23C.x, self->unk_0x23C.y + self->unk_0x254);

    self->unk_0x278 = fn_801F9484(fn_801F856C(), 'EZLD', self->mLayer,
                                  self->mPos + Vec3f(lbl_805428D4, lbl_805428F8, lbl_805428D4), 0, -1, -1);
    zeldaId = self->unk_0x278;
    if (zeldaId >= 0) {
        UnkPart_8035BE24* part = getPart(zeldaId);
        part->unk_0x23C = self->mId;
    }

    for (i = 0; i < 6; i++) {
        self->unk_0x27C[i] = fn_801F9484(fn_801F856C(), 'EMIK', self->mLayer, self->mPos, i, -1, -1);
        id = self->unk_0x27C[i];
        if (id >= 0) {
            UnkPart_8035BE24* part = getPart(id);
            part->unk_0x23C = self->mId;
        }
    }

    self->unk_0x294 = fn_801F9484(fn_801F856C(), 'ELNK', self->mLayer,
                                  self->mPos + Vec3f(lbl_805428FC, lbl_80542900, lbl_805428D4), self->unk_0x278, -1, -1);
    id = self->unk_0x294;
    if (id >= 0) {
        UnkPart_8035BE24* part = getPart(id);
        part->unk_0x23C = self->mId;
    }

    fn_80230498(0, self->mPos + Vec3f(lbl_805428D4, lbl_80542900, lbl_805428D4), 0, 0xFF, -0x80, -0x80, 1);
    for (i = 0; i < 3; i++) {
        fn_80230498(i + 1, self->mPos + Vec3f(lbl_805428D4, lbl_80542900, lbl_805428D4), 0, 0xFF, -0x80, -0x80, 1);
    }
    self->mState = 1;
}
#pragma cplusplus reset
