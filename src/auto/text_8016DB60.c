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

typedef struct UnkStruct_8016DB60 UnkStruct_8016DB60;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_8016A9EC(UnkStruct_8016DB60* self);
void fn_8016AA48(UnkStruct_8016DB60* self);
void fn_8016AAA4(UnkStruct_8016DB60* self);
void fn_8016AB00(UnkStruct_8016DB60* self);
void fn_8016AB5C(UnkStruct_8016DB60* self);
void fn_8016ABB8(UnkStruct_8016DB60* self);
void fn_8016AC14(UnkStruct_8016DB60* self);
void fn_8016AC70(UnkStruct_8016DB60* self);
void fn_8016ACCC(UnkStruct_8016DB60* self);
void fn_8016AD28(UnkStruct_8016DB60* self);
void fn_8016B054(UnkStruct_8016DB60* self);
void fn_8016B0B0(UnkStruct_8016DB60* self);
void fn_8016B248(UnkStruct_8016DB60* self);
void fn_8016B4D4(UnkStruct_8016DB60* self);
void fn_8016B8AC(UnkStruct_8016DB60* self);
void fn_8016B910(UnkStruct_8016DB60* self);
void fn_8016C2FC(UnkStruct_8016DB60* self);
void fn_8016CB14(UnkStruct_8016DB60* self);
void fn_8016D284(UnkStruct_8016DB60* self);
void fn_8016D2E0(UnkStruct_8016DB60* self);
void fn_8016D33C(UnkStruct_8016DB60* self);

#pragma cplusplus on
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
extern "C" void fn_8016DB60(UnkStruct_8016DB60* self) {
    if (isRemapped()) {
        fn_8016D33C(self);
        fn_8016D2E0(self);
        fn_8016D284(self);
        fn_8016CB14(self);
        fn_8016C2FC(self);
        fn_8016B910(self);
        fn_8016B8AC(self);
        fn_8016B4D4(self);
        fn_8016B248(self);
        fn_8016B0B0(self);
        fn_8016ACCC(self);
        fn_8016AD28(self);
        fn_8016AC70(self);
        fn_8016AC14(self);
        fn_8016B054(self);
        fn_8016ABB8(self);
        fn_8016AB5C(self);
        fn_8016AAA4(self);
        fn_8016A9EC(self);
        fn_8016AB00(self);
        fn_8016AA48(self);
    }
}
#pragma cplusplus reset
