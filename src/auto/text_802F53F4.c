// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkPacket_802F53F4 {
    /* 0x00 */ u8 unk_0x0[2];
    /* 0x02 */ union {
        struct {
            u8 mMode : 2;
            u8 : 1;
            u8 mState : 3;
            u8 mPlayer : 2;
        } mBits;
        struct {
            u8 : 1;
            u8 mBuffer : 1;
            u8 : 6;
        } mFlags;
    } unk_0x2;
    /* 0x03 */ u8 mType : 4;
    u8 : 4;
    /* 0x04 */ u8 : 1;
    u8 unk_0x4_1 : 2;
    u8 : 5;
    /* 0x05 */ u8 unk_0x5_0 : 1;
    u8 : 7;
    /* 0x06 */ u8 unk_0x6; /* 2 bits per entry */
    /* 0x07 */ u8 unk_0x7_0 : 4; /* 1 bit per entry */
    u8 unk_0x7_4 : 4;            /* 1 bit per entry */
    /* 0x08 */ u32 unk_0x8[24];
} UnkPacket_802F53F4; /* size = 0x68 */

typedef struct UnkStruct_802F53F4 {
    /* 0x000 */ u8 unk_0x0[0x11C];
    /* 0x11C */ UnkPacket_802F53F4* mPackets[4];
    /* 0x12C */ u8 unk_0x12C[4];
    /* 0x130 */ u8 unk_0x130[4];
    /* 0x134 */ u8 unk_0x134[4];
} UnkStruct_802F53F4;

extern u8 lbl_80506DA8[4][4];
extern u8 lbl_80506DB8[4][4];
extern u8 lbl_80506DC8[4][4];
extern s32 lbl_80506DD8[4];

s32 fn_8022EA0C(s32 player);
void fn_803068D0(UnkPacket_802F53F4* packet);

static inline void setPlayerEntry(u32 player, s32 index, s32 arg2, s32 arg3, s32 arg4) {
    lbl_80506DA8[player][index] = arg4;
    lbl_80506DB8[player][index] = arg3;
    lbl_80506DC8[player][index] = arg2;
    lbl_80506DD8[player] = fn_8022EA0C(player);
}

static inline UnkPacket_802F53F4* getPacket(UnkStruct_802F53F4* self, s32 player) {
    return self->mPackets[player];
}

void fn_802F53F4(UnkStruct_802F53F4* self, s32 player, UnkPacket_802F53F4* packet) {
    s32 i;

    if (packet->unk_0x2.mBits.mState != 0) {
        if (packet->mType == 5 || packet->mType == 14) {
            *getPacket(self, player) = *packet;
            if (packet->unk_0x2.mBits.mMode == 2) {
                self->unk_0x134[player] = packet->unk_0x5_0;
            } else if (packet->unk_0x2.mBits.mMode == 3) {
                self->unk_0x130[player] = packet->unk_0x4_1;
            }
            if (packet->unk_0x2.mFlags.mBuffer) {
                for (i = 0; i < 4; i++) {
                    u8 value2;
                    u8 value1;
                    u8 value0;

                    value0 = (packet->unk_0x6 >> (i * 2)) & 3;
                    value1 = (packet->unk_0x7_0 >> i) & 1;
                    value2 = (packet->unk_0x7_4 >> i) & 1;
                    setPlayerEntry(player, i, value0, value1, value2);
                }
            }
        }
        self->unk_0x12C[player] = 1;
        fn_803068D0(getPacket(self, player));
    }
}
