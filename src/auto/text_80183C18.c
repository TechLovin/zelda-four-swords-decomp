// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;
typedef struct UnkActor {
    /* 0x00 */ u8 unk_0x0[0xC];
    /* 0x0C */ Vec3f mPosition;
} UnkActor;
typedef struct UnkActorList {
    /* 0x00 */ s32 mIds[0x20];
    /* 0x80 */ s32 mCount;
} UnkActorList;


UnkActorList* fn_80212AC0(void);
void fn_80212AF0(UnkActorList* self, Vec3f* position);
void fn_801F5790(UnkActor* self);
void fn_80183C18(UnkActor* self) {
    fn_80212AF0(fn_80212AC0(), &self->mPosition);
    fn_801F5790(self);
}
