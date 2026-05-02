#include <gb/gb.h>
#include <rand.h>
#include <stdio.h>

// --- GRAPHICS DATA ---
const unsigned char GameSprites[] = {
    0x3C, 0x3C, 0x7E, 0x7E, 0x5A, 0x5A, 0x7E, 0xFF, 0x3C, 0x7E, 0x66, 0x66,
    0x42, 0x42, 0x3C, 0x3C, 0x81, 0x81, 0xC3, 0xC3, 0x7E, 0x7E, 0x3C, 0x3C,
    0x18, 0x18, 0x3C, 0x3C, 0x7E, 0x7E, 0xFF, 0xFF, 0x3C, 0x3C, 0x5A, 0x5A,
    0x7E, 0x7E, 0x18, 0x18, 0x3C, 0x3C, 0x5A, 0x5A, 0x5A, 0x5A, 0xA5, 0xA5,
    0x00, 0x00, 0x18, 0x18, 0x3C, 0x3C, 0x7E, 0x7E, 0xFF, 0xFF, 0xFF, 0xFF,
    0xDB, 0xDB, 0xFF, 0xFF, 0x18, 0x18, 0x3C, 0x3C, 0x7E, 0x7E, 0xFF, 0xFF,
    0x7E, 0x7E, 0x3C, 0x3C, 0x18, 0x18, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18,
    0x24, 0x24, 0x42, 0x42, 0x42, 0x42, 0x24, 0x24, 0x18, 0x18, 0x00, 0x00};

const unsigned char GameBkgTiles[] = {
    // 0: Grass (128)
    0x11, 0x00, 0x00, 0x44, 0x00, 0x00, 0x22, 0x00, 0x00, 0x11, 0x00, 0x00,
    0x44, 0x00, 0x00, 0x22,
    // 1: Wall (129)
    0xFF, 0xFF, 0x55, 0xAA, 0xFF, 0xFF, 0xAA, 0x55, 0xFF, 0xFF, 0x55, 0xAA,
    0xFF, 0xFF, 0xAA, 0x55,
    // 2: Heart Full (130)
    0x00, 0x00, 0x66, 0x66, 0xFF, 0xFF, 0xFF, 0xFF, 0x7E, 0x7E, 0x3C, 0x3C,
    0x18, 0x18, 0x00, 0x00,
    // 3: Heart Empty (131)
    0x00, 0x00, 0x66, 0x66, 0x99, 0x99, 0x81, 0x81, 0x42, 0x42, 0x24, 0x24,
    0x18, 0x18, 0x00, 0x00,
    // 4-16: Letters (132-144)
    0x3C, 0x3C, 0x40, 0x40, 0x3C, 0x3C, 0x02, 0x02, 0x3C, 0x3C, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, // S
    0x7E, 0x7E, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, // T
    0x3C, 0x3C, 0x42, 0x42, 0x7E, 0x7E, 0x42, 0x42, 0x42, 0x42, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, // A
    0x7C, 0x7C, 0x42, 0x42, 0x7C, 0x7C, 0x48, 0x48, 0x44, 0x44, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, // R
    0x3C, 0x3C, 0x40, 0x40, 0x4E, 0x4E, 0x42, 0x42, 0x3C, 0x3C, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, // G
    0x42, 0x42, 0x66, 0x66, 0x5A, 0x5A, 0x42, 0x42, 0x42, 0x42, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, // M
    0x7E, 0x7E, 0x40, 0x40, 0x7C, 0x7C, 0x40, 0x40, 0x7E, 0x7E, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, // E
    0x3C, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x3C, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, // O
    0x42, 0x42, 0x42, 0x42, 0x24, 0x24, 0x24, 0x24, 0x18, 0x18, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, // V
    0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0x7E, 0x7E, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, // L
    0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x3C, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, // U
    0x7C, 0x7C, 0x42, 0x42, 0x7C, 0x7C, 0x40, 0x40, 0x40, 0x40, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, // P
    0x7C, 0x7C, 0x42, 0x42, 0x7C, 0x7C, 0x42, 0x42, 0x7C, 0x7C, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, // B
    // 17-19: Spaces (145-147)
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    // Borders & Icons (Start at 148, so need to shift Digits)
    // 148: Border Corners (Using one pattern rotated or individual)
    // TL
    0xFF, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80,
    // TR
    0xFF, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01,
    // BL
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0xFF, 0x00,
    // BR
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0xFF, 0x00,
    // Horizontal
    0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0xFF, 0x00,
    // Vertical
    0x81, 0x00, 0x81, 0x00, 0x81, 0x00, 0x81, 0x00, 0x81, 0x00, 0x81, 0x00,
    0x81, 0x00, 0x81, 0x00,
    // Dagger (Icon)
    0x00, 0x00, 0x08, 0x08, 0x18, 0x18, 0x10, 0x10, 0x20, 0x20, 0x40, 0x40,
    0x80, 0x80, 0x00, 0x00,
    // Boot (Icon)
    0x00, 0x00, 0x0C, 0x0C, 0x0C, 0x0C, 0x1C, 0x1C, 0x3C, 0x3C, 0x7E, 0x7E,
    0x3C, 0x3C, 0x00, 0x00,

    // Bat (Icon)
    0x00, 0x00, 0x81, 0x81, 0xC3, 0xC3, 0xFF, 0xFF, 0x5A, 0x5A, 0x66, 0x66,
    0x3C, 0x3C, 0x18, 0x18,
    // Skull (Icon)
    0x3C, 0x3C, 0x7E, 0x7E, 0xFF, 0xFF, 0xDB, 0xDB, 0xFF, 0xFF, 0x66, 0x66,
    0x3C, 0x3C, 0x00, 0x00,

    // Digits (Shifted to 158)
    0x3C, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42,
    0x3C, 0x3C, 0x00, 0x00, 0x08, 0x08, 0x18, 0x18, 0x28, 0x28, 0x08, 0x08,
    0x08, 0x08, 0x08, 0x08, 0x3E, 0x3E, 0x00, 0x00, 0x3C, 0x3C, 0x42, 0x42,
    0x02, 0x02, 0x0C, 0x0C, 0x30, 0x30, 0x40, 0x40, 0x7E, 0x7E, 0x00, 0x00,
    0x7E, 0x7E, 0x02, 0x02, 0x1C, 0x1C, 0x02, 0x02, 0x02, 0x02, 0x42, 0x42,
    0x3C, 0x3C, 0x00, 0x00, 0x0C, 0x0C, 0x14, 0x14, 0x24, 0x24, 0x44, 0x44,
    0x7E, 0x7E, 0x04, 0x04, 0x04, 0x04, 0x00, 0x00, 0x7E, 0x7E, 0x40, 0x40,
    0x7C, 0x7C, 0x02, 0x02, 0x02, 0x02, 0x42, 0x42, 0x3C, 0x3C, 0x00, 0x00,
    0x3C, 0x3C, 0x40, 0x40, 0x7C, 0x7C, 0x42, 0x42, 0x42, 0x42, 0x42, 0x42,
    0x3C, 0x3C, 0x00, 0x00, 0x7E, 0x7E, 0x02, 0x02, 0x04, 0x04, 0x08, 0x08,
    0x10, 0x10, 0x20, 0x20, 0x20, 0x20, 0x00, 0x00, 0x3C, 0x3C, 0x42, 0x42,
    0x42, 0x42, 0x3C, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x3C, 0x3C, 0x00, 0x00,
    0x3C, 0x3C, 0x42, 0x42, 0x42, 0x42, 0x3E, 0x3E, 0x02, 0x02, 0x02, 0x02,
    0x3C, 0x3C, 0x00, 0x00,

    // Texture Tiles (168+)
    // Brick
    0xFF, 0x80, 0x80, 0xFF, 0x08, 0x08, 0xFF, 0x80, 0x80, 0xFF, 0x08, 0x08,
    0xFF, 0x00, 0x00, 0x00,
    // Roof (Slanted)
    0x01, 0x01, 0x03, 0x03, 0x07, 0x07, 0x0F, 0x0F, 0x1F, 0x1F, 0x3F, 0x3F,
    0x7F, 0x7F, 0xFF, 0xFF,
    // Stone (Speckled)
    0xFF, 0xFF, 0xDD, 0xDD, 0x77, 0x77, 0xDD, 0xDD, 0x77, 0x77, 0xDD, 0xDD,
    0x77, 0x77, 0xFF, 0xFF,
    // D
    0x78, 0x78, 0x44, 0x44, 0x44, 0x44, 0x44, 0x44, 0x78, 0x78, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    // H
    0x44, 0x44, 0x44, 0x44, 0x7C, 0x7C, 0x44, 0x44, 0x44, 0x44, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    // K
    0x48, 0x48, 0x50, 0x50, 0x60, 0x60, 0x50, 0x50, 0x48, 0x48, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    // X
    0x44, 0x44, 0x28, 0x28, 0x10, 0x10, 0x28, 0x28, 0x44, 0x44, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00};
