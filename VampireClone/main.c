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
    0x77, 0x77, 0xFF, 0xFF};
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

typedef enum {
  STATE_START,
  STATE_GAME,
  STATE_LEVELUP,
  STATE_GAMEOVER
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
#define MAX_PROJECTILES 5
#define MAX_ORBS 5
#define ORB_SPRITE_START 16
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
UINT8 player_speed = 1;
UINT16 player_exp = 0;
UINT16 player_exp_needed = 50;
UINT8 upgrade_option_1 = 0;
UINT8 upgrade_option_2 = 0;
UINT8 projectiles_count = 1;
INT8 max_hp = 3;

// Upgrades
#define UPG_ATTACK_SPEED 0
#define UPG_HEAL 1
#define UPG_MOVE_SPEED 2
#define UPG_MULTISHOT 3
#define UPG_MAX_HP 4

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

void setup_game_graphics(void) {
  set_sprite_data(0, 6, GameSprites);
  set_bkg_data(128, 45, GameBkgTiles); // Increased count
  setup_sound();
}

void draw_frame(UINT8 x, UINT8 y, UINT8 w, UINT8 h) { return; }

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

  UINT8 lvl_tens = (player_level / 10) % 10;
  UINT8 lvl_ones = player_level % 10;
  row[0] = TILE_0 + lvl_tens;
  row[1] = TILE_0 + lvl_ones;
  set_win_tiles(15, 0, 2, 1, row);
}

void setup_game_background(void) {
  UINT8 x, y;
  unsigned char row[32];
  for (x = 0; x < 20; x++)
    row[x] = TILE_WALL;
  set_bkg_tiles(0, 0, 20, 1, row);
  set_bkg_tiles(0, 17, 20, 1, row);
  for (y = 1; y < 17; y++) {
    row[0] = TILE_WALL;
    for (x = 1; x < 19; x++)
      row[x] = TILE_GRASS;
    row[19] = TILE_WALL;
    set_bkg_tiles(0, y, 20, 1, row);
  }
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
  UINT8 i;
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
  if (input & J_UP)
    player.y -= player_speed;
  if (input & J_DOWN)
    player.y += player_speed;
  if (input & J_LEFT)
    player.x -= player_speed;
  if (input & J_RIGHT)
    player.x += player_speed;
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
      if (enemies[i].x < player.x)
        enemies[i].x++;
      if (enemies[i].x > player.x)
        enemies[i].x--;
      if (enemies[i].y < player.y)
        enemies[i].y++;
      if (enemies[i].y > player.y)
        enemies[i].y--;
      move_sprite(ENEMY_SPRITE_START + i, enemies[i].x, enemies[i].y);
      if (ABS((INT16)enemies[i].x - player.x) < 6 &&
          ABS((INT16)enemies[i].y - player.y) < 6) {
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
      move_sprite(PROJ_SPRITE_START + i, projectiles[i].x, projectiles[i].y);
      for (j = 0; j < MAX_ENEMIES; j++) {
        if (enemies[j].active) {
          if (ABS((INT16)projectiles[i].x - enemies[j].x) < 8 &&
              ABS((INT16)projectiles[i].y - enemies[j].y) < 8) {
            enemies[j].active = 0;
            move_sprite(ENEMY_SPRITE_START + j, 0, 0);
            spawn_exp(enemies[j].x, enemies[j].y);
            projectiles[i].active = 0;
            move_sprite(PROJ_SPRITE_START + i, 0, 0);
            score += 10;
          }
        }
      }
    }
  }

  for (i = 0; i < MAX_ORBS; i++) {
    if (xp_orbs[i].active) {
      if (ABS((INT16)xp_orbs[i].x - player.x) < 8 &&
          ABS((INT16)xp_orbs[i].y - player.y) < 8) {
        xp_orbs[i].active = 0;
        move_sprite(ORB_SPRITE_START + i, 0, 0);
        player_exp += 15;
        if (player_exp >= player_exp_needed) {
          player_exp = 0;
          player_exp_needed += 25;
          player_exp_needed += 25;
          current_state = STATE_LEVELUP;

          // Pick 2 random upgrades
          upgrade_option_1 = rand() % 5;
          do {
            upgrade_option_2 = rand() % 5;
          } while (upgrade_option_1 == upgrade_option_2);
        }
      }
    }
  }
}

