// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_80128F10 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ f32 unk_0x238;
} UnkStruct_80128F10;

typedef struct UnkStruct_801186B0 {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
    /* 0x2 */ u8 unk_0x2;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
} UnkStruct_801186B0;

// Built by fn_80119DD0.
typedef struct UnkStruct_80119E5C {
    /* 0x0 */ u8 unk_0x0;
    /* 0x1 */ u8 unk_0x1;
    /* 0x2 */ u8 unk_0x2;
    /* 0x4 */ s32 unk_0x4; // frame
} UnkStruct_80119E5C;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x179];
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 unk_0x17A[0x1D4 - 0x17A];
    /* 0x1D4 */ f32 unk_0x1D4;
    /* 0x1D8 */ f32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC[0x840 - 0x1DC];
    /* 0x840 */ u8 unk_0x840;
    /* 0x844 */ Vec2f unk_0x844;
    /* 0x84C */ Vec2f unk_0x84C;
    /* 0x854 */ f32 unk_0x854;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10_30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x28C - 0x285];
    /* 0x28C */ f32 unk_0x28C;
} UnkStruct_8053AB10_30;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x30 - 0x28];
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
} UnkStruct_8053AB10;

typedef struct UnkStruct_8044C028 UnkStruct_8044C028;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_8044C028* lbl_8053AF38;
extern void* lbl_8053AF80;
extern const f32 lbl_8053CAE8;
extern const f32 lbl_8053CAF8;
extern const f32 lbl_8053CAFC;
extern const f32 lbl_8053CB00;
extern const f32 lbl_8053CB04;
extern const f32 lbl_8053CB08;
extern const f32 lbl_8053CB0C;
extern const f32 lbl_8053CB10;
extern const f32 lbl_8053CB14;
extern const f32 lbl_8053CB18;

void fn_8010DF78(UnkStruct_80128F10* self);
void fn_801183BC(UnkStruct_801186B0* self);
BOOL fn_801186B0(UnkStruct_801186B0* self, s32 arg1);
UnkStruct_801186B0* fn_8011921C(void); /* returns a lazily constructed singleton */
UnkStruct_80119E5C* fn_80119DD0(void); /* returns a lazily constructed singleton */
void fn_80128728(UnkStruct_80128F10* self, u32 state);
s32 fn_801CD950(f32* value, f32 target, f32 step);
void fn_8022FE80(s32 player, s32 layer, s32 id, u8 arg3, u8 arg4);
u8 fn_803865B8(s32 player);
u8 fn_80388EEC(s32 player);
void fn_8044C028(UnkStruct_8044C028* self, f32 value);
void fn_80458F9C(void* self, u32 fadeCount);

static inline BOOL setCameraRange(f32 x0, f32 y0, f32 x1, f32 y1, f32 arg4) {
    UnkStruct_8053AB10_24* camera = lbl_8053AB10->unk_0x24;
    u8 result = FALSE;

    if (camera->unk_0x840 == 0) {
        camera->unk_0x840 = result = TRUE;
        camera->unk_0x844.x = x0;
        camera->unk_0x844.y = y0;
        camera->unk_0x84C.x = x1;
        camera->unk_0x84C.y = y1;
        camera->unk_0x854 = arg4;
        camera->unk_0x1D8 = camera->unk_0x1D4 = lbl_8053CAFC;
    }
    return result;
}

static inline void UnkStruct_80119E5C_setUnk1(UnkStruct_80119E5C* self, u8 value) {
    self->unk_0x1 = value;
}

static inline BOOL setUnk28C(f32 value) {
    UnkStruct_8053AB10_30* self = lbl_8053AB10->unk_0x30;
    u8 result = FALSE;

    if (self->unk_0x284 == 0) {
        self->unk_0x284 = result = TRUE;
        self->unk_0x28C = value;
    }
    return result;
}

void fn_80128CCC(UnkStruct_80128F10* self) {
    fn_8010DF78(self);

    lbl_8053AB10->unk_0x24->unk_0x179 = 1;
    setCameraRange(self->mPos.x, self->mPos.y - lbl_8053CAF8, self->mPos.x, lbl_8053CAF8 + self->mPos.y,
                   lbl_8053CAE8);

    if (self->mState <= 9) {
        setUnk28C(lbl_8053CB00);
    }
    if (self->mState >= 1 && self->mState <= 3) {
        fn_8044C028(lbl_8053AF38, self->unk_0x238);
    }

    switch (self->mState) {
    case 0:
        if (!fn_8011921C()->unk_0x0) {
            fn_80458F9C(lbl_8053AF80, 60);
            fn_801186B0(fn_8011921C(), 12);
        }
        break;
    case 1:
        fn_801CD950(&self->unk_0x238, lbl_8053CB04, lbl_8053CB08);
        if (!fn_80119DD0()->unk_0x0) {
            fn_80128728(self, 2);
        }
        break;
    case 2:
        if (fn_801CD950(&self->unk_0x238, lbl_8053CB0C, lbl_8053CB08) == 0) {
            fn_80128728(self, 3);
        }
        break;
    case 3:
        fn_801CD950(&self->unk_0x238, lbl_8053CB10, lbl_8053CB08);
        if (fn_80119DD0()->unk_0x4 >= 179) {
            fn_801183BC(fn_8011921C());
            UnkStruct_80119E5C_setUnk1(fn_80119DD0(), 1);
        }
        break;
    case 4:
        break;
    case 5:
        fn_8022FE80(0, self->mLayer, self->mId, 1, 0);
        if (fn_803865B8(0)) {
            fn_80388EEC(0);
            fn_801183BC(fn_8011921C());
        }
        break;
    case 6:
        fn_801CD950(&self->unk_0x234, lbl_8053CB14, lbl_8053CB18);
        break;
    case 7:
        fn_8022FE80(0, self->mLayer, self->mId, 1, 0);
        if (fn_803865B8(0)) {
            fn_80388EEC(0);
            fn_801183BC(fn_8011921C());
        }
        break;
    case 8:
    case 9:
    case 10:
        break;
    }
}
