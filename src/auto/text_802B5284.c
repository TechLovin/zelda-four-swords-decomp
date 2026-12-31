// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkScene UnkScene;
typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct GXColor {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} GXColor; // size 0x4

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct UnkColor_802B5284 {
    /* 0x0 */ s32 r;
    /* 0x4 */ s32 g;
    /* 0x8 */ s32 b;
    /* 0xC */ s32 a;
} UnkColor_802B5284;

typedef struct UnkActor_802B5284 {
    /* 0x000 */ u8 unk_0x000[0x234];
    /* 0x234 */ JPABaseEmitter* unk_0x234;
    /* 0x238 */ JPABaseEmitter* unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x288 - 0x23C];
    /* 0x288 */ s32 unk_0x288; // state
    /* 0x28C */ u8 unk_0x28C[0x2E0 - 0x28C];
    /* 0x2E0 */ UnkColor_802B5284 unk_0x2E0;
    /* 0x2F0 */ u8 unk_0x2F0[0x300 - 0x2F0];
    /* 0x300 */ UnkColor_802B5284 unk_0x300;
} UnkActor_802B5284;

UnkScene* fn_802D6A9C(void);
void fn_802D6BF8(UnkScene* self, u8 value);
UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter);
void fn_8013A884(const GXColor* color);

static inline u32 packColor(s32 r, s32 g, s32 b, s32 a) {
    return (r << 24) | (g << 16) | (b << 8) | a;
}
