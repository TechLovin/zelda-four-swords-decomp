// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

/* A file to send to a player's GBA, same type as in text_8030979C.c */
typedef struct UnkTransfer {
    /* 0x000 */ char mFileName[0x100];
    /* 0x100 */ s32 mWordCount;
    /* 0x104 */ s32 unk_0x104;
    /* 0x108 */ u8 unk_0x108[0x4];
    /* 0x10C */ s32 unk_0x10C;
    /* 0x110 */ s32 unk_0x110;
    /* 0x114 */ u32 mGbaAddress;
    /* 0x118 */ u8 unk_0x118;
    /* 0x119 */ u8 unk_0x119;
    /* 0x11A */ u8 unk_0x11A;
} UnkTransfer; /* size 0x11C */

/* Same packet as in text_803068D0.c, here with raw data instead of sprites */
typedef struct UnkPacket_802F53F4 {
    /* 0x00 */ u8 mChecksum; // sum of the bytes from 0x8 on
    /* 0x01 */ u8 unk_0x1[2];
    /* 0x03 */ u8 mType : 4;
    u8 : 2;
    u8 mSizeType : 2;
    /* 0x04 */ u8 unk_0x4[0x8 - 0x4];
    /* 0x08 */ u32 mData[24];
} UnkPacket_802F53F4; /* size = 0x68 */

extern UnkTransfer lbl_804FBC18[4][32]; /* transfer queue of each player */
extern s32 lbl_80504A18[4];             /* current entry of each queue */
extern UnkPacket_802F53F4 lbl_80506DE8[4];
extern u16 lbl_805071E8[4][0x80]; /* data received for each player */
extern u8 lbl_8053AD08;           /* size type of the packets */
extern u16 lbl_8053AD0C[4];       /* position in lbl_805071E8 */
extern u8 lbl_8053AD1C[4];
extern u8 lbl_8053AD24[4];
extern const u8 lbl_80541618[4]; /* packet size in words */

void fn_803085A4(void* self, s32 index); /* fills in the packet's header */
u16 fn_8037F0CC(s32 index);
u8 fn_8037F1E4(s32 index);

static inline u32 swapBytes(u32 value) {
    u32 result;
    u8* src = (u8*)&value;
    u8* dst = (u8*)&result;

    dst[0] = src[3];
    dst[1] = src[2];
    dst[2] = src[1];
    dst[3] = src[0];
    return result;
}

#pragma cplusplus on
static inline s32 getDataPosition(int index) {
    return lbl_8053AD0C[index];
}

static inline void advanceDataPosition(s32 index, s32 count) {
    lbl_8053AD0C[index] += count;
}

/* Receives the next halfwords of a player's data and puts them in the player's packet */
static inline void fillPacket(void* self, int index, u8 arg2) {
    s32 count;
    s32 start;
    s32 i;

    if (arg2) {
        lbl_80506DE8[index].mType = 0xA;
    } else {
        lbl_80506DE8[index].mType = 0xB;
    }
    fn_803085A4(self, index);

    start = lbl_8053AD0C[index];
    count = (lbl_80541618[lbl_8053AD08] - 2) * 2;
    for (i = 0; i < count; i++) {
        lbl_805071E8[index][start + i] = fn_8037F0CC(index);
        if (fn_8037F1E4(index) != 3) {
            lbl_8053AD24[index] = 1;
            lbl_8053AD1C[index] = 0;
            lbl_80506DE8[index].mType = 0xC;
            i++;
            break;
        }
    }
    advanceDataPosition(index, i);
    for (; i < count; i++) {
        lbl_805071E8[index][start + i] = 0;
    }

    UnkPacket_802F53F4* packet = &lbl_80506DE8[index];
    s32 wordCount = lbl_80541618[lbl_8053AD08] - 2;
    for (s32 j = 0; j < wordCount; j++) {
        packet->mData[j] =
            swapBytes((lbl_805071E8[index][start + j * 2 + 1] << 16) | lbl_805071E8[index][start + j * 2]);
    }

    s32 sum = 0;
    if (lbl_804FBC18[index][lbl_80504A18[index]].unk_0x118 == 0) {
        for (s32 j = 8; j < lbl_80541618[lbl_8053AD08] * 4; j++) {
            sum += ((u8*)packet)[j];
        }
    } else {
        for (s32 j = 8; j < lbl_80541618[lbl_8053AD08] * 4; j++) {
            sum += ((u8*)packet)[j];
        }
    }
    packet->mChecksum = sum;
}

static inline void sendData(int index) {
    s32 count = (lbl_80541618[lbl_8053AD08] - 2) * 2;
    s32 start = lbl_8053AD0C[index];
    s32 i;

    for (i = 0; i < count; i++) {
        lbl_805071E8[index][start + i] = fn_8037F0CC(index);
        if (fn_8037F1E4(index) != 3) {
            lbl_8053AD24[index] = 1;
            lbl_8053AD1C[index] = 0;
            lbl_80506DE8[index].mType = 0xC;
            i++;
            break;
        }
    }
    advanceDataPosition(index, i);
    for (; i < count; i++) {
        lbl_805071E8[index][start + i] = 0;
    }

    UnkPacket_802F53F4* packet = &lbl_80506DE8[index];
    s32 wordCount = lbl_80541618[lbl_8053AD08] - 2;
    for (s32 j = 0; j < wordCount; j++) {
        packet->mData[j] =
            swapBytes((lbl_805071E8[index][start + j * 2 + 1] << 16) | lbl_805071E8[index][start + j * 2]);
    }

    s32 sum = 0;
    if (lbl_804FBC18[index][lbl_80504A18[index]].unk_0x118 == 0) {
        for (s32 j = 8; j < lbl_80541618[lbl_8053AD08] * 4; j++) {
            sum += ((u8*)packet)[j];
        }
    } else {
        for (s32 j = 8; j < lbl_80541618[lbl_8053AD08] * 4; j++) {
            sum += ((u8*)packet)[j];
        }
    }
    packet->mChecksum = sum;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80307B58(void* self, s32 index, u8 arg2) {
    if (arg2) {
        lbl_80506DE8[index].mType = 0xA;
    } else {
        lbl_80506DE8[index].mType = 0xB;
    }
    fn_803085A4(self, index);
    sendData(index);
}
#pragma cplusplus reset
