#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//====================================================================
// VGA Display Definitions and Functions
//====================================================================

// Screen dimensions
#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 240
#define BOX_SIZE 20  // Size of each cell in the matrix
#define ROWS 12      // Number of rows in the board
#define COLS 12      // Number of columns in the board

// Color definitions in 5-6-5 RGB format
#define BLACK 0x0000  // Black color (empty cell)
#define WHITE 0xFFFF  // White color (grid lines)
#define BROWN 0x8B60  // Brown color (filled cells)
#define level_count 2

// Level Structure
typedef struct {
  int timeLimit;
  int board[ROWS][COLS];
  int startRow, startCol;
} Level;

// Prototype for level_init
void level_init(Level levels[]);

// Memory-mapped base address for the VGA pixel buffer controller
volatile int *pixel_ctrl_ptr = (int *)0xFF203020;
int pixel_buffer_start;  // Stores the address of the current pixel buffer

// Two frame buffers for double buffering (to prevent screen flickering)
short int Buffer1[SCREEN_HEIGHT][512];
short int Buffer2[SCREEN_HEIGHT][512];

// Plot a single pixel at (x, y) with a specified color
void plot_pixel(int x, int y, short int color) {
  volatile short int *pixel_addr =
      (short int *)(pixel_buffer_start + (y << 10) + (x << 1));
  *pixel_addr = color;
}

// Clear the screen by setting every pixel to BLACK
void clear_screen() {
  for (int y = 0; y < SCREEN_HEIGHT; y++) {
    for (int x = 0; x < SCREEN_WIDTH; x++) {
      plot_pixel(x, y, BLACK);
    }
  }
}

// Wait for vertical synchronization (vsync) and swap buffers
void wait_for_vsync() {
  int status;
  *pixel_ctrl_ptr = 1;  // Start the vsync process
  status = *(pixel_ctrl_ptr + 3);
  while ((status & 0x01) != 0) {
    status = *(pixel_ctrl_ptr + 3);
  }
  pixel_buffer_start = *(pixel_ctrl_ptr + 1);
}

// Draw a line using Bresenham's algorithm
void draw_line(int x0, int y0, int x1, int y1, short int line_color) {
  bool is_steep = abs(y1 - y0) > abs(x1 - x0);
  if (is_steep) {
    int temp = x0; x0 = y0; y0 = temp;
    temp = x1; x1 = y1; y1 = temp;
  }
  if (x0 > x1) {
    int temp = x0; x0 = x1; x1 = temp;
    temp = y0; y0 = y1; y1 = temp;
  }
  int deltax = x1 - x0;
  int deltay = abs(y1 - y0);
  int error = -(deltax / 2);
  int y = y0;
  int y_step = (y0 < y1) ? 1 : -1;
  
  for (int x = x0; x <= x1; x++) {
    if (is_steep)
      plot_pixel(y, x, line_color);
    else
      plot_pixel(x, y, line_color);
    error += deltay;
    if (error > 0) {
      y += y_step;
      error -= deltax;
    }
  }
}

//====================================================================
// PS/2 Keybaord Functions
//====================================================================
	
// PS/2 memory mappeed IO location
#define PS2_DATA_REG 0xFF200100
#define PS2_CONTROL_REG 0xFF200104

// PS/2 keyboard scan codes for A and D keys
#define A_KEY_MAKE 0x1C //to move left
#define D_KEY_MAKE 0x23 //to move right

// PS/2 keyboard break code prefix (when relased)
#define BREAK_CODE 0xF0

// pointer to point to PS/2 data register
volatile int *PS2_data = (int *)PS2_DATA_REG;

// check if data can read be read from data register
bool ps2_keyboard_data_available() {
  // Check if the RVALID bit (bit 15) is set to 1
  if (*PS2_data & 0x8000) {
    return true;  // Data is available
  } else {
    return false;  // No data available
  }
}

// Read a byte from the PS2 keyboard
unsigned char ps2_keyboard_read() {
  while (!ps2_keyboard_data_available()) {
    // Wait for data
  }
  return (*PS2_data & 0xFF);  // Return the data byte (bits 0-7)
}


//====================================================================
// Dynamic Board (Matrix) and Global Variables
//====================================================================

int **board;
int boardRows, boardCols;

// Declare ghost variables early so they are visible to all functions.
int ghostRow = 0, ghostCol = 0; // Board coordinates for the ghost.
bool ghostFalling = true;       // Whether the ghost is falling.

// Function to allocate a 2D matrix dynamically
int **allocateBoard(int rows, int cols) {
  int **mat = malloc(rows * sizeof(int *));
  for (int i = 0; i < rows; i++) {
    mat[i] = malloc(cols * sizeof(int));
  }
  return mat;
}

