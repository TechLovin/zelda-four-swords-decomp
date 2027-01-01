// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef enum UnkMode {
    UNK_MODE_7 = 7,
    UNK_MODE_8 = 8,
    UNK_MODE_9 = 9,
    UNK_MODE_A = 0xA,
    UNK_MODE_B = 0xB,
    UNK_MODE_C = 0xC,
    UNK_MODE_16 = 0x16
} UnkMode;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ UnkMode unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x2F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x1A0];
    /* 0x1A0 */ u32 mType;
} UnkActor;

typedef struct UnkActorIds {
    /* 0x000 */ u8 unk_0x000[0x180];
    /* 0x180 */ s32 mIds[4]; // actor ids, -1 if none
} UnkActorIds;

typedef struct UnkStruct_803913E0 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0x4];
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ u8 unk_0x18[0xD];
    /* 0x25 */ u8 unk_0x25;
    /* 0x26 */ u16 unk_0x26;
    /* 0x28 */ u8 unk_0x28[0x18];
    /* 0x40 */ u8 unk_0x40;
    /* 0x41 */ u8 unk_0x41;
    /* 0x42 */ u8 unk_0x42;
    /* 0x43 */ u8 unk_0x43;
    /* 0x44 */ u8 unk_0x44[0x4];
    /* 0x48 */ UnkActorIds* unk_0x48;
    /* 0x4C */ UnkActorIds* unk_0x4C;
} UnkStruct_803913E0;

#pragma cplusplus on
extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
u8 fn_802EB27C(UnkActor* self);
}

static inline bool isRemapMode7F(UnkStruct_8053AAF8* self) {
    return (self->unk_0x4C == UNK_MODE_7 || self->unk_0x4C == UNK_MODE_8 || self->unk_0x4C == UNK_MODE_9 ||
            self->unk_0x4C == UNK_MODE_16 || self->unk_0x4C == UNK_MODE_A || self->unk_0x4C == UNK_MODE_B)
               ? true
               : false;
}

static inline bool isRemapMode(UnkStruct_8053AAF8* self) {
    return (self->unk_0x4C == UNK_MODE_7 || self->unk_0x4C == UNK_MODE_8 || self->unk_0x4C == UNK_MODE_9 ||
            self->unk_0x4C == UNK_MODE_16 || self->unk_0x4C == UNK_MODE_A || self->unk_0x4C == UNK_MODE_B ||
            self->unk_0x4C == UNK_MODE_C)
               ? true
               : false;
}

static inline bool isRemapped(void) {
    if (lbl_8053AAF8->unk_0x7F) {
        return isRemapMode7F(lbl_8053AAF8);
    }
    return isRemapMode(lbl_8053AAF8);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803913E0(UnkStruct_803913E0* self) {
    self->unk_0x08 = 0;
    self->unk_0x25 = 0;
    self->unk_0x26 = 0;
    self->unk_0x41 = 0;
    self->unk_0x40 = 1;
    self->unk_0x10 = 0;
    self->unk_0x14 = 0;
    self->unk_0x42 = 0;
    self->unk_0x43 = 0;

    for (s32 i = 0; i < 4; i++) {
        s32 id = self->unk_0x48->mIds[i];
        if (id >= 0) {
            if (isRemapped() == true) {
                UnkActor* actor = (UnkActor*)fn_801F666C(fn_801F856C(), id);
                if (actor != NULL && actor->mType == 'TKRA') {
                    fn_802EB27C(actor);
                }
            }
            self->unk_0x48->mIds[i] = -1;
        }

        id = self->unk_0x4C->mIds[i];
        if (id >= 0) {
            if (isRemapped() == true) {
                UnkActor* actor = (UnkActor*)fn_801F666C(fn_801F856C(), id);
                if (actor != NULL && actor->mType == 'TKRA') {
                    fn_802EB27C(actor);
                }
            }
            self->unk_0x4C->mIds[i] = -1;
        }
    }
}
#pragma cplusplus reset