void shoot(void) {
  UINT8 i;
  UINT8 shots_left = projectiles_count;

  for (i = 0; i < MAX_PROJECTILES && shots_left > 0; i++) {
    if (!projectiles[i].active) {
      shots_left--;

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

      projectiles[i].active = 1;
      projectiles[i].x = player.x;
      projectiles[i].y = player.y;

      if (target_idx == 255) {
        // Default shoot right if no enemies
        projectiles[i].dx = 3;
        projectiles[i].dy = 0;
      } else {
        INT16 dx = enemies[target_idx].x - player.x;
        INT16 dy = enemies[target_idx].y - player.y;

        if (ABS(dx) > ABS(dy) * 2) {
          projectiles[i].dx = (dx > 0) ? 3 : -3;
          projectiles[i].dy = 0;
        } else if (ABS(dy) > ABS(dx) * 2) {
          projectiles[i].dx = 0;
          projectiles[i].dy = (dy > 0) ? 3 : -3;
        } else {
          projectiles[i].dx = (dx > 0) ? 2 : -2;
          projectiles[i].dy = (dy > 0) ? 2 : -2;
        }

        // Spread for multishot
        if (projectiles_count > 1 && shots_left == 0) {
          // Modify last shot slightly
          if (projectiles[i].dx != 0)
            projectiles[i].dy += 1;
          else
            projectiles[i].dx += 1;
        }
      }

      set_sprite_tile(PROJ_SPRITE_START + i, 4);
      move_sprite(PROJ_SPRITE_START + i, player.x, player.y);
    }
  }
} // Correctly closed shoot

void setup_sound(void) {
  NR52_REG = 0x80; // Turn on sound
  NR50_REG = 0x77; // Max volume
  NR51_REG = 0xFF; // All channels
}

