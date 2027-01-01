// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0000[0x1274];
    /* 0x1274 */ JPABaseEmitter* unk_0x1274;
    /* 0x1278 */ u8 unk_0x1278[0x128C - 0x1278];
    /* 0x128C */ JPABaseEmitter* unk_0x128C;
    /* 0x1290 */ u8 unk_0x1290[0x12B0 - 0x1290];
    /* 0x12B0 */ JPABaseEmitter* unk_0x12B0;
    /* 0x12B4 */ JPABaseEmitter* unk_0x12B4;
    /* 0x12B8 */ JPABaseEmitter* unk_0x12B8;
    /* 0x12BC */ JPABaseEmitter* unk_0x12BC;
    /* 0x12C0 */ u8 unk_0x12C0[0x12C4 - 0x12C0];
    /* 0x12C4 */ JPABaseEmitter* unk_0x12C4;
    /* 0x12C8 */ JPABaseEmitter* unk_0x12C8;
    /* 0x12CC */ JPABaseEmitter* unk_0x12CC;
    /* 0x12D0 */ u8 unk_0x12D0[0x12E4 - 0x12D0];
    /* 0x12E4 */ JPABaseEmitter* unk_0x12E4;
    /* 0x12E8 */ u8 unk_0x12E8[0x1308 - 0x12E8];
    /* 0x1308 */ JPABaseEmitter* unk_0x1308;
    /* 0x130C */ u8 unk_0x130C[0x132C - 0x130C];
    /* 0x132C */ JPABaseEmitter* unk_0x132C;
    /* 0x1330 */ u8 unk_0x1330[0x1350 - 0x1330];
    /* 0x1350 */ JPABaseEmitter* unk_0x1350;
    /* 0x1354 */ JPABaseEmitter* unk_0x1354;
    /* 0x1358 */ JPABaseEmitter* unk_0x1358;
    /* 0x135C */ JPABaseEmitter* unk_0x135C;
    /* 0x1360 */ JPABaseEmitter* unk_0x1360;
    /* 0x1364 */ JPABaseEmitter* unk_0x1364;
    /* 0x1368 */ JPABaseEmitter* unk_0x1368;
    /* 0x136C */ JPABaseEmitter* unk_0x136C;
    /* 0x1370 */ JPABaseEmitter* unk_0x1370;
    /* 0x1374 */ JPABaseEmitter* unk_0x1374;
    /* 0x1378 */ JPABaseEmitter* unk_0x1378;
    /* 0x137C */ JPABaseEmitter* unk_0x137C;
    /* 0x1380 */ JPABaseEmitter* unk_0x1380;
    /* 0x1384 */ JPABaseEmitter* unk_0x1384;
    /* 0x1388 */ JPABaseEmitter* unk_0x1388;
    /* 0x138C */ JPABaseEmitter* unk_0x138C;
    /* 0x1390 */ JPABaseEmitter* unk_0x1390;
    /* 0x1394 */ JPABaseEmitter* unk_0x1394;
} UnkPlayer;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */

void fn_80241E64(UnkPlayer* player) {
    if (player->unk_0x1274 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1274);
        player->unk_0x1274 = NULL;
    }
    if (player->unk_0x128C != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x128C);
        player->unk_0x128C = NULL;
    }
    if (player->unk_0x12B0 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x12B0);
        player->unk_0x12B0 = NULL;
    }
    if (player->unk_0x12B4 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x12B4);
        player->unk_0x12B4 = NULL;
    }
    if (player->unk_0x12B8 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x12B8);
        player->unk_0x12B8 = NULL;
    }
    if (player->unk_0x12BC != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x12BC);
        player->unk_0x12BC = NULL;
    }
    if (player->unk_0x12C4 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x12C4);
        player->unk_0x12C4 = NULL;
    }
    if (player->unk_0x12C8 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x12C8);
        player->unk_0x12C8 = NULL;
    }
    if (player->unk_0x12CC != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x12CC);
        player->unk_0x12CC = NULL;
    }
    if (player->unk_0x12E4 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x12E4);
        player->unk_0x12E4 = NULL;
    }
    if (player->unk_0x1308 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1308);
        player->unk_0x1308 = NULL;
    }
    if (player->unk_0x132C != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x132C);
        player->unk_0x132C = NULL;
    }
    if (player->unk_0x1350 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1350);
        player->unk_0x1350 = NULL;
    }
    if (player->unk_0x1354 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1354);
        player->unk_0x1354 = NULL;
    }
    if (player->unk_0x1358 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1358);
        player->unk_0x1358 = NULL;
    }
    if (player->unk_0x136C != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x136C);
        player->unk_0x136C = NULL;
    }
    if (player->unk_0x1370 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1370);
        player->unk_0x1370 = NULL;
    }
    if (player->unk_0x135C != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x135C);
        player->unk_0x135C = NULL;
    }
    if (player->unk_0x1368 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1368);
        player->unk_0x1368 = NULL;
    }
    if (player->unk_0x1360 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1360);
        player->unk_0x1360 = NULL;
    }
    if (player->unk_0x1364 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1364);
        player->unk_0x1364 = NULL;
    }
    if (player->unk_0x1374 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1374);
        player->unk_0x1374 = NULL;
    }
    if (player->unk_0x1378 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1378);
        player->unk_0x1378 = NULL;
    }
    if (player->unk_0x137C != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x137C);
        player->unk_0x137C = NULL;
    }
    if (player->unk_0x1380 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1380);
        player->unk_0x1380 = NULL;
    }
    if (player->unk_0x1384 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1384);
        player->unk_0x1384 = NULL;
    }
    if (player->unk_0x1388 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1388);
        player->unk_0x1388 = NULL;
    }
    if (player->unk_0x138C != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x138C);
        player->unk_0x138C = NULL;
    }
    if (player->unk_0x1390 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1390);
        player->unk_0x1390 = NULL;
    }
    if (player->unk_0x1394 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, player->unk_0x1394);
        player->unk_0x1394 = NULL;
    }
}