// Tiles updated.
// Tiles updated, size increased.

// Offsets
#define TILE_GRASS 128
#define TILE_WALL 129
#define TILE_HF 130
#define TILE_HE 131
#define TILE_S 132
#define TILE_T 133
#define TILE_A 134
#define TILE_R 135
#define TILE_G 136
#define TILE_M 137
#define TILE_E 138
#define TILE_O 139
#define TILE_V 140
#define TILE_L 141
#define TILE_U 142
#define TILE_P 143
#define TILE_B 144
#define TILE_SPACE 147
#define TILE_B_TL 148
#define TILE_B_TR 149
#define TILE_B_BL 150
#define TILE_B_BR 151
#define TILE_B_HOR 152
#define TILE_B_VER 153
#define TILE_ICON_DAGGER 154
#define TILE_ICON_BOOT 155
#define TILE_ICON_BOOT 155
#define TILE_ICON_BAT 156
#define TILE_ICON_SKULL 157
#define TILE_0 158
#define TILE_BRICK 168 // 0 + 10 digits
#define TILE_ROOF 169
#define TILE_STONE 170
#define TILE_D 171
#define TILE_H 172
#define TILE_K 173
#define TILE_X 174

typedef enum {
  STATE_START,
  STATE_GAME,
  STATE_LEVELUP,
  STATE_GAMEOVER,
  STATE_NAME_ENTRY,
  STATE_HIGHSCORES
} GameState;
typedef struct {
  UINT8 x;
  UINT8 y;
  UINT8 active;
  UINT8 type;
} Entity;
typedef struct {
  UINT8 x;
  UINT8 y;
  INT8 dx;
  INT8 dy;
  UINT8 active;
} Projectile;

#define TILE_KNIGHT 0
#define TILE_BAT 1
#define TILE_SKEL 2
#define TILE_SLIME 3
#define TILE_FIREBALL 4
#define TILE_ORB 5

#define MAX_ENEMIES 10
#define MAX_PROJECTILES 15
#define MAX_ORBS 5
#define ORB_SPRITE_START 26
#define PROJ_SPRITE_START 11
#define ENEMY_SPRITE_START 1
#define PLAYER_SPRITE 0
#define ABS(x) ((x) < 0 ? -(x) : (x))

