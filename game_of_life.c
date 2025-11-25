#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define GRID_WIDTH 80
#define GRID_HEIGHT 80
#define GENERATIONS 100
#define DELAY_MS 250000  // 0.25 seconds in microseconds
#define MIN_ALIVE 3000
#define MAX_ALIVE 4000

// Current and next generation grids
int grid[GRID_HEIGHT][GRID_WIDTH];
int next_grid[GRID_HEIGHT][GRID_WIDTH];

// Initialize grid with random alive cells
void initialize_grid(void) {
    // Clear grid
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            grid[y][x] = 0;
        }
    }
    
    // Random number of alive cells
    int alive_count = MIN_ALIVE + rand() % (MAX_ALIVE - MIN_ALIVE + 1);
    
    // Place random alive cells
    for (int i = 0; i < alive_count; i++) {
        int x = rand() % GRID_WIDTH;
        int y = rand() % GRID_HEIGHT;
        grid[y][x] = 1;
    }
}

// Count neighbors around a cell
int count_neighbors(int y, int x) {
    int count = 0;
    
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dy == 0 && dx == 0) continue;  // Skip center cell
            
            int ny = (y + dy + GRID_HEIGHT) % GRID_HEIGHT;
            int nx = (x + dx + GRID_WIDTH) % GRID_WIDTH;
            
            count += grid[ny][nx];
        }
    }
    
    return count;
}

// Compute next generation based on Conway's rules
void update_generation(void) {
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            int neighbors = count_neighbors(y, x);
            int alive = grid[y][x];
            
            // Apply Conway's rules
            if (alive && (neighbors == 2 || neighbors == 3)) {
                next_grid[y][x] = 1;  // Stays alive
            } else if (!alive && neighbors == 3) {
                next_grid[y][x] = 1;  // Becomes alive
            } else {
                next_grid[y][x] = 0;  // Dies or stays dead
            }
        }
    }
    
    // Copy next generation to current
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            grid[y][x] = next_grid[y][x];
        }
    }
}

// Display grid on screen
void display_grid(int generation) {
    // Clear screen
    printf("\033[2J\033[H");
    
    printf("Conway's Game of Life - Generation %d\n\n", generation);
    
    // Display top border
    for (int x = 0; x < GRID_WIDTH; x++) {
        printf("--");
    }
    printf("\n");
    
    // Display grid
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            printf("%c ", grid[y][x] ? '0' : '.');
        }
        printf("\n");
    }
    
    // Display bottom border
    for (int x = 0; x < GRID_WIDTH; x++) {
        printf("--");
    }
    printf("\n");
}

int main(void) {
    srand(time(NULL));
    
    initialize_grid();
    
    for (int gen = 0; gen < GENERATIONS; gen++) {
        display_grid(gen);
        update_generation();
        usleep(DELAY_MS);
    }
    
    return 0;
}
