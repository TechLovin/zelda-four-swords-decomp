// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

#define ARRAY_HEADER_SIZE 16

typedef struct JUTTexture JUTTexture;

#pragma cplusplus on
class UnkClass_802FFBF8 {
public:
    /* 0x0 */ // vtable
    /* 0x8 */ virtual ~UnkClass_802FFBF8();
};

typedef struct UnkStruct_802FFBF8 {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ void* unk_0x0004[2];
    /* 0x000C */ void* unk_0x000C[3];
    /* 0x0018 */ void* unk_0x0018[3];
    /* 0x0024 */ void* unk_0x0024;
    /* 0x0028 */ void* unk_0x0028[4];
    /* 0x0038 */ void* unk_0x0038[4];
    /* 0x0048 */ void* unk_0x0048[16];
    /* 0x0088 */ void* unk_0x0088[4];
    /* 0x0098 */ void* unk_0x0098[4];
    /* 0x00A8 */ u8 unk_0x00A8[0xC8 - 0xA8];
    /* 0x00C8 */ void* unk_0x00C8[4];
    /* 0x00D8 */ u8 unk_0x00D8[0xF8 - 0xD8];
    /* 0x00F8 */ void* unk_0x00F8;
    /* 0x00FC */ UnkClass_802FFBF8* unk_0x00FC;
    /* 0x0100 */ void* unk_0x0100[2]; // grids of points, allocated with an array header
    /* 0x0108 */ void* unk_0x0108[2]; // allocated with an array header
    /* 0x0110 */ void* unk_0x0110;    // allocated with an array header
    /* 0x0114 */ u8 unk_0x0114[0x11C - 0x114];
    /* 0x011C */ void* unk_0x011C[4];
    /* 0x012C */ u8 unk_0x012C[0x238C - 0x12C];
    /* 0x238C */ void* unk_0x238C;
    /* 0x2390 */ u8 unk_0x2390[0xE428 - 0x2390];
    /* 0xE428 */ JUTTexture* unk_0xE428[10];
    /* 0xE450 */ u8 unk_0xE450[0x4];
    /* 0xE454 */ JUTTexture* unk_0xE454;
} UnkStruct_802FFBF8;

extern "C" {
extern u8 lbl_804AA858[]; /* vtable */

void dtor_80084580(void* ptr);                  /* operator delete */
void fn_800845A4(void* ptr);                    /* operator delete[] */
void dtor_80092364(JUTTexture* self, s16 flag); /* JUTTexture::~JUTTexture */
}

/* delete[] of an array allocated with a header */
static inline void deleteArray(void* array) {
    if (array != NULL) {
        fn_800845A4((char*)array - ARRAY_HEADER_SIZE);
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_802FFBF8* fn_802FFBF8(UnkStruct_802FFBF8* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AA858;
        dtor_80092364(self->unk_0xE454, 1);
        for (s32 i = 9; i >= 0; i--) {
            dtor_80092364(self->unk_0xE428[i], 1);
        }
        for (s32 i = 3; i >= 0; i--) {
            dtor_80084580(self->unk_0x011C[i]);
        }
        deleteArray(self->unk_0x0110);
        for (s32 i = 1; i >= 0; i--) {
            deleteArray(self->unk_0x0108[i]);
            deleteArray(self->unk_0x0100[i]);
        }
        fn_800845A4(self->unk_0x00F8);
        for (s32 i = 3; i >= 0; i--) {
            fn_800845A4(self->unk_0x00C8[i]);
            fn_800845A4(self->unk_0x0098[i]);
            fn_800845A4(self->unk_0x0088[i]);
        }
        for (s32 i = 15; i >= 0; i--) {
            fn_800845A4(self->unk_0x0048[i]);
        }
        for (s32 i = 3; i >= 0; i--) {
            fn_800845A4(self->unk_0x0038[i]);
            fn_800845A4(self->unk_0x0028[i]);
        }
        fn_800845A4(self->unk_0x0024);
        for (s32 i = 2; i >= 0; i--) {
            fn_800845A4(self->unk_0x0018[i]);
            fn_800845A4(self->unk_0x000C[i]);
        }
        for (s32 i = 1; i >= 0; i--) {
            fn_800845A4(self->unk_0x0004[i]);
        }
        delete self->unk_0x00FC;
        self->unk_0x00FC = 0;
        dtor_80084580(self->unk_0x238C);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