GameState current_state = STATE_START;
Entity player;
Entity enemies[MAX_ENEMIES];
Entity xp_orbs[MAX_ORBS];
Projectile projectiles[MAX_PROJECTILES];
UINT16 score = 0;
INT8 player_hp = 3;
UINT8 player_level = 1;
UINT8 attack_speed = 30;        // Unused now, keeping for safety or refactoring
UINT8 attack_cooldown_max = 60; // Slower default (1 sec)
UINT8 attack_timer = 0;
UINT8 player_speed = 2;
UINT16 player_exp = 0;
UINT16 player_exp_needed = 50;
UINT8 upgrade_option_1 = 0;
UINT8 upgrade_option_2 = 0;
UINT8 projectiles_count = 1;
INT8 max_hp = 3;
UINT8 scatter_shot = 0;
UINT8 enemies_killed = 0;
UINT8 current_stage = 1;
UINT8 collision_map[18][20];

typedef struct {
  UINT8 name[3];
  UINT16 score;
} HighScore;

HighScore* high_scores = (HighScore*)0xA000;
UINT8* sram_init = (UINT8*)0xA050;

// Upgrades
#define UPG_ATTACK_SPEED 0
#define UPG_HEAL 1
#define UPG_MOVE_SPEED 2
#define UPG_MULTISHOT 3
#define UPG_MAX_HP 4
#define UPG_SCATTER 5

// Prototypes
void setup_game_graphics(void);
void draw_frame(UINT8 x, UINT8 y, UINT8 w, UINT8 h);
void draw_text_tiles(UINT8 x, UINT8 y, unsigned char *tiles, UINT8 len);
void clear_screen(void);
void draw_hud(void);
void setup_game_background(void);
void spawn_exp(UINT8 x, UINT8 y);
void spawn_enemy(void);
void update_game(void);
void shoot(void);
void reset_game(void);
void main(void);

void update_music(void);
void setup_sound(void);
void sfx_shoot(void);
void sfx_hit(void);
void sfx_pickup(void);
void sfx_level_up(void);

void setup_game_graphics(void) {
  set_sprite_data(0, 6, GameSprites);
  set_bkg_data(128, 47, GameBkgTiles); // Increased count
  setup_sound();
}

void draw_frame(UINT8 x, UINT8 y, UINT8 w, UINT8 h) {
  UINT8 r, c;
  unsigned char row[20];
  if (w > 20) w = 20;
  for (r = 0; r < h; r++) {
    for (c = 0; c < w; c++) {
      if (r == 0 && c == 0) row[c] = TILE_B_TL;
      else if (r == 0 && c == w - 1) row[c] = TILE_B_TR;
      else if (r == h - 1 && c == 0) row[c] = TILE_B_BL;
      else if (r == h - 1 && c == w - 1) row[c] = TILE_B_BR;
      else if (r == 0 || r == h - 1) row[c] = TILE_B_HOR;
      else if (c == 0 || c == w - 1) row[c] = TILE_B_VER;
      else row[c] = TILE_SPACE;
    }
    set_bkg_tiles(x, y + r, w, 1, row);
  }
}

void draw_text_tiles(UINT8 x, UINT8 y, unsigned char *tiles, UINT8 len) {
  set_bkg_tiles(x, y, len, 1, tiles);
}

void clear_screen(void) {
  UINT8 x, y;
  unsigned char row[32];
  for (x = 0; x < 20; x++)
    row[x] = TILE_SPACE;
  for (y = 0; y < 18; y++)
    set_bkg_tiles(0, y, 20, 1, row);
}

void draw_hud(void) {
  INT8 i;
  unsigned char row[20];
  for (i = 0; i < max_hp; i++) {
    if (i < player_hp)
      row[i] = TILE_HF;
    else
      row[i] = TILE_HE;
  }
  set_win_tiles(1, 0, max_hp, 1, row);

  // Score
  row[0] = TILE_S; row[1] = TILE_SPACE;
  row[2] = TILE_0 + (score / 1000) % 10;
  row[3] = TILE_0 + (score / 100) % 10;
  row[4] = TILE_0 + (score / 10) % 10;
  row[5] = TILE_0 + (score) % 10;
  set_win_tiles(6, 0, 6, 1, row);

  UINT8 lvl_tens = (player_level / 10) % 10;
  UINT8 lvl_ones = player_level % 10;
  row[0] = TILE_0 + lvl_tens;
  row[1] = TILE_0 + lvl_ones;
  set_win_tiles(15, 0, 2, 1, row);
}

void setup_game_background(void) {
  UINT8 x, y;
  unsigned char row[32];
  
  for(y=0; y<18; y++) {
    for(x=0; x<20; x++) {
      collision_map[y][x] = 0;
    }
  }

  for (x = 0; x < 20; x++) {
    row[x] = TILE_WALL;
    collision_map[0][x] = 1;
    collision_map[17][x] = 1;
  }
  set_bkg_tiles(0, 0, 20, 1, row);
  set_bkg_tiles(0, 17, 20, 1, row);

  for (y = 1; y < 17; y++) {
    row[0] = TILE_WALL;
    collision_map[y][0] = 1;
    for (x = 1; x < 19; x++) {
      if (current_stage >= 2 && x > 2 && x < 17 && y > 2 && y < 15 && (rand() % 8) == 0) {
        row[x] = TILE_BRICK;
        collision_map[y][x] = 1;
      } else {
        row[x] = TILE_GRASS;
      }
    }
    row[19] = TILE_WALL;
    collision_map[y][19] = 1;
    set_bkg_tiles(0, y, 20, 1, row);
  }

  // Ensure player start position is free
  collision_map[9][10] = 0;
  unsigned char grass[1] = {TILE_GRASS};
  set_bkg_tiles(10, 9, 1, 1, grass);

  move_win(7, 136);
  draw_hud();
  SHOW_WIN;
  SHOW_BKG;
}

