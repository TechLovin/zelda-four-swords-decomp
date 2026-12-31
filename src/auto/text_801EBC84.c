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

struct UnkStruct_80215ECC {
    /* 0x00 */ s32 count;
    /* 0x04 */ u8 unk_0x4[0x9C];
    /* 0xA0 */ u8 unk_0xA0;
};

struct UnkActor_801EBC84 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x138 - 0x18];
    /* 0x138 */ void* unk_0x138;
    /* 0x13C */ u8 unk_0x13C[0x248 - 0x13C];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x280 - 0x24C];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ u8 unk_0x284[0x2B6 - 0x284];
    /* 0x2B6 */ u16 unk_0x2B6;
    /* 0x2B8 */ UnkStruct_80215ECC unk_0x2B8;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const char lbl_80469CC8[]; /* "kage_sob.bin" */
extern const char lbl_80469CD8[]; /* "enemy_gc_sob.bin" */
extern const f32 lbl_8053F6B8;

void fn_801ED828(u16* timer);
void fn_801EF830(s32 layer, Vec3f* pos, void* arg2, s32 arg3, const char* sobName, s32 index, s32 arg6);
void fn_80215ECC(UnkStruct_80215ECC* self);
void fn_802F86CC(void* arg0, Vec3f* pos, void* sob, s32 index, f32 scaleX, f32 scaleY, void* params);
void fn_801EBC84(UnkActor_801EBC84* self);
}

void fn_801EBC84(UnkActor_801EBC84* self) {
    s32 index;

    if (self->unk_0x138 == NULL) {
        fn_801EF830(self->mLayer, &self->mPos, NULL, 0, lbl_80469CC8, 0, 0);
    }

    index = self->unk_0x280 + 0x319;
    if (self->mLayer < 8) {
        void* sob = lbl_8053AAF8->unk_0xA4->getResource('SOB ', lbl_80469CD8);
        fn_802F86CC(lbl_8053AB10->unk_0x20, &self->mPos, sob, index, lbl_8053F6B8, lbl_8053F6B8, NULL);
    }

    fn_801ED828(&self->unk_0x2B6);

    switch (self->mState) {
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        fn_80215ECC(&self->unk_0x2B8);
        break;
    }
}
