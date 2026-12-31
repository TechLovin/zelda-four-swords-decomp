// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkActor UnkActor;

typedef struct UnkActorVtbl {
    u8 unk_0x00[0xC4];
    u8 (*unk_0xC4)(UnkActor* self);
} UnkActorVtbl;

struct UnkActor {
    UnkActorVtbl* vtbl;
};

extern const f32 lbl_8053C9B4;
extern const f32 lbl_8053C9B8;
extern const f32 lbl_8053C9BC;

s32 fn_80230CFC(s32 arg0);