void spawn_exp(UINT8 x, UINT8 y) {
  UINT8 i;
  if ((rand() % 2) == 0)
    return;
  for (i = 0; i < MAX_ORBS; i++) {
    if (!xp_orbs[i].active) {
      xp_orbs[i].active = 1;
      xp_orbs[i].x = x;
      xp_orbs[i].y = y;
      set_sprite_tile(ORB_SPRITE_START + i, 5);
      move_sprite(ORB_SPRITE_START + i, x, y);
      break;
    }
  }
}

void spawn_enemy(void) {
  UINT8 i, active_count = 0;
  
  for (i = 0; i < MAX_ENEMIES; i++) {
    if (enemies[i].active) active_count++;
  }
  if (active_count >= 7) return; // Strict maximum cap

  for (i = 0; i < MAX_ENEMIES; i++) {
    if (!enemies[i].active) {
      enemies[i].active = 1;
      enemies[i].type = rand() % 3;
      UINT8 r = rand() % 4;
      if (r == 0) {
        enemies[i].x = 8;
        enemies[i].y = (rand() % 120) + 16;
      } else if (r == 1) {
        enemies[i].x = 160;
        enemies[i].y = (rand() % 120) + 16;
      } else if (r == 2) {
        enemies[i].x = (rand() % 152) + 8;
        enemies[i].y = 16;
      } else {
        enemies[i].x = (rand() % 152) + 8;
        enemies[i].y = 136;
      }
      set_sprite_tile(ENEMY_SPRITE_START + i, enemies[i].type + 1);
      move_sprite(ENEMY_SPRITE_START + i, enemies[i].x, enemies[i].y);
      break;
    }
  }
}

void update_game(void) {
  UINT8 i, j;
  UINT8 input = joypad();
  INT16 bg_x = player.x - 8;
  INT16 bg_y = player.y - 16;
  if (input & J_UP) {
    if (!collision_map[(bg_y - player_speed)/8][bg_x/8] && !collision_map[(bg_y - player_speed)/8][(bg_x+7)/8]) player.y -= player_speed;
  }
  if (input & J_DOWN) {
    if (!collision_map[(bg_y + 7 + player_speed)/8][bg_x/8] && !collision_map[(bg_y + 7 + player_speed)/8][(bg_x+7)/8]) player.y += player_speed;
  }
  if (input & J_LEFT) {
    if (!collision_map[bg_y/8][(bg_x - player_speed)/8] && !collision_map[(bg_y+7)/8][(bg_x - player_speed)/8]) player.x -= player_speed;
  }
  if (input & J_RIGHT) {
    if (!collision_map[bg_y/8][(bg_x + 7 + player_speed)/8] && !collision_map[(bg_y+7)/8][(bg_x + 7 + player_speed)/8]) player.x += player_speed;
  }

  if (player.x < 16)
    player.x = 16;
  if (player.x > 152)
    player.x = 152;
  if (player.y < 24)
    player.y = 24;
  if (player.y > 130)
    player.y = 130;
  move_sprite(PLAYER_SPRITE, player.x, player.y);

  for (i = 0; i < MAX_ENEMIES; i++) {
    if (enemies[i].active) {
      INT16 ex = enemies[i].x - 8;
      INT16 ey = enemies[i].y - 16;
      if (enemies[i].x < player.x) {
         if (!collision_map[ey/8][(ex+1+7)/8] && !collision_map[(ey+7)/8][(ex+1+7)/8]) enemies[i].x++;
      }
      if (enemies[i].x > player.x) {
         if (!collision_map[ey/8][(ex-1)/8] && !collision_map[(ey+7)/8][(ex-1)/8]) enemies[i].x--;
      }
      if (enemies[i].y < player.y) {
         if (!collision_map[(ey+1+7)/8][ex/8] && !collision_map[(ey+1+7)/8][(ex+7)/8]) enemies[i].y++;
      }
      if (enemies[i].y > player.y) {
         if (!collision_map[(ey-1)/8][ex/8] && !collision_map[(ey-1)/8][(ex+7)/8]) enemies[i].y--;
      }
      move_sprite(ENEMY_SPRITE_START + i, enemies[i].x, enemies[i].y);
      if (ABS((INT16)enemies[i].x - player.x) < 6 &&
          ABS((INT16)enemies[i].y - player.y) < 6) {
        sfx_hit();
        player_hp--;
        draw_hud();
        enemies[i].active = 0;
        move_sprite(ENEMY_SPRITE_START + i, 0, 0);
        if (player_hp <= 0)
          current_state = STATE_GAMEOVER;
      }
    }
  }

  for (i = 0; i < MAX_PROJECTILES; i++) {
    if (projectiles[i].active) {
      projectiles[i].x += projectiles[i].dx;
      projectiles[i].y += projectiles[i].dy;
      // Extended range check
      if (projectiles[i].x < 2 || projectiles[i].x > 166 ||
          projectiles[i].y < 10 || projectiles[i].y > 158) {
        projectiles[i].active = 0;
        move_sprite(PROJ_SPRITE_START + i, 0, 0);
        continue;
      }
      // Wall collision check
      INT16 px = projectiles[i].x - 8;
      INT16 py = projectiles[i].y - 16;
      if (px >= 0 && px < 160 && py >= 0 && py < 144) {
        if (collision_map[(py+4)/8][(px+4)/8]) {
          projectiles[i].active = 0;
          move_sprite(PROJ_SPRITE_START + i, 0, 0);
          continue;
        }
      }
      move_sprite(PROJ_SPRITE_START + i, projectiles[i].x, projectiles[i].y);
      for (j = 0; j < MAX_ENEMIES; j++) {
        if (enemies[j].active) {
          if (ABS((INT16)projectiles[i].x - enemies[j].x) < 8 &&
              ABS((INT16)projectiles[i].y - enemies[j].y) < 8) {
            sfx_hit();
            enemies[j].active = 0;
            move_sprite(ENEMY_SPRITE_START + j, 0, 0);
            spawn_exp(enemies[j].x, enemies[j].y);
            projectiles[i].active = 0;
            move_sprite(PROJ_SPRITE_START + i, 0, 0);
            score += 10;
            enemies_killed++;
            draw_hud();
          }
        }
      }
    }
  }

  for (i = 0; i < MAX_ORBS; i++) {
    if (xp_orbs[i].active) {
      if (ABS((INT16)xp_orbs[i].x - player.x) < 8 &&
          ABS((INT16)xp_orbs[i].y - player.y) < 8) {
        sfx_pickup();
        xp_orbs[i].active = 0;
        move_sprite(ORB_SPRITE_START + i, 0, 0);
        player_exp += 15;
        if (player_exp >= player_exp_needed) {
          player_exp = 0;
          player_exp_needed += 25;
          player_exp_needed += 25;
          current_state = STATE_LEVELUP;
          sfx_level_up();

          // Pick 2 random upgrades
          upgrade_option_1 = rand() % 6;
          do {
            upgrade_option_2 = rand() % 6;
          } while (upgrade_option_1 == upgrade_option_2);
        }
      }
    }
  }

  // Level progression
  if (enemies_killed >= 15 && current_stage == 1) {
    current_stage = 2;
    enemies_killed = 0;
    
    // Clear entities
    for (i = 0; i < MAX_ENEMIES; i++) { enemies[i].active = 0; move_sprite(ENEMY_SPRITE_START + i, 0, 0); }
    for (i = 0; i < MAX_PROJECTILES; i++) { projectiles[i].active = 0; move_sprite(PROJ_SPRITE_START + i, 0, 0); }
    for (i = 0; i < MAX_ORBS; i++) { xp_orbs[i].active = 0; move_sprite(ORB_SPRITE_START + i, 0, 0); }
    
    player.x = 80;
    player.y = 72;
    move_sprite(PLAYER_SPRITE, player.x, player.y);
    setup_game_background();
  }
}

