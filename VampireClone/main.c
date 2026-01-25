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
    // 20-29: Digits (148-157)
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
    0x3C, 0x3C, 0x00, 0x00};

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
#define TILE_0 148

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
UINT8 attack_speed = 30;
UINT16 player_exp = 0;
UINT16 player_exp_needed = 50;

void setup_game_graphics() {
  set_sprite_data(0, 6, GameSprites);
  set_bkg_data(128, 30, GameBkgTiles);
}

void draw_text_tiles(UINT8 x, UINT8 y, unsigned char *tiles, UINT8 len) {
  set_bkg_tiles(x, y, len, 1, tiles);
}

void clear_screen() {
  UINT8 x, y;
  unsigned char row[32];
  for (x = 0; x < 20; x++)
    row[x] = TILE_SPACE;
  for (y = 0; y < 18; y++)
    set_bkg_tiles(0, y, 20, 1, row);
}

void draw_hud() {
  UINT8 i;
  unsigned char row[20];
  for (i = 0; i < 3; i++) {
    if (i < player_hp)
      row[i] = TILE_HF;
    else
      row[i] = TILE_HE;
  }
  set_win_tiles(1, 0, 3, 1, row);

  UINT8 lvl_tens = (player_level / 10) % 10;
  UINT8 lvl_ones = player_level % 10;
  row[0] = TILE_0 + lvl_tens;
  row[1] = TILE_0 + lvl_ones;
  set_win_tiles(15, 0, 2, 1, row);
}

void setup_game_background() {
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

void spawn_enemy() {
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

void update_game() {
  UINT8 i, j;
  UINT8 input = joypad();
  if (input & J_UP)
    player.y--;
  if (input & J_DOWN)
    player.y++;
  if (input & J_LEFT)
    player.x--;
  if (input & J_RIGHT)
    player.x++;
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
      if (projectiles[i].x < 8 || projectiles[i].x > 160 ||
          projectiles[i].y < 16 || projectiles[i].y > 152) {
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
          current_state = STATE_LEVELUP;
        }
      }
    }
  }
}

void shoot() {
  UINT8 i;
  for (i = 0; i < MAX_PROJECTILES; i++) {
    if (!projectiles[i].active) {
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

      if (target_idx == 255)
        return; // No enemies

      projectiles[i].active = 1;
      projectiles[i].x = player.x;
      projectiles[i].y = player.y;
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

      set_sprite_tile(PROJ_SPRITE_START + i, 4);
      move_sprite(PROJ_SPRITE_START + i, player.x, player.y);
      return;
    }
  }
}

void reset_game() {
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
  player_level = 1;
  player_exp = 0;
  attack_speed = 30;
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
      while (!(joypad() & J_START))
        wait_vbl_done();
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
      if (attack_speed > 0 && (timer % attack_speed) == 0)
        shoot();
      wait_vbl_done();
    } else if (current_state == STATE_LEVELUP) {
      wait_vbl_done();
      HIDE_WIN;
      SHOW_BKG;
      HIDE_SPRITES;
      clear_screen();
      // Test with Wall if text fails
      unsigned char txt[] = {TILE_L,     TILE_V, TILE_L,
                             TILE_SPACE, TILE_U, TILE_P};
      draw_text_tiles(7, 6, txt, 6);
      unsigned char txtA[] = {TILE_A};
      draw_text_tiles(6, 10, txtA, 1);
      unsigned char txtB[] = {TILE_B};
      draw_text_tiles(13, 10, txtB, 1);

      while (1) {
        UINT8 input = joypad();
        if (input & J_A) {
          if (attack_speed > 5)
            attack_speed -= 5;
          break;
        }
        if (input & J_B) {
          player_hp = 3;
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
      unsigned char txt[] = {TILE_G, TILE_A, TILE_M, TILE_E, TILE_SPACE,
                             TILE_O, TILE_V, TILE_E, TILE_R};
      draw_text_tiles(6, 8, txt, 9);
      unsigned char txt2[] = {TILE_A};
      draw_text_tiles(9, 12, txt2, 1);

      while (!(joypad() & J_A))
        wait_vbl_done();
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
