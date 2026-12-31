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

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

struct UnkActor_80108494 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x198 - 0x18];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x248 - 0x19C];
    /* 0x248 */ s32 unk_0x248;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_80464014[]; /* "enemy_both2_sob.bin" */
extern const f32 lbl_8053C318; /* 1.0f */

void fn_801F5778(void);
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, void* params);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);
void fn_80108494(UnkActor_80108494* self);
}

void fn_80108494(UnkActor_80108494* self) {
    fn_801F5778();

    s32 index = self->unk_0x248 + 0x1AB;
    Vec3f* pos = &self->mPos;

    if (self->mLayer < 8) {
        void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_80464014);
        fn_802F86CC(lbl_8053AB10->unk_0x20, pos, sob, index, lbl_8053C318, lbl_8053C318, NULL);
    }

    fn_803075AC(self->unk_0x198, self->mLayer, &self->mPos, self->unk_0x248 + 0x1AB, 0, 1, -1, 0, 0, 0);
}
