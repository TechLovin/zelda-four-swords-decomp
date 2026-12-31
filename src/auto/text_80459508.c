// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JASAudioReseter JASAudioReseter;
typedef struct JAISoundMgr JAISoundMgr;

/* The object lbl_8053AF80 points at (see text_80459AE4.c) */
typedef struct UnkStruct_8053AF80 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ JASAudioReseter* mReseter;
    /* 0x30 */ JAISoundMgr* mSoundMgr;
    /* 0x34 */ u8 unk_0x34[0x18];
    /* 0x4C */ f32 unk_0x4C;
    /* 0x50 */ f32 unk_0x50;
    /* 0x54 */ f32 unk_0x54;
    /* 0x58 */ s32 unk_0x58;
    /* 0x5C */ s32 unk_0x5C;
    /* 0x60 */ s32 unk_0x60;
    /* 0x64 */ s32 unk_0x64;
    /* 0x68 */ u8 unk_0x68;
    /* 0x69 */ s8 unk_0x69;
    /* 0x6A */ u8 unk_0x6A;
    /* 0x6B */ u8 unk_0x6B[0xA];
    /* 0x75 */ u8 unk_0x75;
    /* 0x78 */ s32 unk_0x78;
    /* 0x7C */ u8 unk_0x7C;
    /* 0x80 */ s32 unk_0x80;
    /* 0x84 */ s32 unk_0x84;
    /* 0x88 */ u8 unk_0x88;
    /* 0x89 */ u8 unk_0x89;
    /* 0x8A */ u8 unk_0x8A;
    /* 0x8B */ u8 unk_0x8B;
    /* 0x8C */ u8 unk_0x8C;
    /* 0x8D */ u8 unk_0x8D;
    /* 0x8E */ u8 unk_0x8E;
} UnkStruct_8053AF80;

extern const f32 lbl_80543EB4; /* 1.0f */

void fn_8002A640(JASAudioReseter* self);
void fn_8003C150(JAISoundMgr* self);

void fn_80459508(UnkStruct_8053AF80* self) {
    fn_8003C150(self->mSoundMgr);
    self->unk_0x4C = lbl_80543EB4;
    self->unk_0x50 = lbl_80543EB4;
    self->unk_0x54 = lbl_80543EB4;
    self->unk_0x58 = 0;
    self->unk_0x5C = 0;
    self->unk_0x60 = 0;
    self->unk_0x64 = -1;
    self->unk_0x68 = 0;
    self->unk_0x89 = 0;
    self->unk_0x69 = 0;
    self->unk_0x7C = 0;
    self->unk_0x6A = 0;
    self->unk_0x88 = 0;
    self->unk_0x8A = 0;
    self->unk_0x8B = 0;
    self->unk_0x8C = 0;
    self->unk_0x8D = 0;
    self->unk_0x8E = 0;
    self->unk_0x75 = 0;
    self->unk_0x78 = 0;
    fn_8002A640(self->mReseter);
}
