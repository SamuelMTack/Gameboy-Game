#include <gb/gb.h>
#include <stdio.h>

// Graphics data for the Apple (Tile 0)
const unsigned char apple_tiles[] = {
    0x3C,0x3C,0x7E,0x7E,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0x7E,0x7E,0x3C,0x3C,0x18,0x18
};

// Graphics data for the Basket/Player (Tile 1)
const unsigned char basket_tiles[] = {
    0xFF,0xFF,0x81,0xFD,0x81,0xFD,0x81,0xFD,
    0x81,0xFD,0x81,0xFD,0xFF,0xFF,0x7E,0x7E
};

// State variables
UINT8 player_x = 80; // Starting X coordinate of basket
UINT8 player_y = 135; // Fixed Y coordinate of basket
UINT8 apple_x = 40;  // Initial Apple X
UINT8 apple_y = 0;   // Initial Apple Y
UINT8 score = 0;
UINT8 apple_speed = 2; // Speed the apple drops

// Random seed (simple pseudo-random function based on counter)
UINT16 rand_seed = 0;

UINT8 get_random_x() {
    // Generate a pseudo-random number between roughly 8 and 152 (visible screen width roughly)
    rand_seed += 13;
    return 8 + (rand_seed % 144);
}

void reset_apple() {
    apple_y = 0;
    apple_x = get_random_x();
}

void main() {
    // Initialization
    SPRITES_8x8;
    
    // Load the graphic data into VRAM
    set_sprite_data(0, 1, apple_tiles);
    set_sprite_data(1, 1, basket_tiles);
    
    // Set up the Apple Sprite (Sprite index 0, uses tile 0)
    set_sprite_tile(0, 0);
    move_sprite(0, apple_x, apple_y);
    
    // Set up the Player Sprite (Sprite index 1, uses tile 1)
    set_sprite_tile(1, 1);
    move_sprite(1, player_x, player_y);
    
    // Show everything
    SHOW_SPRITES;
    DISPLAY_ON;
    
    // Main Game Loop
    while(1) {
        // Read joypad input
        UINT8 joypad_state = joypad();
        rand_seed++; // Keep ticking seed for randomness
        
        // Handle input - move player left or right
        if (joypad_state & J_LEFT) {
            player_x -= 3;
            // Bound movement to left edge
            if (player_x < 8) player_x = 8;
        }
        if (joypad_state & J_RIGHT) {
            player_x += 3;
            // Bound movement to right edge (approx 160 pixels wide)
            if (player_x > 160) player_x = 160;
        }
        
        // Update the player sprite's position
        move_sprite(1, player_x, player_y);
        
        // Drop the apple
        apple_y += apple_speed;
        
        // Check for collision or missed apple
        // If the apple passes the bottom of the screen (around Y=144)
        if (apple_y > 144) {
            reset_apple();
        }
        
        // Simple bounding box collision detection
        // Distance between centers
        if ((apple_y >= player_y - 4) && (apple_y <= player_y + 4) &&
            (apple_x >= player_x - 6) && (apple_x <= player_x + 6)) {
            // Collision occurred - Apple Caught!
            score++;
            // Make the game progressively harder?
            if (score % 5 == 0 && apple_speed < 5) {
                // Every 5 apples, drop slightly faster!
                // Though, standard Gameboy frame rates make high speeds very difficult
                // apple_speed++; 
            }
            // Add a little effect (move player left briefly as if jarring hit? or just reset)
            reset_apple();
        }
        
        // Update apple sprite position
        move_sprite(0, apple_x, apple_y);
        
        // Wait for V-Blank to ensure smooth graphics updates (approx 60fps)
        wait_vbl_done();
    }
}
