#include "game.h"
#include "GLCD.h"

typedef struct {
  uint8_t row;
  uint8_t col;
} Dirty_Cell; //new struct for graphics optimization, otherwise is slow 

void draw_tetromino(volatile Falling_Tetromino *ft);
void erase_falling_tetromino(volatile Falling_Tetromino *ft);
void draw_field();
void int_to_string(int num, char* str);
void reset_drawer_list(void);
void add_to_dirty_list(int row, int col);
void refresh_score_values(int current_score, int cleared_lines, int high_score);
void draw_static_interface();
void refresh_field(int field[ROWS][COLUMNS]);
