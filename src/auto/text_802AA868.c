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

struct UnkVec3 {
    UnkVec3(f32 _x, f32 _y, f32 _z) {
        x = _x;
        y = _y;
        z = _z;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct UnkActor_802AA868 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ UnkVec3 mPos;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u16 mTile;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern void* lbl_8053AC98;
extern const char lbl_8046C860[]; /* "bg_tenso_sch.bin" */
extern const f32 lbl_80540888;    /* 16.0f */
extern const f32 lbl_8054088C;    /* 0.0f */

s32 fn_80226AE0(const UnkVec3* pos, s32 layer);
/* Replaces the tile under pos. */
void fn_802A3884(void* self, const UnkVec3& pos, s32 unused, s32 layer, s32 tile);
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 bit);
s32 fn_802F9908(void* self, s32 layer, s32 index);
void fn_802FA160(void* arg0, void* sch, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void fn_802AA868(UnkActor_802AA868* self);
}

void fn_802AA868(UnkActor_802AA868* self) {
    self->unk_0x234 = (self->unk_0x90 >> 22) & 0x1F;
    self->unk_0x23C = (self->unk_0x90 >> 17) & 0x1F;
    self->unk_0x230 = 0;
    self->mTile = fn_802F9908(lbl_8053AB10->unk_0x20, self->mLayer, fn_80226AE0(&self->mPos, self->mLayer));

    if (fn_802D800C(fn_802D6A9C(), self->unk_0x234)) {
        fn_802A3884(lbl_8053AC98, self->mPos, 0, self->mLayer, self->mTile);

        s32 upperLayer = self->mLayer + 1;
        UnkVec3 upperPos(self->mPos.x, self->mPos.y - lbl_80540888, lbl_8054088C);
        fn_802A3884(lbl_8053AC98, upperPos, 0, upperLayer, 0);

        void* sch = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_8046C860);
        fn_802FA160(lbl_8053AB10->unk_0x20, sch, 0x180, 0, 0x40, 0xC0);
        self->unk_0x11C = 0;
    } else {
        void* sch = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_8046C860);
        fn_802FA160(lbl_8053AB10->unk_0x20, sch, 0, 0, 0x40, 0xC0);
    }
}
