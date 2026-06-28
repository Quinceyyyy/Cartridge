# CARTRIDGE\_ — Guide Technique Complet Game Boy DMG

> Référence de développement pour le projet GBDK-2020 / RGBDS  
> Cible : Game Boy DMG-001 — Émulateur : RetroArch + Gambatte

---

## Table des matières

1. [Stack & Environnement](#1-stack--environnement)
2. [Architecture du projet](#2-architecture-du-projet)
3. [CPU & Optimisations](#3-cpu--optimisations)
4. [Mémoire](#4-mémoire)
5. [Bank Switching (MBC5)](#5-bank-switching-mbc5)
6. [Graphismes — Les 3 couches](#6-graphismes--les-3-couches)
7. [Sprites & OAM](#7-sprites--oam)
8. [Interruptions](#8-interruptions)
9. [Input](#9-input)
10. [Son](#10-son)
11. [Sauvegarde SRAM](#11-sauvegarde-sram)
12. [Game Loop](#12-game-loop)
13. [Tricks & Techniques avancées](#13-tricks--techniques-avancées)
14. [Checklist par mini-jeu](#14-checklist-par-mini-jeu)
15. [Ressources](#15-ressources)

---

## 1. Stack & Environnement

### Outils obligatoires

| Outil | Rôle |
|-------|------|
| **GBDK-2020** | Compilateur C + libs Game Boy |
| **RGBDS** | Assembleur (optionnel, pour parties critiques) |
| **BGB** | Émulateur avec debugger intégré (dev) |
| **RetroArch + Gambatte** | Émulateur de test final |
| **Aseprite** | Éditeur de sprites/tiles |
| **GBTD / GBMB** | Game Boy Tile Designer / Map Builder |

### Makefile de base

```makefile
GBDK    = /opt/gbdk
CC      = $(GBDK)/bin/lcc
CFLAGS  = -Wa-l -Wl-m -Wl-j -DUSE_SFR_FOR_REG -msm83:gb
TARGET  = NAMEOFYOURGAME.gb

SRCS    = src/main.c src/engine/display.c src/engine/input.c \
          src/engine/save.c src/engine/sfx.c \
          src/games/game1.c src/games/game2.c src/games/game3.c

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $@ $(SRCS)

clean:
	rm -f $(TARGET) *.o *.map *.sym
```

---

## 2. Architecture du projet

```
NAMEOFYOURGAME/
├── src/
│   ├── main.c               ← menu principal, router entre mini-jeux
│   ├── engine/
│   │   ├── display.c / .h   ← BG, Window, Sprites, palettes, fades
│   │   ├── input.c  / .h    ← lecture joypad, pressed/held/released
│   │   ├── save.c   / .h    ← SRAM, leaderboards, checksum
│   │   └── sfx.c    / .h    ← sound effects, musique
│   ├── games/
│   │   ├── game1.c  / .h
│   │   ├── game2.c  / .h
│   │   └── game3.c  / .h
│   └── assets/
│       ├── tiles_menu.h     ← tiles converties en tableaux C (const)
│       ├── tiles_game1.h
│       └── maps_game1.h
├── Makefile
└── README.md
```

### Organisation des banks ROM

```
Bank 0  (fixe)    : engine core, menu, trampolines BANKED
Bank 1            : assets menu (tiles, maps)
Bank 2            : mini-jeu 1 (code + assets)
Bank 3            : mini-jeu 2 (code + assets)
Bank 4            : mini-jeu 3 (code + assets)
```

### BANKED vs NONBANKED

Le CPU ne voit que **32KB de ROM à la fois**. Toute fonction appelable depuis n'importe quel contexte doit être en bank 0.

```c
// Bank 0 — toujours accessible
void input_read()    NONBANKED { ... }
void display_init()  NONBANKED { ... }
void vblank_isr()    NONBANKED INTERRUPT { ... }  // interruptions = TOUJOURS NONBANKED

// Bank dédiée — GBDK génère un trampoline automatique
void game1_init()    BANKED { ... }
void game1_update()  BANKED { ... }

// ⚠️ Une fonction BANKED ne peut pas appeler une autre BANKED
//    d'une bank différente directement → passer par NONBANKED
```

---

## 3. CPU & Optimisations

**Budget : ~70 000 cycles par frame à 60fps**

### Règles d'or

```c
// ❌ Lent — éviter
int x = valeur / 2;
int y = valeur * 4;
float speed = 1.5f;   // pas de float sur GB !

// ✅ Rapide
int x = valeur >> 1;  // division par 2
int y = valeur << 2;  // multiplication par 4
```

### Fixed-point math (remplace les floats)

```c
// Format Q8 : on stocke en "256èmes"
// 1.5  → 384    (384 / 256 = 1.5)
// 0.75 → 192    (192 / 256 = 0.75)

int16_t speed = 384;             // 1.5 en Q8
int16_t pos   = 0;

// Chaque frame :
pos += speed;                    // accumule en Q8
uint8_t screen_x = pos >> 8;    // partie entière pour l'affichage
```

### Types à préférer

```c
uint8_t   // 0-255          → utiliser en priorité (1 byte)
int8_t    // -128 à 127     → idem
uint16_t  // compteurs, positions larges
// Éviter int, long, float, double
```

### Autres astuces CPU

```c
// Lookup tables plutôt que calculs
const uint8_t sin_table[64] = { 0, 12, 25, 37, ... };

// Unroll les petites boucles critiques
// Le compilateur ne le fait pas toujours

// Variables locales > globales dans les boucles critiques
// (les globales passent par la RAM, les locales par les registres)

// const sur tout ce qui ne change pas → va en ROM, libère la RAM
const uint8_t tile_data[] = { 0xFF, 0x00, ... };
```

---

## 4. Mémoire

### Carte mémoire complète

```
0x0000 - 0x3FFF  →  ROM Bank 0 (fixe, 16KB)
0x4000 - 0x7FFF  →  ROM Bank switchable (16KB)
0x8000 - 0x9FFF  →  VRAM (8KB) — tiles + maps
0xA000 - 0xBFFF  →  SRAM externe (8KB) — saves
0xC000 - 0xCFFF  →  WRAM Bank 0 (4KB) — variables globales
0xD000 - 0xDFFF  →  WRAM Bank 1 (4KB) — buffers
0xFE00 - 0xFE9F  →  OAM (160 bytes) — 40 sprites × 4 bytes
0xFF00 - 0xFF7F  →  I/O Registers — contrôle hardware
0xFF80 - 0xFFFE  →  HRAM (127 bytes) — code DMA critique
```

### Économiser la RAM

```c
// Union : un seul mini-jeu actif à la fois
// → réutilise la même zone mémoire
union {
    Game1State game1;
    Game2State game2;
    Game3State game3;
} game_state;   // taille = max(sizeof(Game1State), ...)

// Bitfields pour les flags
uint8_t flags;
#define FLAG_ALIVE     (1 << 0)   // bit 0
#define FLAG_JUMPING   (1 << 1)   // bit 1
#define FLAG_INVINCIB  (1 << 2)   // bit 2
#define FLAG_ON_GROUND (1 << 3)   // bit 3

flags |=  FLAG_ALIVE;             // set
flags &= ~FLAG_JUMPING;           // clear
if (flags & FLAG_INVINCIB) { }    // test

// const → ROM (ne consomme pas de WRAM)
const uint8_t TILE_PLAYER[] = { 0xFF, 0x81, ... };
```

---

## 5. Bank Switching (MBC5)

### Déclaration dans le Makefile

```makefile
CFLAGS += -Wl-yt0x1B   # MBC5 + RAM + Battery
```

### Changer de bank en C

```c
#include <gbdk/platform.h>

// GBDK gère le switch automatiquement pour les fonctions BANKED
// Pour les données, on peut switcher manuellement :
void load_game1_assets() NONBANKED {
    SWITCH_ROM(2);  // passer à la bank 2
    set_bkg_data(0, 128, game1_tiles);
    SWITCH_ROM(0);  // revenir
}
```

---

## 6. Graphismes — Les 3 couches

### Vue d'ensemble

```
┌─────────────────────────────┐  ← 160×144 pixels affichés
│  SPRITES (OBJ)              │  priorité haute, devant tout
├─────────────────────────────┤
│  WINDOW                     │  HUD, score — par-dessus le BG
├─────────────────────────────┤
│  BACKGROUND (BG)            │  décor principal, scrollable
└─────────────────────────────┘
```

**Les 3 couches doivent être utilisées à tout moment dans un niveau.**

### Palette DMG

```
Couleur 0 = blanc         (transparent pour les sprites)
Couleur 1 = gris clair
Couleur 2 = gris foncé
Couleur 3 = noir
```

### Background

```c
// Charger des tiles en VRAM
set_bkg_data(0,      // tile de départ
             128,    // nombre de tiles
             tiles); // données (const uint8_t[])

// Placer une map
set_bkg_tiles(0, 0,     // position X,Y en tiles
              20, 18,   // largeur, hauteur
              map);     // données de la map

// Activer le BG
SHOW_BKG;

// Scroller (registres hardware directs — très rapide)
SCX_REG = scroll_x;
SCY_REG = scroll_y;
```

### Window (HUD)

```c
// Charger les tiles du HUD
set_win_data(128, 32, hud_tiles);  // tiles 128-159

// Placer la map du HUD
set_win_tiles(0, 0, 20, 4, hud_map);

// Position de la window
// WX = 7 → x=0 affiché (offset hardware de 7px)
// WY = 0 → tout en haut
WX_REG = 7;
WY_REG = 136;   // bande de score en bas (144-8=136)

SHOW_WIN;
```

### Mise à jour du score dans la window

```c
// Tableau de tiles chiffres (0-9) à partir de tile 128
void display_score(uint16_t score) {
    uint8_t tiles[6];
    tiles[0] = 128 + (score / 100000) % 10;
    tiles[1] = 128 + (score / 10000)  % 10;
    tiles[2] = 128 + (score / 1000)   % 10;
    tiles[3] = 128 + (score / 100)    % 10;
    tiles[4] = 128 + (score / 10)     % 10;
    tiles[5] = 128 + (score)          % 10;
    set_win_tiles(1, 1, 6, 1, tiles);
}
```

### Fade in / Fade out

```c
// Modifier la palette → effet de fondu
const uint8_t fade_out_steps[4] = {
    0xE4,   // normal   : 11 10 01 00
    0xF9,   // sombre   : 11 11 10 01
    0xFE,   // très     : 11 11 11 10
    0xFF    // noir     : 11 11 11 11
};
const uint8_t fade_in_steps[4] = { 0xFF, 0xFE, 0xF9, 0xE4 };

void fade_out() {
    for (uint8_t i = 0; i < 4; i++) {
        vsync();
        BGP_REG  = fade_out_steps[i];
        OBP0_REG = fade_out_steps[i];
        OBP1_REG = fade_out_steps[i];
    }
}

void fade_in() {
    for (uint8_t i = 0; i < 4; i++) {
        vsync();
        BGP_REG  = fade_in_steps[i];
        OBP0_REG = fade_in_steps[i];
        OBP1_REG = fade_in_steps[i];
    }
}
```

### Transitions entre mini-jeux

```c
void transition_to_game(uint8_t game_id) {
    fade_out();          // écran noir
    unload_current();    // libérer les tiles VRAM
    load_game(game_id);  // charger les nouveaux assets
    fade_in();           // réapparition
}
```

---

## 7. Sprites & OAM

### Limites hardware

- **40 sprites max** au total
- **8 sprites max par scanline** → le 9ème est ignoré
- Taille : **8×8** ou **8×16** pixels (réglage global)
- 4 bytes par sprite : Y, X, Tile, Flags

### Flags sprite

```
Bit 7 : priorité (0 = devant BG, 1 = derrière BG couleurs 1-3)
Bit 6 : flip vertical
Bit 5 : flip horizontal
Bit 4 : palette (OBP0 ou OBP1)
```

### Gestion des sprites en GBDK

```c
// Configurer un sprite
set_sprite_tile(0, TILE_PLAYER);        // sprite 0, tile index
set_sprite_prop(0, 0x00);               // pas de flip, palette 0
move_sprite(0, player_x + 8,           // +8 car offset hardware
               player_y + 16);          // +16 idem

// Cacher un sprite (le mettre hors écran)
move_sprite(sprite_id, 0, 0);           // Y=0 → hors écran

SHOW_SPRITES;
```

### Buffer OAM + DMA (méthode optimale)

```c
// Structure OAM
typedef struct {
    uint8_t y;
    uint8_t x;
    uint8_t tile;
    uint8_t prop;
} OAMEntry;

// Buffer en WRAM (doit être aligné sur 256 bytes)
OAMEntry oam_buffer[40];

// Copie via DMA pendant VBlank
void oam_dma_transfer() NONBANKED {
    // Lance le DMA — copie 160 bytes OAM en ~160µs
    OAM_DMA = ((uint16_t)oam_buffer) >> 8;
}

// Usage dans la game loop
void update_sprites() {
    oam_buffer[0].x    = player_x + 8;
    oam_buffer[0].y    = player_y + 16;
    oam_buffer[0].tile = TILE_PLAYER;
    oam_buffer[0].prop = 0x00;
    // ...
}
```

### Sprite multiplexing (dépasser 8 par scanline)

```c
// Trier les sprites par position Y dans l'OAM
// → les 8 premiers sur chaque scanline sont affichés
// Les moins importants "clignotent" en rotation mais
// l'œil ne le perçoit pas à 60fps

void sort_oam_by_y() {
    // Tri à bulles (rapide pour 40 éléments)
    for (uint8_t i = 0; i < 39; i++) {
        for (uint8_t j = 0; j < 39 - i; j++) {
            if (oam_buffer[j].y > oam_buffer[j+1].y) {
                OAMEntry tmp = oam_buffer[j];
                oam_buffer[j] = oam_buffer[j+1];
                oam_buffer[j+1] = tmp;
            }
        }
    }
}
```

---

## 8. Interruptions

### Types d'interruptions disponibles

| Interruption | Moment | Usage |
|-------------|--------|-------|
| **VBlank** | Fin de frame (~60fps) | DMA, màj VRAM, logique |
| **LCD STAT** | Configurable (HBlank, LYC) | Effets mid-frame |
| **Timer** | Configurable | Timing précis |
| **Joypad** | Appui touche | Wake from stop |

### Règles absolues

```
⚠️ Toute écriture en VRAM doit se faire pendant VBlank (ou HBlank)
⚠️ Les fonctions d'interruption sont toujours NONBANKED
⚠️ Garder les ISR courtes — on consomme le budget CPU de la frame
```

### VBlank — interruption principale

```c
void vblank_isr() NONBANKED INTERRUPT {
    // 1. DMA en premier (priorité absolue)
    oam_dma_transfer();

    // 2. Màj des registres de scroll
    SCX_REG = target_scroll_x;

    // 3. Flag pour la game loop
    frame_ready = 1;
}

void setup_interrupts() {
    add_VBL(vblank_isr);
    set_interrupts(VBL_IFLAG);
    enable_interrupts();
}
```

### LCD STAT — effets mid-frame

```c
// Interruption déclenchée sur une ligne précise (LYC)
void lcd_stat_isr() NONBANKED INTERRUPT {
    uint8_t line = LY_REG;

    if (line == 0) {
        SCX_REG = bg_scroll_far;   // couche lointaine (ciel)
    }
    if (line == 64) {
        SCX_REG = bg_scroll_near;  // couche proche (sol)
    }
}

void setup_lcd_stat() {
    add_LCD(lcd_stat_isr);
    // Déclencher sur LYC=0 ET HBlank
    STAT_REG = 0x48;  // LYC interrupt + HBlank interrupt
    set_interrupts(VBL_IFLAG | LCD_IFLAG);
}
```

---

## 9. Input

### Module input complet

```c
// input.h
#ifndef INPUT_H
#define INPUT_H

#include <gbdk/platform.h>

void    input_update()           NONBANKED;
uint8_t key_pressed(uint8_t key) NONBANKED;   // vient d'être pressé
uint8_t key_held(uint8_t key)    NONBANKED;   // maintenu
uint8_t key_released(uint8_t key)NONBANKED;   // vient d'être relâché
uint8_t key_repeat(uint8_t key)  NONBANKED;   // appui + auto-repeat (menus)

#endif
```

```c
// input.c
static uint8_t keys_prev = 0;
static uint8_t keys_curr = 0;
static uint8_t repeat_timer = 0;

#define REPEAT_DELAY 30   // frames avant première répétition
#define REPEAT_RATE   6   // frames entre répétitions

void input_update() NONBANKED {
    keys_prev = keys_curr;
    keys_curr = joypad();
}

uint8_t key_pressed(uint8_t key) NONBANKED {
    return (keys_curr & ~keys_prev) & key;
}

uint8_t key_held(uint8_t key) NONBANKED {
    return (keys_curr & keys_prev) & key;
}

uint8_t key_released(uint8_t key) NONBANKED {
    return (~keys_curr & keys_prev) & key;
}

uint8_t key_repeat(uint8_t key) NONBANKED {
    if (key_pressed(key)) {
        repeat_timer = 0;
        return 1;
    }
    if (key_held(key)) {
        repeat_timer++;
        if (repeat_timer >= REPEAT_DELAY &&
           (repeat_timer - REPEAT_DELAY) % REPEAT_RATE == 0) {
            return 1;
        }
    } else {
        repeat_timer = 0;
    }
    return 0;
}
```

### Exemples d'utilisation

```c
// Déplacement fluide
if (key_held(J_LEFT))    player_x--;
if (key_held(J_RIGHT))   player_x++;

// Saut avec hauteur variable selon durée d'appui
if (key_pressed(J_A))    { vy = -JUMP_FORCE; }
if (key_released(J_A) && vy < 0) { vy >>= 1; }  // coupe le saut

// Navigation dans un menu
if (key_repeat(J_DOWN))  { selected++; }
if (key_repeat(J_UP))    { selected--; }
if (key_pressed(J_A))    { confirm_selection(); }
if (key_pressed(J_START)){ pause_game(); }
```

### Diagramme des états sur 5 frames

```
Frame      :  1    2    3    4    5
Bouton A   :  0    1    1    1    0
                   ▲              ▲
            pressed=0      released=1
                   │    │    │
              held=0      1    1
```

---

## 10. Son

### Les 4 canaux

| Canal | Type | Usage |
|-------|------|-------|
| **CH1** | Square wave + frequency sweep | Mélodies, SFX montants/descendants |
| **CH2** | Square wave | Harmonie, basses |
| **CH3** | Wave custom (32 samples 4-bit) | Sons complexes, voix |
| **CH4** | Noise pseudo-aléatoire | Explosions, percussions |

### Registres importants

```c
// Activer le son global
NR52_REG = 0x80;   // Sound ON
NR51_REG = 0xFF;   // Tous canaux sur Left+Right
NR50_REG = 0x77;   // Volume max L+R

// CH1 — bip simple
void sfx_jump() NONBANKED {
    NR10_REG = 0x16;   // sweep : descend rapidement
    NR11_REG = 0x40;   // duty 50%, longueur max
    NR12_REG = 0xF3;   // volume max, enveloppe descend
    NR13_REG = 0x00;   // fréquence basse
    NR14_REG = 0x87;   // trigger + fréquence haute
}

// CH4 — explosion
void sfx_explosion() NONBANKED {
    NR41_REG = 0x00;
    NR42_REG = 0xF1;   // volume max, enveloppe descend vite
    NR43_REG = 0x77;   // noise large bande
    NR44_REG = 0x80;   // trigger
}
```

### Bonne pratique : jouer les sons dans VBlank

```c
// Évite les glitches de timing
static uint8_t pending_sfx = 0;

void request_sfx(uint8_t sfx_id) NONBANKED { pending_sfx = sfx_id; }

void vblank_isr() NONBANKED INTERRUPT {
    if (pending_sfx) {
        play_sfx(pending_sfx);
        pending_sfx = 0;
    }
}
```

---

## 11. Sauvegarde SRAM

### Principe

La SRAM est maintenue sous tension par une **pile CR2025** dans la cartouche.  
L'émulateur génère un fichier `.sav` automatiquement.

### Structure de données

```c
// save.h
typedef struct {
    uint8_t  scores[5];     // top 5 scores
    char     initials[5][4];// "AAA\0" style
    uint16_t checksum;      // intégrité des données
} Leaderboard;

typedef struct {
    Leaderboard game1;
    Leaderboard game2;
    Leaderboard game3;
    uint8_t     magic;      // valeur fixe pour détecter save vierge
} SaveData;

// Pointeur direct vers la SRAM
__at(0xA000) SaveData save_data;

#define SAVE_MAGIC 0x42
```

### Fonctions de sauvegarde

```c
// save.c
#include "save.h"

static uint16_t calc_checksum(Leaderboard* lb) NONBANKED {
    uint16_t sum = 0;
    for (uint8_t i = 0; i < 5; i++) sum += lb->scores[i];
    return sum ^ 0xDEAD;
}

uint8_t save_is_valid() NONBANKED {
    ENABLE_RAM;
    uint8_t valid = (save_data.magic == SAVE_MAGIC) &&
                    (save_data.game1.checksum == calc_checksum(&save_data.game1));
    DISABLE_RAM;
    return valid;
}

void save_init() NONBANKED {
    ENABLE_RAM;
    save_data.magic = SAVE_MAGIC;
    for (uint8_t i = 0; i < 5; i++) {
        save_data.game1.scores[i] = 0;
        save_data.game2.scores[i] = 0;
        save_data.game3.scores[i] = 0;
    }
    save_data.game1.checksum = calc_checksum(&save_data.game1);
    DISABLE_RAM;
}

void save_score(uint8_t game_id, uint8_t score) NONBANKED {
    ENABLE_RAM;
    Leaderboard* lb = (game_id == 0) ? &save_data.game1 :
                      (game_id == 1) ? &save_data.game2 :
                                       &save_data.game3;
    // Insertion triée
    for (uint8_t i = 0; i < 5; i++) {
        if (score > lb->scores[i]) {
            for (uint8_t j = 4; j > i; j--) {
                lb->scores[j] = lb->scores[j-1];
            }
            lb->scores[i] = score;
            break;
        }
    }
    lb->checksum = calc_checksum(lb);
    DISABLE_RAM;
}
```

### Au démarrage

```c
void main() {
    if (!save_is_valid()) {
        save_init();   // première fois ou pile morte
    }
    // ...
}
```

---

## 12. Game Loop

### Structure fondamentale

```c
void game_loop() NONBANKED {
    while (1) {
        // 1. Attendre le VBlank (sync 60fps)
        //    → les interruptions s'exécutent ici (DMA, scroll...)
        vsync();

        // 2. Lire les inputs (après vsync, une fois par frame)
        input_update();

        // 3. Logique du jeu
        update_entities();
        check_collisions();
        update_score();

        // 4. Préparer le rendu
        //    (on écrit en VRAM ici — on est dans VBlank)
        update_sprites();     // màj oam_buffer
        update_hud_tiles();   // màj window si nécessaire

        // 5. Vérifier conditions de fin
        if (game_over) return;
    }
}
```

### Timing : où écrire quoi

```
VBlank (ligne 144-153) : ✅ écriture VRAM libre
  └── DMA OAM
  └── set_bkg_tiles() si nécessaire
  └── SCX/SCY/WX/WY

HBlank (entre chaque ligne) : ✅ court mais utilisable
  └── Changement de palette mid-scanline
  └── Changement de SCX pour parallax

Rendu actif (lignes 0-143) : ❌ NE PAS écrire en VRAM
  └── → artefacts graphiques garantis
```

---

## 13. Tricks & Techniques avancées

### Parallax via interruption scanline

Donne une **illusion de profondeur** en changeant le scroll X à différentes hauteurs de l'écran.

```c
static uint8_t scroll_sky   = 0;  // défile lentement
static uint8_t scroll_hills = 0;  // défile moyen
static uint8_t scroll_floor = 0;  // défile vite (= vitesse joueur)

void lcd_stat_isr() NONBANKED INTERRUPT {
    uint8_t line = LY_REG;

    if (line == 0)  SCX_REG = scroll_sky;
    if (line == 48) SCX_REG = scroll_hills;
    if (line == 96) SCX_REG = scroll_floor;
}

// Dans la game loop :
scroll_sky   += 0;           // fixe
scroll_hills += (frame_count & 1) ? 1 : 0;  // 0.5 px/frame
scroll_floor += player_speed;
```

### Animation de tiles

Changer les tiles BG périodiquement pour animer l'eau, le feu, etc.

```c
// 4 frames d'animation pour l'eau
const uint8_t water_anim[4][16] = { {...}, {...}, {...}, {...} };
uint8_t anim_frame = 0;

// Toutes les 8 frames de jeu
if ((frame_count & 0x07) == 0) {
    anim_frame = (anim_frame + 1) & 3;
    // Mettre à jour la tile eau en VRAM (pendant VBlank !)
    set_bkg_data(TILE_WATER, 1, water_anim[anim_frame]);
}
```

### Sprites 8×16 pour les personnages

```c
// Dans l'init — sprite mode 8×16
LCDC_REG |= 0x04;

// Un personnage = 2 tiles (haut + bas)
// tile pair = haut, tile pair+1 = bas (automatique)
set_sprite_tile(0, TILE_PLAYER_BODY); // 8×16 → utilise tiles 0 et 1
```

### Reutilisation des tiles (économie VRAM)

La VRAM ne peut contenir que **256 tiles** en mode standard (192 en mode window+bg partagé).

```c
// Astuce : flip horizontal/vertical via les flags sprite
// → un seul tile pour 4 orientations

set_sprite_prop(sprite_left,  0x00);  // normal
set_sprite_prop(sprite_right, 0x20);  // flip horizontal
set_sprite_prop(sprite_up,    0x40);  // flip vertical
set_sprite_prop(sprite_diag,  0x60);  // flip H+V
```

### Window pour les menus / pause

```c
void show_pause_menu() NONBANKED {
    // La window couvre tout l'écran
    WX_REG = 7;
    WY_REG = 0;
    set_win_tiles(0, 0, 20, 18, pause_menu_map);
    SHOW_WIN;
}

void hide_pause_menu() NONBANKED {
    // Repousser la window hors de l'écran
    WY_REG = 144;
}
```

### Détection de collision AABB simple

```c
// Axis-Aligned Bounding Box
uint8_t collides(uint8_t ax, uint8_t ay, uint8_t aw, uint8_t ah,
                 uint8_t bx, uint8_t by, uint8_t bw, uint8_t bh) NONBANKED {
    return (ax < bx + bw) && (ax + aw > bx) &&
           (ay < by + bh) && (ay + ah > by);
}
```

### Pseudo-random number generator

```c
// LFSR 8-bit — très léger
static uint8_t rng_state = 0xAC;

uint8_t rand8() NONBANKED {
    rng_state ^= rng_state << 7;
    rng_state ^= rng_state >> 5;
    rng_state ^= rng_state << 3;
    return rng_state;
}

// Seed avec le timer hardware pour varier entre parties
void seed_rng() NONBANKED {
    rng_state = TMA_REG ^ DIV_REG;
}
```

### Compteur de frames

```c
static uint16_t frame_count = 0;

void vblank_isr() NONBANKED INTERRUPT {
    frame_count++;
    // ...
}

// Usage pour les timers
if ((frame_count - event_start) >= 60) {  // 1 seconde écoulée
    trigger_event();
}
```

---

## 14. Checklist par mini-jeu

### Avant de coder

- [ ] Assets créés en tiles 8×8, 4 couleurs max
- [ ] Tiles converties en `const uint8_t[]` (via GBTD ou script)
- [ ] Budget VRAM estimé (max 256 tiles BG+WIN partagés)
- [ ] Budget sprites estimé (max 40, max 8/scanline)
- [ ] Structure de données en RAM estimée (`sizeof()`)

### Pendant le développement

- [ ] `const` sur tous les assets → en ROM, pas en RAM
- [ ] 3 couches utilisées : BG + Window + Sprites
- [ ] Écriture VRAM uniquement dans VBlank/HBlank
- [ ] OAM mis à jour via DMA
- [ ] Input via `input_update()` une seule fois par frame
- [ ] Pas de `float`, pas de `/` → fixed-point et `>>`
- [ ] Sprites qui ne se superposent pas sur la même scanline

### Avant de passer au suivant

- [ ] Leaderboard fonctionnel avec SRAM
- [ ] Checksum sur les données de save
- [ ] Transition fade-out/fade-in vers le menu
- [ ] Aucun crash sur 10 minutes de jeu
- [ ] Testé sur Gambatte (pas seulement BGB)

---

## 15. Ressources

### Documentation

| Ressource | URL | Utilité |
|-----------|-----|---------|
| **Pan Docs** | gbdev.io/pandocs | Référence hardware complète |
| **GBDK-2020 docs** | gbdk-2020.github.io/gbdk-2020 | API C |
| **GB ASM Tutorial** | eldred.fr/gb-asm-tutorial | Assembleur |
| **awesome-gbdev** | github.com/gbdev/awesome-gbdev | Liste de ressources |

### Outils

| Outil | Utilité |
|-------|---------|
| **BGB** | Émulateur + debugger (breakpoints, VRAM viewer, profiler) |
| **Aseprite** | Éditeur de sprites avec export en indexed color |
| **GBTD** | Game Boy Tile Designer |
| **GBMB** | Game Boy Map Builder |
| **Emulicious** | Alternative à BGB, bon debugger |

### Exemples de code à étudier

- `gbdk-2020/examples/` — exemples officiels GBDK
- Projet **Tobu Tobu Girl** (open source) — code GB très propre
- **Deadeus** (open source) — gestion avancée des assets

---

*Guide rédigé pour le projet CARTRIDGE\_ — Game Boy DMG-001*  
*Stack : GBDK-2020 (C) + RGBDS optionnel — MBC5 + SRAM Battery*
