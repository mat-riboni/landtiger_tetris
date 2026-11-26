#ifndef GAME_H       
#define GAME_H
#include "tetromino.h"
#include "GLCD.h"
#include <stdlib.h>
#include "timer.h"

#define BASE_BLOCK_DIM  15
#define ROWS 20
#define COLUMNS 10
#define PADDING_X 10
#define PADDING_Y 10
#define FIELD_WIDTH (COLUMNS*BASE_BLOCK_DIM)
#define FIELD_HEIGHT (ROWS*BASE_BLOCK_DIM)
#define SCORE_POS_X (PADDING_X + FIELD_WIDTH + PADDING_X)
#define SCORE_POS_Y 40
#define STARTING_X (PADDING_X + (4 * BASE_BLOCK_DIM)) 
#define STARTING_Y PADDING_Y
#define X_FIELD_START (PADDING_X - 1)
#define X_FIELD_END (PADDING_X + FIELD_WIDTH + 1)
#define Y_FIELD_START (PADDING_Y - 1)
#define Y_FIELD_END (PADDING_Y + FIELD_HEIGHT + 1)
#define CLEAR_HALF_POWERUP 1
#define SLOW_DOWN_POWERUP 2

typedef struct {
	int x_pos;
	int	y_pos;
	int rot;
	const Tetromino* t;
} Falling_Tetromino;

extern volatile int flag_key_up;
extern volatile int flag_key_right;
extern volatile int flag_key_left;
extern volatile int flag_key_down; 
extern volatile int flag_key_hard_drop; 
extern volatile int flag_timer_step;
extern volatile int flag_key_pause;
extern volatile int soft_dropping;




void init_game();
int check_collision(int next_x, int next_y, int next_rot);
void game_step();
void spawn_tetromino();
void rotate_tetromino();
void move_right();
void move_left();
void step_down();
void reset_field();
void set_cell(int row, int col, int color);
void pose_tetromino();
void hard_drop();
int check_game_over();
void check_delete_lines();
void handle_game_over();
void slow_down_powerup();
void clear_half_powerup();
void spawn_powerup();
void give_malus();

#endif