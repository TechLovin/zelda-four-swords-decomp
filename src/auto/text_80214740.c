// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f Vec3f;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x524];
    /* 0x524 */ u32 mFlags;
} UnkActor;

typedef struct UnkStruct_80214740 {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ UnkActor* mActor;
} UnkStruct_80214740;

typedef struct UnkStruct_801C0D70 {
    /* 0x00 */ u8 unk_0x00[0x50];
    /* 0x50 */ s32 unk_0x50;
} UnkStruct_801C0D70;

extern const u16 lbl_8053FB90[3];
extern const u16 lbl_8053FB98[3];
extern const f32 lbl_8053FBA4;

UnkStruct_801C0D70* fn_801C0D70(void);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801CDCD0(UnkActor* actor, s32 layer, const Vec3f* pos, u32 soundId);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