// Function to free the allocated 2D matrix
void freeBoard(int **mat, int rows) {
  for (int i = 0; i < rows; i++) {
    free(mat[i]);
  }
  free(mat);
}

void rotateRight_matrix(void);
void rotateLeft_matrix(void);

//====================================================================
// Drawing the Board Matrix on the VGA Screen
//====================================================================

void draw_board_matrix(void) {
  // Draw filled cells (walls) from the board; ghost is not drawn here.
  for (int i = 0; i < boardRows; i++) {
    for (int j = 0; j < boardCols; j++) {
      int x = j * BOX_SIZE;
      int y = i * BOX_SIZE;
      if (board[i][j] == 1) { // Wall
        for (int dx = 0; dx < BOX_SIZE; dx++) {
          for (int dy = 0; dy < BOX_SIZE; dy++) {
            if ((x + dx) < SCREEN_WIDTH && (y + dy) < SCREEN_HEIGHT)
              plot_pixel(x + dx, y + dy, BROWN);
          }
        }
      }
      // When board[i][j] == 2, the ghost will be drawn separately.
    }
  }
  // Draw grid lines
  for (int j = 0; j <= boardCols; j++) {
    draw_line(j * BOX_SIZE, 0, j * BOX_SIZE, boardRows * BOX_SIZE - 1, WHITE);
  }
  for (int i = 0; i <= boardRows; i++) {
    draw_line(0, i * BOX_SIZE, boardCols * BOX_SIZE - 1, i * BOX_SIZE, WHITE);
  }
}

//====================================================================
// Key Handling and Rotation Functions
//====================================================================

/*
#define KEY_ADDR 0xFF200050
volatile int *key_ptr = (int *)KEY_ADDR;
#define KEY_EDGE_ADDR (KEY_ADDR + 0xC)
volatile int *key_edge_ptr = (int *)KEY_EDGE_ADDR;

void check_keys_and_rotate(void) {
  int edge = *key_edge_ptr;
  if (edge & 0x1) {  // KEY0: rotate right
    rotateRight_matrix();
    ghostFalling = true; // Restart falling after rotation
  }
  if (edge & 0x2) {  // KEY1: rotate left
    rotateLeft_matrix();
    ghostFalling = true; // Restart falling after rotation
  }
  *key_edge_ptr = edge;  // Clear the edge capture register
}
*/

void check_keyboard_and_rotate() {
  //check for key presses if key pressed
  if (ps2_keyboard_data_available()) {
	//store keyboard code
    unsigned char scan_code = ps2_keyboard_read();
    
    // Ignore break codes and only process make codes
    if (scan_code != BREAK_CODE) { //if break code we dont read
      if (scan_code == A_KEY_MAKE) {
        rotateLeft_matrix();
        ghostFalling = true;  // Restart falling after rotation
      } else if (scan_code == D_KEY_MAKE) {
        rotateRight_matrix();
        ghostFalling = true;  // Restart falling after rotation
      }
    } else {
      // Read and discard the next byte (the released key's scan code)
      while (!ps2_keyboard_data_available()) {
        // Wait for the next byte
      }
      scan_code = ps2_keyboard_read();  // Discard the released key code
	  //because don't need the value anymore
    }
  }
}

// Rotate the board clockwise and update ghost position accordingly.
void rotateRight_matrix(void) {
  int originalGhostRow = ghostRow;
  int originalGhostCol = ghostCol;

  int newRows = boardCols;
  int newCols = boardRows;
  int **temp = allocateBoard(newRows, newCols);
  
  for (int i = 0; i < boardRows; i++) {
    for (int j = 0; j < boardCols; j++) {
      temp[j][newCols - 1 - i] = board[i][j];
    }
  }
  freeBoard(board, boardRows);
  board = temp;
  boardRows = newRows;
  boardCols = newCols;
  
  // Update ghost coordinates for clockwise rotation:
  ghostRow = originalGhostCol;
  ghostCol = newCols - 1 - originalGhostRow;
}

// Rotate the board counterclockwise and update ghost position accordingly.
void rotateLeft_matrix(void) {
  int originalGhostRow = ghostRow;
  int originalGhostCol = ghostCol;
  
  int newRows = boardCols;
  int newCols = boardRows;
  int **temp = allocateBoard(newRows, newCols);
  
  for (int i = 0; i < boardRows; i++) {
    for (int j = 0; j < boardCols; j++) {
      temp[newRows - 1 - j][i] = board[i][j];
    }
  }
  freeBoard(board, boardRows);
  board = temp;
  boardRows = newRows;
  boardCols = newCols;
  
  // Update ghost coordinates for counterclockwise rotation:
  ghostRow = newRows - 1 - originalGhostCol;
  ghostCol = originalGhostRow;
}

