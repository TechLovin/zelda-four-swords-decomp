// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

typedef struct {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x90 - 0x8];
    /* 0x090 */ u32 mParams; // 0x0000000F: tile type, 0x00000F00: layer offset, 0xFFFF0000: tile index
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C; // active
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState; // 0: waiting to place the tiles, 1: tiles placed
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 mTimer;
    /* 0x23C */ s32 unk_0x23C; // stay active after placing the tiles
    /* 0x240 */ s32 unk_0x240;
} UnkActor_802AC0AC;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AC98;

u8 fn_8023061C(s32 index, s32 arg1);
u8 fn_80230534(s32 index);
void fn_8029EC84(void* self, s32 index, s32 layer, s32 layerOffset, s32 upperTile, s32 lowerTile);
u8 fn_80388EEC(s32 player);

void fn_802AC0AC(UnkActor_802AC0AC* self) {
    switch (self->mState) {
    case 0:
        if (self->mTimer == 0) {
            if (fn_80388EEC(self->unk_0x234)) {
                u32 params = self->mParams;
                s32 index = params >> 16;
                s32 layerOffset = (params >> 8) & 0xF;

                switch (params & 0xF) {
                case 0:
                    break;
                case 1:
                    fn_8029EC84(lbl_8053AC98, index, self->mLayer, layerOffset, 0x18, 0x28);
                    break;
                case 2:
                    fn_8029EC84(lbl_8053AC98, index, self->mLayer, layerOffset, 0x19, 0x29);
                    break;
                case 3:
                    fn_8029EC84(lbl_8053AC98, index, self->mLayer, layerOffset, 0x1A, 0x2A);
                    break;
                case 4:
                    fn_8029EC84(lbl_8053AC98, index, self->mLayer, layerOffset, 0x1B, 0x2B);
                    break;
                case 5:
                    fn_8029EC84(lbl_8053AC98, index, self->mLayer, layerOffset, 0x1C, 0x2C);
                    break;
                case 6:
                    fn_8029EC84(lbl_8053AC98, index, self->mLayer, layerOffset, 0x1D, 0x2D);
                    break;
                case 7:
                    fn_8029EC84(lbl_8053AC98, index, self->mLayer, layerOffset, 0x1E, 0x2E);
                    break;
                case 8:
                    fn_8029EC84(lbl_8053AC98, index, self->mLayer, layerOffset, 0x1F, 0x2F);
                    break;
                case 9:
                    fn_8029EC84(lbl_8053AC98, index, self->mLayer, layerOffset, 0xA0, 0xB0);
                    break;
                case 10:
                    fn_8029EC84(lbl_8053AC98, index, self->mLayer, layerOffset, 0xA1, 0xB1);
                    break;
                case 11:
                    fn_8029EC84(lbl_8053AC98, index, self->mLayer, layerOffset, 0xA2, 0xB2);
                    break;
                case 12:
                    fn_8029EC84(lbl_8053AC98, index, self->mLayer, layerOffset, 0xA3, 0xB3);
                    break;
                case 13:
                    fn_8029EC84(lbl_8053AC98, index, self->mLayer, layerOffset, 0xFFF, 0x100F);
                    break;
                }

                if (self->unk_0x23C != 0) {
                    self->mState = 1;
                } else {
                    self->unk_0x11C = 0;
                }
            }
        } else if (self->mTimer > 0) {
            self->mTimer--;
        }
        break;
    case 1:
        if (lbl_8053AAF8->unk_0x7E == 1) {
            if (fn_8023061C(self->unk_0x240, 0) == 1) {
                self->unk_0x11C = 0;
            }
        } else if (fn_80230534(0) == 1) {
            self->unk_0x11C = 0;
        }
        break;
    }
}
