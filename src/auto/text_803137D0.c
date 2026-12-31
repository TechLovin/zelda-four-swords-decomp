// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x1A0 - 0x94];
    /* 0x1A0 */ u32 mType; /* four-character code */
    /* 0x1A4 */ u8 unk_0x1A4[0x24C - 0x1A4];
    /* 0x24C */ f32 mAreaStartX;
    /* 0x250 */ f32 mAreaStartY;
    /* 0x254 */ f32 mAreaEndX;
    /* 0x258 */ f32 mAreaEndY;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ u8 unk_0x274[0x278 - 0x274];
    /* 0x278 */ s32 unk_0x278; /* index of the 'GNEF' actor */
} UnkActor;

typedef struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor* mActors[0x400];
    /* 0x1008 */ s32 mActorCount;
} UnkActorManager;

extern const f32 lbl_80541800;
extern const f32 lbl_80541804; /* 8.0f */
extern const f32 lbl_80541810;
extern const f32 lbl_8054185C; /* -64.0f */
extern const f32 lbl_80541860; /* -16.0f */
extern const f32 lbl_80541864;
extern const f32 lbl_80541868;
extern const f32 lbl_8054186C; /* 100.0f */

UnkActorManager* fn_801F856C(void); /* actor manager */

static inline s32 UnkActorManager_getActorCount(const UnkActorManager* self) {
    return self->mActorCount;
}

static inline UnkActor* UnkActorManager_getActor(const UnkActorManager* self, s32 index) {
    return self->mActors[index];
}

void fn_803137D0(UnkActor* self) {
    const s32 actorCount = UnkActorManager_getActorCount(fn_801F856C());
    s32 i;
    s8 offsetX;
    s8 offsetY;

    for (i = 0; i < actorCount; i++) {
        UnkActor* actor = UnkActorManager_getActor(fn_801F856C(), i);

        if (actor != NULL && actor->mType == 'GNEF') {
            self->unk_0x278 = i;
            self->mPosX = actor->mPosX;
            self->mPosY = actor->mPosY;
        }
    }

    self->mAreaStartX = lbl_8054185C;
    self->mAreaStartY = lbl_80541860;
    self->mAreaEndX = lbl_80541864;
    self->mAreaEndY = lbl_80541868;
    self->mAreaStartX += self->mPosX;
    self->mAreaStartY += self->mPosY;
    self->mAreaEndX += self->mPosX;
    self->mAreaEndY += self->mPosY;

    offsetX = (u8)(self->mParams >> 12);
    if (offsetX == 0) {
        self->unk_0x25C = self->mPosX - lbl_80541800;
    } else {
        self->unk_0x25C = self->mPosX + offsetX;
    }

    offsetY = (u8)(self->mParams >> 4);
    if (offsetY == 0) {
        self->unk_0x260 = lbl_80541804 + (lbl_8054186C + self->mPosY);
    } else {
        self->unk_0x260 = self->mPosY + offsetY;
    }

    self->unk_0x264 = lbl_80541810;
    self->unk_0x268 = self->mPosX;
    self->unk_0x26C = self->mPosY;
    self->unk_0x270 = lbl_80541810;
}
