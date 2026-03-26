#include <stdint.h>
#include <stdbool.h>

#define FPGA_PIXEL_BASE    0xC8000000  
#define ADC_BASE           0xFF204000  
#define HEX3_HEX0_BASE     0xFF200020  
#define SW_BASE            0xFF200040  

// VGA Colors (16-bit RGB565)
#define WHITE 0xFFFF
#define BLACK 0x0000
#define BLUE  0x001F
#define RED   0xF800

#define SCREEN_W 320
#define SCREEN_H 240
#define PADDLE_H 30      // Scaled down for smaller screen
#define PADDLE_W 4       // Scaled down
#define BALL_SIZE 3      // Scaled down
#define PADDLE_OFFSET 10 // Pixels from the edge

int pos[2] = {160, 120};   // Ball starts dead center (320/2, 240/2)
int move[2] = {2, 2};      
int plyA = 0;              
int plyB = 0;              
int scoreA = 0;
int scoreB = 0;

const uint8_t hex_lookup[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x67};

void draw_pixel(int x, int y, short color) {
    if (x >= 0 && x < SCREEN_W && y >= 0 && y < SCREEN_H) {
        volatile short *pixel_ptr = (volatile short *)(FPGA_PIXEL_BASE + (y << 10) + (x << 1));
        *pixel_ptr = color;
    }
}

void draw_rect(int x, int y, int w, int h, short color) {
    int i, j;
    for (i = 0; i < w; i++) {
        for (j = 0; j < h; j++) {
            draw_pixel(x + i, y + j, color);
        }
    }
}

void clear_screen() {
    int x, y;
    for (y = 0; y < SCREEN_H; y++) {
        for (x = 0; x < SCREEN_W; x++) {
            draw_pixel(x, y, BLACK);
        }
    }
}

unsigned int read_adc(int channel) {
    volatile unsigned int *adc_ptr = (volatile unsigned int *)ADC_BASE;
    adc_ptr[1] = 1; 
    return adc_ptr[channel] & 0xFFF; 
}

void update_score_display() {
    volatile int *hex_ptr = (volatile int *)HEX3_HEX0_BASE;
    int display_val = (hex_lookup[scoreA % 10] << 24) | hex_lookup[scoreB % 10];
    *hex_ptr = display_val;
}

void delay(int count) {
    volatile int i;
    for (i = 0; i < count; i++);
}

// Game Logic Functions
void roundOver() {
    // Erase the ball's last position so it doesn't leave a ghost image
    draw_rect(pos[0], pos[1], BALL_SIZE, BALL_SIZE, BLACK);

    pos[0] = 160; // Reset to center X
    pos[1] = 120; // Reset to center Y
    move[0] = (move[0] > 0) ? -2 : 2; 
    move[1] = 0;
    
    update_score_display();
    delay(5000000); 
}

void checkCollisions() {
    // Top and Bottom Wall Collisions
    if (pos[1] <= 0 || pos[1] >= (SCREEN_H - BALL_SIZE)) {
        move[1] *= -1; 
    }

    // Left Paddle (Player A)
    if (pos[0] <= (PADDLE_OFFSET + PADDLE_W) && pos[0] >= PADDLE_OFFSET) {
        if (pos[1] + BALL_SIZE >= plyA && pos[1] <= plyA + PADDLE_H) {
            move[0] = 2; // Bounce right
            pos[0] = PADDLE_OFFSET + PADDLE_W + 1; 
            
            // Adjusted bounce multiplier for 240p screen
            int hitPoint = (pos[1] + (BALL_SIZE / 2)) - (plyA + (PADDLE_H / 2));
            move[1] = (hitPoint * 3) / (PADDLE_H / 2);
        }
    } 
    else if (pos[0] < 0) {
        scoreB++;
        roundOver();
    }

    // Right Paddle (Player B)
    if (pos[0] >= (SCREEN_W - PADDLE_OFFSET - PADDLE_W - BALL_SIZE) && pos[0] <= (SCREEN_W - PADDLE_OFFSET)) {
        if (pos[1] + BALL_SIZE >= plyB && pos[1] <= plyB + PADDLE_H) {
            move[0] = -2; // Bounce left
            pos[0] = SCREEN_W - PADDLE_OFFSET - PADDLE_W - BALL_SIZE - 1;
            
            int hitPoint = (pos[1] + (BALL_SIZE / 2)) - (plyB + (PADDLE_H / 2));
            move[1] = (hitPoint * 3) / (PADDLE_H / 2);
        }
    } 
    else if (pos[0] > SCREEN_W) {
        scoreA++;
        roundOver();
    }
}

// Main Loop
int main(void) {
    clear_screen();
    update_score_display();

    while (1) {
        // 1. Erase old positions
        draw_rect(PADDLE_OFFSET, plyA, PADDLE_W, PADDLE_H, BLACK);
        draw_rect(SCREEN_W - PADDLE_OFFSET - PADDLE_W, plyB, PADDLE_W, PADDLE_H, BLACK);
        draw_rect(pos[0], pos[1], BALL_SIZE, BALL_SIZE, BLACK);

        // 2. Read Inputs 
        unsigned int potA_val = read_adc(0);
        unsigned int potB_val = read_adc(1);
        
        plyA = (potA_val * (SCREEN_H - PADDLE_H)) / 4095;
        plyB = (potB_val * (SCREEN_H - PADDLE_H)) / 4095;

        // 3. Update Ball Position
        pos[0] += move[0];
        pos[1] += move[1];

        // 4. Check Collisions
        checkCollisions();

        // 5. Draw new positions
        draw_rect(PADDLE_OFFSET, plyA, PADDLE_W, PADDLE_H, BLUE);
        draw_rect(SCREEN_W - PADDLE_OFFSET - PADDLE_W, plyB, PADDLE_W, PADDLE_H, RED);
        draw_rect(pos[0], pos[1], BALL_SIZE, BALL_SIZE, WHITE);

        // 6. Game Tick Delay
        delay(100000);
    }

    return 0;
}