void shoot(void) {
  UINT8 i, j, s;

  UINT8 target_idx = 255;
  UINT16 min_dist = 65535;

  for (UINT8 k = 0; k < MAX_ENEMIES; k++) {
    if (enemies[k].active) {
      INT16 dx = enemies[k].x - player.x;
      INT16 dy = enemies[k].y - player.y;
      UINT16 dist = ABS(dx) + ABS(dy);
      if (dist < min_dist) {
        min_dist = dist;
        target_idx = k;
      }
    }
  }

  INT8 base_dx = 3;
  INT8 base_dy = 0;

  if (target_idx != 255) {
    INT16 dx = enemies[target_idx].x - player.x;
    INT16 dy = enemies[target_idx].y - player.y;

    if (ABS(dx) > ABS(dy) * 2) {
      base_dx = (dx > 0) ? 3 : -3;
      base_dy = 0;
    } else if (ABS(dy) > ABS(dx) * 2) {
      base_dx = 0;
      base_dy = (dy > 0) ? 3 : -3;
    } else {
      base_dx = (dx > 0) ? 2 : -2;
      base_dy = (dy > 0) ? 2 : -2;
    }
  }

  UINT8 num_to_spawn = scatter_shot ? 3 : 1;

  for (j = 0; j < projectiles_count; j++) {
    for (s = 0; s < num_to_spawn; s++) {
      for (i = 0; i < MAX_PROJECTILES; i++) {
        if (!projectiles[i].active) {
          projectiles[i].active = 1;
          projectiles[i].x = player.x;
          projectiles[i].y = player.y;

          INT8 p_dx = base_dx;
          INT8 p_dy = base_dy;

          if (j == 1) { // Shoot backwards
            p_dx = -base_dx;
            p_dy = -base_dy;
          } else if (j == 2) { // Shoot perpendicular
            p_dx = -base_dy;
            p_dy = base_dx;
          }

          if (s == 1) { // Spread +
            if (p_dx != 0 && p_dy == 0) p_dy += 2;
            else if (p_dy != 0 && p_dx == 0) p_dx += 2;
            else { p_dx += 1; p_dy -= 1; }
          } else if (s == 2) { // Spread -
            if (p_dx != 0 && p_dy == 0) p_dy -= 2;
            else if (p_dy != 0 && p_dx == 0) p_dx -= 2;
            else { p_dx -= 1; p_dy += 1; }
          }

          projectiles[i].dx = p_dx;
          projectiles[i].dy = p_dy;

          set_sprite_tile(PROJ_SPRITE_START + i, 4);
          move_sprite(PROJ_SPRITE_START + i, player.x, player.y);
          break; // Break i loop, next s
        }
      }
    }
  }
  sfx_shoot();
} // Correctly closed shoot

void setup_sound(void) {
  NR52_REG = 0x80; // Turn on sound
  NR50_REG = 0x77; // Max volume
  NR51_REG = 0xFF; // All channels
}

void sfx_shoot(void) {
  NR10_REG = 0x00;
  NR11_REG = 0x40;
  NR12_REG = 0x73;
  NR13_REG = 0x00;
  NR14_REG = 0xC3;
}

void sfx_hit(void) {
  NR41_REG = 0x00;
  NR42_REG = 0xF1;
  NR43_REG = 0x31;
  NR44_REG = 0xC0;
}

void sfx_pickup(void) {
  NR10_REG = 0x00;
  NR11_REG = 0x80;
  NR12_REG = 0x73;
  NR13_REG = 0xFF;
  NR14_REG = 0xC5;
}

void sfx_level_up(void) {
  NR10_REG = 0x16;
  NR11_REG = 0x80;
  NR12_REG = 0x73;
  NR13_REG = 0x00;
  NR14_REG = 0xC6;
}

