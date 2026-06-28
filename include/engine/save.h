
#ifndef SAVE_H
    #define SAVE_H

#include <stdint.h>

#define SRAM_ADDR 0xA000

#define SAVE_BH_MASK 0x01
#define SAVE_FB_MASK 0x02
#define SAVE_CF_MASK 0x04

//LIKE 15 bytes of mem total !
// 19 bytes with top 3
// 13 if it's just top 2 per game.

typedef struct {
    uint16_t hs;
} BulletHellEntry;

typedef struct {
    uint16_t hs;
} FlappyBirdEntry;

typedef struct {
    uint16_t hs;
} CoinFlipperEntry;

typedef struct {
    BulletHellEntry top_scores_bh[1];
    FlappyBirdEntry top_scores_fb[1];
    CoinFlipperEntry top_scores_cf[1];
    uint8_t save_flag;
} PersistantData;

extern BulletHellEntry bh_entry;
extern FlappyBirdEntry fb_entry;
extern CoinFlipperEntry cf_entry;
extern PersistantData __at(SRAM_ADDR) perst_data;

#endif