void update_music(void) {
  // Simple 4 note loop
  static UINT8 music_timer = 0;
  static UINT8 note_index = 0;

  music_timer++;
  if (music_timer > 30) { // Every ~0.5 sec
    music_timer = 0;

    NR10_REG = 0x00; // No sweep
    NR11_REG = 0x80; // 50% Duty
    NR12_REG = 0xF3; // Envelope

    // C-E-G-C Pattern (Approx freqs)
    if (note_index == 0) {
      NR13_REG = 0x2C;
      NR14_REG = 0x87; // C5
    } else if (note_index == 1) {
      NR13_REG = 0x6D;
      NR14_REG = 0x87; // E5
    } else if (note_index == 2) {
      NR13_REG = 0x9D;
      NR14_REG = 0x87; // G5
    } else {
      NR13_REG = 0x2C;
      NR14_REG = 0x87; // C5 (Repeat)
    }

    note_index++;
    if (note_index > 3)
      note_index = 0;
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
  player_level = 1;
  player_exp = 0;
  attack_cooldown_max = 60;
  player_speed = 1;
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

      // Draw Castle (Procedural)
      unsigned char brick[1];
      brick[0] = TILE_BRICK;
      unsigned char roof[1];
      roof[0] = TILE_ROOF;
      UINT8 cx, cy;
      for (cx = 2; cx < 18; cx++) {
        for (cy = 10; cy < 17; cy++) {
          set_bkg_tiles(cx, cy, 1, 1, brick);
        }
      }
      // Roof line
      for (cx = 2; cx < 18; cx++) {
        set_bkg_tiles(cx, 9, 1, 1, roof);
      }

      // Draw Bat
      unsigned char bat[] = {TILE_ICON_BAT};
      draw_text_tiles(9, 4, bat, 1);

      // Draw START
      unsigned char txt[] = {TILE_S, TILE_T, TILE_A, TILE_R, TILE_T};
      draw_text_tiles(8, 6, txt, 5); // Raised slightly

      // Blinking Prompt
      UINT8 blink = 0;
      while (!(joypad() & J_START)) {
        blink++;
        if (blink % 60 < 30) {
          unsigned char p[] = {TILE_P, TILE_R,     TILE_E, TILE_S,
                               TILE_S, TILE_SPACE, TILE_S, TILE_T,
                               TILE_A, TILE_R,     TILE_T};
          // "PRESS START" - wait, we don't have P,R,E,S,S defined easily in
          // sequence? We have tiles: S, T, A, R, G, M, E, O, V, L, U, P, B "P R
          // E S S" P (143), R (135), E (138), S (132), S (132). Yes, we have
          // them.
          unsigned char p2[] = {TILE_P, TILE_R,     TILE_E, TILE_S,
                                TILE_S, TILE_SPACE, TILE_S}; // PRESS S...
          // Let's shorten to "PRESS A" or just blink "START"
          // Let's just blink the existing "START" text or create "PRESS A"
          // "A" (134)
          unsigned char pr[] = {TILE_A};
          draw_text_tiles(9, 10, pr, 1);
        } else {
          unsigned char sp[] = {TILE_SPACE};
          draw_text_tiles(9, 10, sp, 1);
        }
        wait_vbl_done();
      }
      waitpadup();
      reset_game();
      current_state = STATE_GAME;
    } else if (current_state == STATE_GAME) {
      timer++;
      if (timer > 45) {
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
      draw_frame(1, 1, 18, 5); // Title box

      unsigned char txt[] = {TILE_L,     TILE_V, TILE_L,
                             TILE_SPACE, TILE_U, TILE_P};
      draw_text_tiles(7, 3, txt, 6);

      // Draw Split Frame
      draw_frame(2, 7, 7, 9);  // Left Box
      draw_frame(11, 7, 7, 9); // Right Box
      // Display Option 1 (Left - A)
      // (Removed unused block)

      // Simpler approach given constraints:
      // Draw "A" on left, "B" on right.
      // Below A: Icon or Text for Option 1
      // Below B: Icon or Text for Option 2

      unsigned char btnA[] = {TILE_A};
      draw_text_tiles(5, 8, btnA, 1);

      unsigned char btnB[] = {TILE_B};
      draw_text_tiles(14, 8, btnB, 1);

      UINT8 selected_opt = 0; // 0=Left, 1=Right

      // Opt 1 (Left)
      if (upgrade_option_1 == UPG_ATTACK_SPEED) {
        unsigned char t[] = {TILE_ICON_DAGGER};
        draw_text_tiles(5, 11, t, 1);
      } else if (upgrade_option_1 == UPG_HEAL) {
        unsigned char t[] = {TILE_HF};
        draw_text_tiles(5, 11, t, 1);
      } else if (upgrade_option_1 == UPG_MOVE_SPEED) {
        unsigned char t[] = {TILE_ICON_BOOT};
        draw_text_tiles(5, 11, t, 1);
      } else if (upgrade_option_1 == UPG_MULTISHOT) {
        unsigned char t[] = {TILE_M};
        draw_text_tiles(5, 11, t, 1);
      } else if (upgrade_option_1 == UPG_MAX_HP) {
        unsigned char t[] = {TILE_HF};
        draw_text_tiles(5, 11, t, 1);
        // Note: H is not defined, using TILE_HF effectively? No TILE_H
        // undefined. Defines: S, T, A, R, G, M, E, O, V, L, U, P, B We have M.
        // We don't have H. Use TILE_HF (Heart) for Max HP too but maybe double?
        // Just use Heart.
      }

      // Opt 2 (Right)
      if (upgrade_option_2 == UPG_ATTACK_SPEED) {
        unsigned char t[] = {TILE_ICON_DAGGER};
        draw_text_tiles(14, 11, t, 1);
      } else if (upgrade_option_2 == UPG_HEAL) {
        unsigned char t[] = {TILE_HF};
        draw_text_tiles(14, 11, t, 1);
      } else if (upgrade_option_2 == UPG_MOVE_SPEED) {
        unsigned char t[] = {TILE_ICON_BOOT};
        draw_text_tiles(14, 11, t, 1);
      } else if (upgrade_option_2 == UPG_MULTISHOT) {
        unsigned char t[] = {TILE_M};
        draw_text_tiles(14, 11, t, 1);
      } else if (upgrade_option_2 == UPG_MAX_HP) {
        unsigned char t[] = {TILE_HF};
        draw_text_tiles(14, 11, t, 1);
      }

      while (1) {
        UINT8 input = joypad();

        // Highlight selection
        unsigned char cursor[] = {TILE_A}; // Arrow
        unsigned char clear[] = {TILE_SPACE};

        if (selected_opt == 0) {
          draw_text_tiles(5, 9, cursor, 1);
          draw_text_tiles(14, 9, clear, 1);
        } else {
          draw_text_tiles(5, 9, clear, 1);
          draw_text_tiles(14, 9, cursor, 1);
        }

        if (input & J_LEFT)
          selected_opt = 0;
        if (input & J_RIGHT)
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
            if (player_speed < 3)
              player_speed++;
          } else if (choice == UPG_MULTISHOT) {
            if (projectiles_count < 3)
              projectiles_count++;
          } else if (choice == UPG_MAX_HP) {
            if (max_hp < 5)
              max_hp++;
            player_hp = max_hp;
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

      // Draw Tombstone (Procedural)
      unsigned char stone[1];
      stone[0] = TILE_STONE;
      // Base
      UINT8 cx, cy;
      for (cx = 7; cx < 13; cx++) {
        for (cy = 10; cy < 16; cy++) {
          set_bkg_tiles(cx, cy, 1, 1, stone);
        }
      }

      unsigned char txt[] = {TILE_G, TILE_A, TILE_M, TILE_E, TILE_SPACE,
                             TILE_O, TILE_V, TILE_E, TILE_R};
      draw_text_tiles(6, 6, txt, 9);

      unsigned char score_txt[] = {TILE_S, TILE_SPACE};
      draw_text_tiles(8, 8, score_txt, 2);
      // Rough score display (just hundreds/tens for now or just generic text)

      // Draw Skull
      unsigned char skull[] = {TILE_ICON_SKULL};
      draw_text_tiles(9, 3, skull, 1);

      UINT8 blink = 0;
      while (!(joypad() & J_A)) {
        blink++;
        if (blink % 60 < 30) {
          unsigned char txt2[] = {TILE_A};
          draw_text_tiles(9, 12, txt2, 1);
        } else {
          unsigned char sp[] = {TILE_SPACE};
          draw_text_tiles(9, 12, sp, 1);
        }
        wait_vbl_done();
      }
      waitpadup();

      clear_screen();
      unsigned char st[] = {TILE_S, TILE_T, TILE_A, TILE_R, TILE_T};
      draw_text_tiles(8, 8, st, 5);
      unsigned char st2[] = {TILE_A};
      draw_text_tiles(9, 10, st2, 1);

      current_state = STATE_START;
    }
  }
}