//====================================================================
// Sprite (Ghost) Data and Falling Logic
//====================================================================

#define GHOST_SIZE 20

// Converted ghost sprite (20x20) in 5-6-5 hex format
static short int clydeGhost[GHOST_SIZE][GHOST_SIZE] = {
  {0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF},
  {0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF},
  {0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF},
  {0x00FF,0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF},
  {0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x00FF},
  {0x00FF,0x0000,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x0000,0x00FF,0x00FF,0x00FF},
  {0x00FF,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF},
  {0x00FF,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF},
  {0x00FF,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x001F,0x001F,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x001F,0x001F,0x00FF,0x00FF,0x00FF},
  {0x0000,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x001F,0x001F,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x001F,0x001F,0x0000,0x0000,0x00FF},
  {0x0000,0x0000,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x0000,0x00FF},
  {0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x00FF},
  {0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x00FF},
  {0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x00FF},
  {0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,0x00FF},
  {0x0000,0x0000,0x0000,0x00FF,0x0000,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x0000,0x0000,0x00FF,0x0000,0x0000,0x0000,0x00FF},
  {0x0000,0x00FF,0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x00FF},
  {0x0000,0x00FF,0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x00FF,0x00FF,0x00FF,0x00FF,0x0000,0x0000,0x00FF},
  {0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF,0x00FF}
};

// Update ghost’s position (fall one cell if possible) and update board accordingly.
void update_ghost() {
  if (ghostFalling) {
    // Check if the ghost can fall one cell.
    if (ghostRow + 1 < boardRows && board[ghostRow + 1][ghostCol] != 1) {
      // Clear the ghost from its current cell.
      board[ghostRow][ghostCol] = 0;
      ghostRow++;
      // Mark the ghost's new position on the board with a 2.
      board[ghostRow][ghostCol] = 2;
    } else {
      ghostFalling = false;
    }
  }
}

// Draw the ghost sprite at its current board cell.
void draw_ghost() {
  int topLeftX = ghostCol * BOX_SIZE;
  int topLeftY = ghostRow * BOX_SIZE;
  for (int r = 0; r < GHOST_SIZE; r++) {
    for (int c = 0; c < GHOST_SIZE; c++) {
      short int color = clydeGhost[r][c];
      // Optionally, skip drawing transparent pixels (e.g. if color==0x00FF).
      plot_pixel(topLeftX + c, topLeftY + r, color);
    }
  }
}

//====================================================================
// Main Function
//====================================================================

int main(void) {
  // Set up double buffering.
  *(pixel_ctrl_ptr + 1) = (int)&Buffer1;
  wait_for_vsync();
  pixel_buffer_start = *(pixel_ctrl_ptr + 1);
  clear_screen();
  *(pixel_ctrl_ptr + 1) = (int)&Buffer2;
  pixel_buffer_start = *(pixel_ctrl_ptr + 1);
  clear_screen();
	
  // Initialize PS2 keyboard
  //ps2_keyboard_init();

  Level levels[level_count];
  level_init(levels);

  // Use level 1 as the starting level.
  int currentLevel = 0;
  boardRows = ROWS;
  boardCols = COLS;
  board = allocateBoard(boardRows, boardCols);

  // Copy level data into the dynamic board.
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      board[i][j] = levels[currentLevel].board[i][j];
    }
  }

  // Place the ghost at a starting position and mark it on the board with a 2.
  ghostRow = 0;
  ghostCol = 0;
  board[ghostRow][ghostCol] = 2;
  ghostFalling = true;

  while (1) {
    clear_screen();
    draw_board_matrix();
    draw_ghost();
    wait_for_vsync();
    //check_keys_and_rotate();
	check_keyboard_and_rotate();
    update_ghost();
  }

  freeBoard(board, boardRows);
  return 0;
}

//====================================================================
// Level Initialization Function
//====================================================================

void level_init(Level levels[]) {
  // Initialize level 1.
  levels[0].timeLimit = 60;
  int level1_board[ROWS][COLS] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 0},
    {0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0},
    {0, 1, 0, 1, 1, 1, 0, 1, 1, 0, 1, 1},
    {0, 1, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0},
    {0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 0},
    {0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0},
    {0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1},
    {0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0},
    {0, 1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1},
    {0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
  };
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      levels[0].board[i][j] = level1_board[i][j];
    }
  }
  levels[0].startRow = 1;
  levels[0].startCol = 1;

  // Initialize level 2.
  levels[1].timeLimit = 45;
  int level2_board[ROWS][COLS] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0},
    {1, 0, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1},
    {1, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0},
    {1, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
  };
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      levels[1].board[i][j] = level2_board[i][j];
    }
  }
  levels[1].startRow = 1;
  levels[1].startCol = 1;
}	