// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

const u16 lbl_8046C4A8[16] = { 0x0000, 0x0400, 0x0800, 0x0C00, 0x1000, 0x1400, 0x1800, 0x1C00,
                               0x2000, 0x2400, 0x2800, 0x2C00, 0x3000, 0x3400, 0x3800, 0x3C00 };
const s32 lbl_8046C4C8[16] = { 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0 };
const f32 lbl_8046C508[4][2] = { { 16.0f, 0.0f }, { -16.0f, 0.0f }, { 0.0f, 16.0f }, { 0.0f, -16.0f } };
const u16 lbl_8046C528[3][5][4] = {
    {
        { 0x1B0, 0x1B0, 0x1B0, 0x1B0 },
        { 0x1B0, 0x1B0, 0x1B0, 0x1B0 },
        { 0x1B0, 0x1B0, 0x1B0, 0x1B0 },
        { 0x1B0, 0x1B0, 0x1B0, 0x1B0 },
        { 0, 0, 0, 0 },
    },
    {
        { 0x1B0, 0x1E1, 0x1E2, 0x1B0 },
        { 0x1B0, 0x1F1, 0x1F2, 0x1B0 },
        { 0x1FC, 0x1FD, 0x1FE, 0x1FF },
        { 0x20C, 0x20D, 0x20E, 0x20F },
        { 0, 0, 0, 0 },
    },
    {
        { 0x1B0, 0x04A, 0x04A, 0x1B0 },
        { 0x1B0, 0x04A, 0x04A, 0x1B0 },
        { 0x04B, 0x04A, 0x04A, 0x04C },
        { 0x1B0, 0x04D, 0x04D, 0x1B0 },
        { 0, 0, 0, 0 },
    },
};
const u16 lbl_8046C5A0[3][5][4] = {
    { { 0, 0, 0, 0 } },
    {
        { 0x1D0, 0x1D1, 0x1D2, 0x1D3 },
        { 0x1E0, 0x1E1, 0x1E2, 0x1E3 },
        { 0x1F0, 0x1F1, 0x1F2, 0x1F3 },
        { 0x200, 0x201, 0x202, 0x203 },
        { 0, 0, 0, 0 },
    },
    { { 0, 0, 0, 0 } },
};
const char lbl_8046C618[] = "bg_anim_b_sch.bin";
const char lbl_8046C62C[] = "bg_anim_sch.bin";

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

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0x40];
    /* 0x40 */ s32 unk_0x40;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xA4];
    /* 0xA4 */ JKRArchive* unk_0xA4;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
};

/* Animates the background tiles: one timer / frame pair per animated block. */
struct UnkStruct_802A3A0C {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ s32 mTimer;
    /* 0x0C */ s32 mFrame;
    /* 0x10 */ u8 unk_0x10[0x18 - 0x10];
    /* 0x18 */ s32 mSceneTimer;
    /* 0x1C */ s32 mSceneFrame;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;

UnkScene* fn_802D6A9C(void);
const char* fn_802D9C4C(void* scene); /* the scene's name */
void fn_802FA160(void* self, void* src, s32 offset, s32 index, s32 dstOffset, u32 size);
void fn_802A3A0C(UnkStruct_802A3A0C* self);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802A3A0C(UnkStruct_802A3A0C* self) {
    self->mTimer--;
    if (self->mTimer == 0) {
        self->mTimer = 10;
        self->mFrame += 2;
        if (self->mFrame >= 16) {
            self->mFrame = 0;
        }

        if (fn_802D6A9C()->unk_0x40 == 16) {
            s32 offset = lbl_8046C4A8[self->mFrame] + 0x4000;
            void* sch = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_8046C618);
            fn_802FA160(lbl_8053AB10->unk_0x20, sch, offset, 0, 0x3800, 0x800);
        } else {
            s32 offset = lbl_8046C4A8[self->mFrame];
            void* sch = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_8046C618);
            fn_802FA160(lbl_8053AB10->unk_0x20, sch, offset, 0, 0x3800, 0x800);
        }
    }

    self->mSceneTimer--;
    if (self->mSceneTimer == 0) {
        self->mSceneTimer = 10;
        self->mSceneFrame++;
        if (self->mSceneFrame >= 8) {
            self->mSceneFrame = 0;
        }

        const char* sceneName = fn_802D9C4C(fn_802D6A9C());
        if (sceneName[0] == 'l') {
            s32 offset = lbl_8046C4A8[self->mSceneFrame] + 0x2000;
            void* sch = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_8046C62C);
            fn_802FA160(lbl_8053AB10->unk_0x20, sch, offset, 0, 0x5800, 0x400);
            self->mSceneTimer = 20;
        } else if (sceneName[0] == 's' || sceneName[0] == 'w') {
            s32 offset = lbl_8046C4A8[self->mSceneFrame] + 0x6000;
            void* sch = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_8046C62C);
            fn_802FA160(lbl_8053AB10->unk_0x20, sch, offset, 0, 0x1C00, 0x400);
        } else if (sceneName[0] == 'k' || sceneName[0] == 'v') {
            if (self->mSceneFrame >= 4) {
                self->mSceneFrame = 0;
            }
            s32 offset = lbl_8046C4A8[self->mSceneFrame] + 0x1000;
            void* sch = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_8046C62C);
            fn_802FA160(lbl_8053AB10->unk_0x20, sch, offset, 0, 0x5C00, 0x400);
        } else if (fn_802D6A9C()->unk_0x40 == 27 || sceneName[0] == 'y') {
            if (self->mSceneFrame >= 4) {
                self->mSceneFrame = 0;
            }
            s32 offset = lbl_8046C4A8[self->mSceneFrame * 2] + 0x4000;
            void* sch = lbl_8053AAF8->unk_0xA4->getResource('SCH ', lbl_8046C62C);
            fn_802FA160(lbl_8053AB10->unk_0x20, sch, offset, 0, 0x5800, 0x800);
        }
    }
}
#pragma cplusplus reset