void update_music(void) {
  static UINT8 music_timer = 0;
  static UINT8 note_index = 0;
  const UINT8 notes_low[] = {0x00, 0x40, 0x70, 0x00, 0x40, 0x70, 0x00, 0x00};
  const UINT8 notes_high[] = {0x86, 0x86, 0x86, 0x87, 0x87, 0x87, 0x86, 0x86};

  music_timer++;
  if (music_timer > 12) { 
    music_timer = 0;
    NR21_REG = 0x40; 
    NR22_REG = 0x72; 
    NR23_REG = notes_low[note_index];
    NR24_REG = notes_high[note_index];
    note_index++;
    if (note_index > 7) note_index = 0;
  }
}

void reset_game(void) {
  UINT8 i;
  for (i = 0; i < MAX_ENEMIES; i++)
    enemies[i].active = 0;
  for (i = 0; i < MAX_PROJECTILES; i++)
    projectiles[i].active = 0;
  for (i = 0; i < MAX_ORBS; i++)
    xp_orbs[i].active = 0;
  for (i = 0; i < 40; i++)
    move_sprite(i, 0, 0);
  player.x = 80;
  player.y = 72;
  player_hp = 3;
  max_hp = 3;
  projectiles_count = 1;
  scatter_shot = 0;
  enemies_killed = 0;
  current_stage = 1;
  player_level = 1;
  player_exp = 0;
  attack_cooldown_max = 60;
  player_speed = 2;
  score = 0;
  setup_game_graphics();
  setup_game_background();
  set_sprite_tile(PLAYER_SPRITE, TILE_KNIGHT);
  move_sprite(PLAYER_SPRITE, player.x, player.y);
  SHOW_SPRITES;
}

void main(void) {
  UINT8 timer = 0;
  wait_vbl_done();
  DISPLAY_OFF;

  initrand(DIV_REG);
  BGP_REG = 0xE4;
  OBP0_REG = 0xE4;
  OBP1_REG = 0xE4;
  enable_interrupts();

  // SRAM Initialization
  ENABLE_RAM;
  if (*sram_init != 42) {
    *sram_init = 42;
    for (UINT8 i = 0; i < 7; i++) {
      high_scores[i].name[0] = TILE_A;
      high_scores[i].name[1] = TILE_A;
      high_scores[i].name[2] = TILE_A;
      high_scores[i].score = 100 - (i * 10);
    }
  }
  DISABLE_RAM;

  // START SCREEN PREP
  setup_game_graphics();
  clear_screen();

  // Draw START
  unsigned char txt[] = {TILE_S, TILE_T, TILE_A, TILE_R, TILE_T};
  draw_text_tiles(8, 8, txt, 5);
  unsigned char txt2[] = {TILE_A};
  draw_text_tiles(9, 10, txt2, 1);

  SHOW_BKG;
  DISPLAY_ON;

  while (1) {
    if (current_state == STATE_START) {
      clear_screen();
      draw_frame(0, 0, 20, 18); // Main border

      // Title Box
      draw_frame(3, 2, 14, 6);
      unsigned char t1[] = {TILE_V, TILE_A, TILE_M, TILE_P};
      draw_text_tiles(8, 4, t1, 4);
      unsigned char t2[] = {TILE_S, TILE_U, TILE_R, TILE_V};
      draw_text_tiles(8, 5, t2, 4);

      // Draw Castle (Procedural)
      unsigned char brick[1];
      brick[0] = TILE_BRICK;
      unsigned char roof[1];
      roof[0] = TILE_ROOF;
      UINT8 cx, cy;
      for (cx = 5; cx < 15; cx++) {
        for (cy = 12; cy < 17; cy++) {
          set_bkg_tiles(cx, cy, 1, 1, brick);
        }
      }
      // Roof line
      for (cx = 5; cx < 15; cx++) {
        set_bkg_tiles(cx, 11, 1, 1, roof);
      }

      // Blinking Prompt
      UINT8 blink = 0;
      while (!(joypad() & J_START)) {
        blink++;
        if (blink % 60 < 30) {
          unsigned char st[] = {TILE_S, TILE_T, TILE_A, TILE_R, TILE_T};
          draw_text_tiles(7, 14, st, 5);
        } else {
          unsigned char sp[] = {TILE_SPACE, TILE_SPACE, TILE_SPACE, TILE_SPACE, TILE_SPACE};
          draw_text_tiles(7, 14, sp, 5);
        }
        wait_vbl_done();
      }
      waitpadup();
      reset_game();
      current_state = STATE_GAME;
    } else if (current_state == STATE_GAME) {
      timer++;
      if (timer > 65) {
        spawn_enemy();
        timer = 0;
      }
      if ((timer % 3) == 0)
        update_game();

      // Attack Logic
      if (attack_timer > 0) {
        attack_timer--;
      }

      if ((joypad() & J_A) && attack_timer == 0) {
        shoot();
        attack_timer = attack_cooldown_max;
      }

      update_music();

      wait_vbl_done();
    } else if (current_state == STATE_LEVELUP) {
      wait_vbl_done();
      HIDE_WIN;
      SHOW_BKG;
      HIDE_SPRITES;
      clear_screen();
      draw_frame(0, 0, 20, 18);
      draw_frame(2, 1, 16, 4); // Title box

      unsigned char txt[] = {TILE_L, TILE_V, TILE_L, TILE_SPACE, TILE_U, TILE_P};
      draw_text_tiles(7, 2, txt, 6);

      // Draw Boxes (Vertical layout)
      draw_frame(2, 6, 16, 4); // Top Box (Opt 1)
      draw_frame(2, 11, 16, 4); // Bottom Box (Opt 2)

      UINT8 selected_opt = 0; // 0=Top, 1=Bottom

      // Opt 1
      if (upgrade_option_1 == UPG_ATTACK_SPEED) {
        unsigned char t[] = {TILE_ICON_DAGGER, TILE_SPACE, TILE_A, TILE_T, TILE_K, TILE_SPACE, TILE_S, TILE_P, TILE_D};
        draw_text_tiles(5, 7, t, 9);
      } else if (upgrade_option_1 == UPG_HEAL) {
        unsigned char t[] = {TILE_HF, TILE_SPACE, TILE_H, TILE_E, TILE_A, TILE_L};
        draw_text_tiles(5, 7, t, 6);
      } else if (upgrade_option_1 == UPG_MOVE_SPEED) {
        unsigned char t[] = {TILE_ICON_BOOT, TILE_SPACE, TILE_S, TILE_P, TILE_D, TILE_SPACE, TILE_U, TILE_P};
        draw_text_tiles(5, 7, t, 8);
      } else if (upgrade_option_1 == UPG_MULTISHOT) {
        unsigned char t[] = {TILE_M, TILE_SPACE, TILE_M, TILE_O, TILE_R, TILE_E, TILE_SPACE, TILE_S, TILE_H, TILE_O, TILE_T};
        draw_text_tiles(5, 7, t, 11);
      } else if (upgrade_option_1 == UPG_MAX_HP) {
        unsigned char t[] = {TILE_HF, TILE_SPACE, TILE_M, TILE_A, TILE_X, TILE_SPACE, TILE_H, TILE_P};
        draw_text_tiles(5, 7, t, 8);
      } else if (upgrade_option_1 == UPG_SCATTER) {
        unsigned char t[] = {TILE_ICON_DAGGER, TILE_SPACE, TILE_S, TILE_P, TILE_R, TILE_E, TILE_A, TILE_D};
        draw_text_tiles(5, 7, t, 8);
      }

      // Opt 2
      if (upgrade_option_2 == UPG_ATTACK_SPEED) {
        unsigned char t[] = {TILE_ICON_DAGGER, TILE_SPACE, TILE_A, TILE_T, TILE_K, TILE_SPACE, TILE_S, TILE_P, TILE_D};
        draw_text_tiles(5, 12, t, 9);
      } else if (upgrade_option_2 == UPG_HEAL) {
        unsigned char t[] = {TILE_HF, TILE_SPACE, TILE_H, TILE_E, TILE_A, TILE_L};
        draw_text_tiles(5, 12, t, 6);
      } else if (upgrade_option_2 == UPG_MOVE_SPEED) {
        unsigned char t[] = {TILE_ICON_BOOT, TILE_SPACE, TILE_S, TILE_P, TILE_D, TILE_SPACE, TILE_U, TILE_P};
        draw_text_tiles(5, 12, t, 8);
      } else if (upgrade_option_2 == UPG_MULTISHOT) {
        unsigned char t[] = {TILE_M, TILE_SPACE, TILE_M, TILE_O, TILE_R, TILE_E, TILE_SPACE, TILE_S, TILE_H, TILE_O, TILE_T};
        draw_text_tiles(5, 12, t, 11);
      } else if (upgrade_option_2 == UPG_MAX_HP) {
        unsigned char t[] = {TILE_HF, TILE_SPACE, TILE_M, TILE_A, TILE_X, TILE_SPACE, TILE_H, TILE_P};
        draw_text_tiles(5, 12, t, 8);
      } else if (upgrade_option_2 == UPG_SCATTER) {
        unsigned char t[] = {TILE_ICON_DAGGER, TILE_SPACE, TILE_S, TILE_P, TILE_R, TILE_E, TILE_A, TILE_D};
        draw_text_tiles(5, 12, t, 8);
      }

      while (1) {
        UINT8 input = joypad();

        // Highlight selection
        unsigned char cursor[] = {TILE_ICON_SKULL}; 
        unsigned char clear[] = {TILE_SPACE};

        if (selected_opt == 0) {
          draw_text_tiles(3, 7, cursor, 1);
          draw_text_tiles(3, 12, clear, 1);
        } else {
          draw_text_tiles(3, 7, clear, 1);
          draw_text_tiles(3, 12, cursor, 1);
        }

        if (input & J_UP)
          selected_opt = 0;
        if (input & J_DOWN)
          selected_opt = 1;

        if (input & J_START) {
          UINT8 choice =
              (selected_opt == 0) ? upgrade_option_1 : upgrade_option_2;

          if (choice == UPG_ATTACK_SPEED) {
            if (attack_cooldown_max > 10)
              attack_cooldown_max -= 5;
          } else if (choice == UPG_HEAL) {
            player_hp = max_hp;
          } else if (choice == UPG_MOVE_SPEED) {
            if (player_speed < 4)
              player_speed++;
          } else if (choice == UPG_MULTISHOT) {
            if (projectiles_count < 3)
              projectiles_count++;
          } else if (choice == UPG_MAX_HP) {
            if (max_hp < 5)
              max_hp++;
            player_hp = max_hp;
          } else if (choice == UPG_SCATTER) {
            scatter_shot = 1;
          }
          break;
        }
        wait_vbl_done();
      }
      waitpadup();
      setup_game_background();
      set_sprite_tile(PLAYER_SPRITE, TILE_KNIGHT);
      move_sprite(PLAYER_SPRITE, player.x, player.y);
      SHOW_SPRITES;
      current_state = STATE_GAME;
    } else if (current_state == STATE_GAMEOVER) {
      wait_vbl_done();
      HIDE_WIN;
      SHOW_BKG;
      HIDE_SPRITES;
      clear_screen();
      draw_frame(0, 0, 20, 18);
      draw_frame(4, 3, 12, 5);

      unsigned char txt[] = {TILE_G, TILE_A, TILE_M, TILE_E, TILE_SPACE,
                             TILE_O, TILE_V, TILE_E, TILE_R};
      draw_text_tiles(5, 5, txt, 9);

      // Draw Tombstone (Procedural)
      unsigned char stone[1];
      stone[0] = TILE_STONE;
      // Base
      UINT8 cx, cy;
      for (cx = 7; cx < 13; cx++) {
        for (cy = 12; cy < 17; cy++) {
          set_bkg_tiles(cx, cy, 1, 1, stone);
        }
      }

      unsigned char skull[] = {TILE_ICON_SKULL};
      draw_text_tiles(9, 14, skull, 1);

      UINT8 blink = 0;
      while (!(joypad() & J_START)) {
        blink++;
        if (blink % 60 < 30) {
          unsigned char st[] = {TILE_S, TILE_T, TILE_A, TILE_R, TILE_T};
          draw_text_tiles(7, 10, st, 5);
        } else {
          unsigned char sp[] = {TILE_SPACE, TILE_SPACE, TILE_SPACE, TILE_SPACE, TILE_SPACE};
          draw_text_tiles(7, 10, sp, 5);
        }
        wait_vbl_done();
      }
      waitpadup();

      ENABLE_RAM;
      if (score > high_scores[6].score) {
        current_state = STATE_NAME_ENTRY;
      } else {
        current_state = STATE_START;
      }
      DISABLE_RAM;
    } else if (current_state == STATE_NAME_ENTRY) {
      unsigned char alphabet[] = {TILE_A, TILE_B, TILE_D, TILE_E, TILE_G, TILE_H, TILE_K, TILE_L, TILE_M, TILE_O, TILE_P, TILE_R, TILE_S, TILE_T, TILE_U, TILE_V, TILE_X};
      UINT8 name_idx[3] = {0, 0, 0}; // indices into alphabet
      UINT8 cursor_pos = 0;
      
      clear_screen();
      draw_frame(2, 4, 16, 6);
      unsigned char n[] = {TILE_T, TILE_O, TILE_P, TILE_SPACE};
      draw_text_tiles(8, 5, n, 4);

      while (1) {
        unsigned char display_name[3];
        display_name[0] = alphabet[name_idx[0]];
        display_name[1] = alphabet[name_idx[1]];
        display_name[2] = alphabet[name_idx[2]];
        draw_text_tiles(8, 7, display_name, 3);
        
        unsigned char cursor[] = {TILE_SPACE};
        unsigned char clear[] = {TILE_SPACE};
        if ((timer % 60) < 30) cursor[0] = TILE_ICON_SKULL;
        draw_text_tiles(8 + cursor_pos, 8, cursor, 1);
        
        UINT8 input = joypad();
        if (input & J_UP) { 
          name_idx[cursor_pos]++; 
          if (name_idx[cursor_pos] >= 17) name_idx[cursor_pos] = 0; 
          waitpadup(); 
        }
        if (input & J_DOWN) { 
          if (name_idx[cursor_pos] == 0) name_idx[cursor_pos] = 16; 
          else name_idx[cursor_pos]--; 
          waitpadup(); 
        }
        if (input & J_LEFT) { 
          draw_text_tiles(8 + cursor_pos, 8, clear, 1);
          if (cursor_pos > 0) cursor_pos--; 
          waitpadup(); 
        }
        if (input & J_RIGHT) { 
          draw_text_tiles(8 + cursor_pos, 8, clear, 1);
          if (cursor_pos < 2) cursor_pos++; 
          waitpadup(); 
        }
        if (input & J_A) {
          draw_text_tiles(8 + cursor_pos, 8, clear, 1);
          if (cursor_pos < 2) cursor_pos++;
          else break;
          waitpadup();
        }
        if (input & J_START) { break; }
        wait_vbl_done();
        timer++;
      }
      waitpadup();
      
      // Save High Score
      ENABLE_RAM;
      UINT8 insert_pos = 6;
      while (insert_pos > 0 && score > high_scores[insert_pos - 1].score) {
        insert_pos--;
      }
      for (INT8 i = 5; i >= (INT8)insert_pos; i--) {
        high_scores[i + 1].score = high_scores[i].score;
        high_scores[i + 1].name[0] = high_scores[i].name[0];
        high_scores[i + 1].name[1] = high_scores[i].name[1];
        high_scores[i + 1].name[2] = high_scores[i].name[2];
      }
      high_scores[insert_pos].score = score;
      high_scores[insert_pos].name[0] = alphabet[name_idx[0]];
      high_scores[insert_pos].name[1] = alphabet[name_idx[1]];
      high_scores[insert_pos].name[2] = alphabet[name_idx[2]];
      DISABLE_RAM;

      current_state = STATE_HIGHSCORES;
    } else if (current_state == STATE_HIGHSCORES) {
      clear_screen();
      draw_frame(0, 0, 20, 18);
      
      unsigned char title[] = {TILE_T, TILE_O, TILE_P, TILE_SPACE, TILE_0 + 7};
      draw_text_tiles(7, 2, title, 5);

      ENABLE_RAM;
      for (UINT8 i = 0; i < 7; i++) {
        UINT8 y = 4 + (i * 2);
        unsigned char rank[] = {TILE_0 + i + 1, TILE_SPACE};
        draw_text_tiles(2, y, rank, 2);
        
        draw_text_tiles(5, y, high_scores[i].name, 3);
        
        unsigned char sc[5];
        sc[0] = TILE_0 + (high_scores[i].score / 10000) % 10;
        sc[1] = TILE_0 + (high_scores[i].score / 1000) % 10;
        sc[2] = TILE_0 + (high_scores[i].score / 100) % 10;
        sc[3] = TILE_0 + (high_scores[i].score / 10) % 10;
        sc[4] = TILE_0 + (high_scores[i].score) % 10;
        draw_text_tiles(11, y, sc, 5);
      }
      DISABLE_RAM;

      while (!(joypad() & J_START)) {
        wait_vbl_done();
      }
      waitpadup();
      current_state = STATE_START;
    }
  }
}
