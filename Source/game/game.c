#include "LPC17xx.h"
#include "game.h" 

volatile static Falling_Tetromino ft;
int field[ROWS][COLUMNS];

volatile static int game_over = 0;

volatile static int cleared_lines = 0;
volatile static int current_score = 0;
volatile static int high_score = 0;
volatile static int lines_for_powerup = 0;
volatile static int lines_for_malus = 0;

volatile int pose_sound_flag = 0;
volatile int clear_row_sound_flag = 0;
volatile int game_over_sound_flag = 0;

volatile int slow_down_active = 0;
volatile int slow_down_timer = 0;

extern volatile int speed_level;

void init_game(){
  game_over = 0;
	cleared_lines = 0;
	current_score = 0;
  reset_field();
  draw_field();
	reset_music();
	lines_for_malus = 0;
	lines_for_powerup = 0;
	draw_static_interface();
	refresh_score_values(current_score, cleared_lines, high_score);
	
}

void game_step(){
  step_down();
}

void move_right(){
  if(game_over) return;
  int next_x = ft.x_pos + BASE_BLOCK_DIM;
  if(check_collision(next_x, ft.y_pos, ft.rot) == 0){
    erase_falling_tetromino(&ft);
    ft.x_pos = next_x;
    draw_tetromino(&ft);
  }
	
}

void move_left(){
  if(game_over) return;
  int next_x = ft.x_pos - BASE_BLOCK_DIM;
  if(check_collision(next_x, ft.y_pos, ft.rot) == 0){
    erase_falling_tetromino(&ft);
    ft.x_pos = next_x;
    draw_tetromino(&ft);
  }    
}
void rotate_tetromino(){
  if(game_over) return;
  int next_rot = (ft.rot + 1)%4;
  if(check_collision(ft.x_pos, ft.y_pos, next_rot) == 0){
    erase_falling_tetromino(&ft);
    ft.rot = next_rot;
    draw_tetromino(&ft);
  }
}

void hard_drop(){
  if(game_over) return;
  erase_falling_tetromino(&ft);
  int next_y = ft.y_pos + BASE_BLOCK_DIM;
  
  while(check_collision(ft.x_pos, next_y, ft.rot) == 0){
    ft.y_pos = next_y;
    next_y = ft.y_pos + BASE_BLOCK_DIM;
  }
  draw_tetromino(&ft);
  pose_tetromino();
  spawn_tetromino();
}

void step_down(){
  if(game_over) return;
  int next_y = ft.y_pos + BASE_BLOCK_DIM;
  if(check_collision(ft.x_pos, next_y, ft.rot) == 0){
    erase_falling_tetromino(&ft);
    ft.y_pos = next_y;
    draw_tetromino(&ft);
  } else {
    pose_tetromino();
    spawn_tetromino();
  }
}

void pose_tetromino(){
  int i;
	int	j;
  for(i=0; i<4; i++){
    for(j=0; j<4; j++){
      if(ft.t->shape[ft.rot][i][j] == 1){                
        int pixel_x = ft.x_pos + (j*BASE_BLOCK_DIM);
        int pixel_y = ft.y_pos + (i*BASE_BLOCK_DIM);
        int grid_col = (pixel_x - PADDING_X)/BASE_BLOCK_DIM;
        int grid_row = (pixel_y - PADDING_Y)/BASE_BLOCK_DIM;

        if(grid_row >= 0 && grid_row < ROWS && grid_col >= 0 && grid_col < COLUMNS){
          // field[grid_row][grid_col] = ft.t->color; 
          set_cell(grid_row, grid_col, ft.t->color); 
        }
      }
    }
  }
  refresh_field(field); //to show the placed piece
  check_delete_lines();
  current_score += 10;
  refresh_score_values(current_score, cleared_lines, high_score);
	pose_sound_flag = 1;
}

void set_cell(int row, int col, int color) {
  if (field[row][col] != color) { 
    field[row][col] = color;
    add_to_dirty_list(row, col); 
  }
}

void check_delete_lines(){
  int i;
  int	j; 
	int k;
	int powerup_found = 0;

  int lines_deleted_count = 0; 
  for(i=0; i<ROWS; i++){
    int full = 1;
		int current_powerup = 0;
    for(j=0; j<COLUMNS; j++){
      if(field[i][j] == 0){
				full = 0;
        break;
      }
			if(field[i][j] == CLEAR_HALF_POWERUP){
				current_powerup = CLEAR_HALF_POWERUP;
			} else if(field[i][j] == SLOW_DOWN_POWERUP){
				current_powerup = SLOW_DOWN_POWERUP;
			}
    }
    if(full){
      lines_deleted_count++;
			if(current_powerup != 0){
				powerup_found = current_powerup;
			}
        for(k=i; k>0; k--){
          for(j=0; j<COLUMNS; j++){
            set_cell(k, j, field[k-1][j]); 
          }
        }
        for(j=0; j<COLUMNS; j++){
          set_cell(0, j, 0);  
        }
        i--; 
			}
    }

    if(lines_deleted_count>0){
			
      cleared_lines += lines_deleted_count;
      if(lines_deleted_count == 4){
		  	current_score += 600;
			} else {
					current_score += 100*lines_deleted_count;
			}
			lines_for_powerup += lines_deleted_count;
			lines_for_malus += lines_deleted_count;
			if(lines_for_powerup >= 5){
        spawn_powerup();           //now assign a powerup to a random block
        lines_for_powerup -= 5; 
			}	
			
			if (powerup_found == CLEAR_HALF_POWERUP) {
        clear_half_powerup(); 
			} else if (powerup_found == SLOW_DOWN_POWERUP) {
				slow_down_powerup(); 
			}
			
			if(lines_for_malus >= 10){
				give_malus();
				lines_for_malus -= 10;
			}
			
			
			refresh_field(field);
      refresh_score_values(current_score, cleared_lines, high_score);
			clear_row_sound_flag = 1;
    }
}

void slow_down_powerup() {
  slow_down_active = 1;
  slow_down_timer = 150; //15s/0.1 s/tick = 150 ticks
  
}

void clear_half_powerup(){
  int half_rows = ROWS/2; 
  int lines_removed = 0;
	int i;
	int j;
	for(i = half_rows; i < ROWS; i++) { 
    int row_is_empty = 1; 
    for(j = 0; j < COLUMNS; j++) {
      if(field[i][j] != 0) { // here checking if a row is empty for the scorr
        row_is_empty = 0; 
        break; 
      }
    }
    if(row_is_empty == 0) { //there is at least 1 block in the row, then it counts as cleared line
        lines_removed++;
    }
 }
  for(i = half_rows; i < ROWS; i++) { //clean bottom half
    for(j = 0; j < COLUMNS; j++) {
        set_cell(i, j, 0);
    }
  }
  int remaining_lines = half_rows;
    
  while(remaining_lines > 0){
    if(remaining_lines >= 4){
      current_score += 600; 
      remaining_lines -= 4;
    } else {
      current_score += (100 * remaining_lines);
      remaining_lines = 0;
    }
  }
	cleared_lines += lines_removed;
    for(i = half_rows - 1; i >= 0; i--) { //bring everything down
      for(j = 0; j < COLUMNS; j++) {
        set_cell(i + half_rows, j, field[i][j]);
        set_cell(i, j, 0);
    }
  }
  refresh_score_values(current_score, cleared_lines, high_score);
}

void give_malus() {
  int i;
	int j;
  for(j = 0; j < COLUMNS; j++) { //check if there are block on the top
    if (field[0][j] != 0) {  
      handle_game_over();
    return; 
    }
  }
  for(i = 0; i < ROWS - 1; i++) {
    for(j = 0; j < COLUMNS; j++) { //shifting up everithing
      set_cell(i, j, field[i+1][j]);
    }
  }
  int malus_row[COLUMNS] = {0}; 
  int placed_blocks = 0; //decrementing if one is placed
  while(placed_blocks<7) { //zero is counted as 1 block placed
    int random_col = rand()%COLUMNS;        
    if (malus_row[random_col] == 0) {
      malus_row[random_col] = 1;
      placed_blocks++;
    }
  }
  for(j = 0; j < COLUMNS; j++) {
    if (malus_row[j] == 1) {
      set_cell(ROWS - 1, j, Red); 
    } else {
      set_cell(ROWS - 1, j, 0); 
    }
  }
}



int check_collision(int next_x, int next_y, int next_rot){
  int i;
	int j;
  for(i=0; i<4; i++){
    for(j=0; j<4; j++){
      if(ft.t->shape[next_rot][i][j] == 1){
        int left_pixel_x = next_x + (j*BASE_BLOCK_DIM); 
        int right_pixel_x = left_pixel_x+BASE_BLOCK_DIM; 
        int upper_pixel_y = next_y + (i* BASE_BLOCK_DIM);
        int lower_pixel_y = upper_pixel_y+BASE_BLOCK_DIM;   
				
        if(left_pixel_x < X_FIELD_START) return 1;    
        if(right_pixel_x > X_FIELD_END) return 1;   //check if outside the borders  
        if(lower_pixel_y > Y_FIELD_END) return 1;        
				
        int grid_col = (left_pixel_x-PADDING_X)/BASE_BLOCK_DIM;
        int grid_row = (upper_pixel_y-PADDING_Y)/BASE_BLOCK_DIM;
				
        if (grid_row <0 || grid_row >= ROWS || grid_col<0 || grid_col>=COLUMNS) {
          if(grid_row < 0) continue; 
					return 1; 
         }
         if (field[grid_row][grid_col] != 0) return 1; //already a piece there
       }      
    }
  }
 return 0;   
}

void spawn_tetromino(){
  int tetro_index = rand()%7;
  ft.x_pos = STARTING_X;
  ft.y_pos = STARTING_Y;
  ft.rot = 0;
  ft.t = &TETROMINOS[tetro_index];
  draw_tetromino(&ft);
  if(check_collision(ft.x_pos, ft.y_pos, ft.rot) != 0){
    handle_game_over();
  }
}

void reset_field(){
  int i, j;
  for(i=0; i < ROWS; i++){
    for(j=0; j < COLUMNS; j++){
      field[i][j] = 0; 
    }
  }
  reset_drawer_list();
}

void handle_game_over(){
	game_over =1;
	GUI_Text(STARTING_X - 20, STARTING_Y + 50, (uint8_t *)"GAME OVER", Black, Red);
	if(current_score > high_score){
		high_score = current_score;
		refresh_score_values(current_score, cleared_lines, high_score);
	}
	game_over_sound_flag = 1;
}

void spawn_powerup(){
	static struct { //if not static it explodes
		int col;
		int row;
	} full_blocks[ROWS*COLUMNS];
	
	int counter_not_empty = 0;
	int i;
	int j;
	for(i = 0; i < ROWS; i++){
		for(j=0; j < COLUMNS; j++){
			if(field[i][j] != 0 && field[i][j]!= CLEAR_HALF_POWERUP && field[i][j] != SLOW_DOWN_POWERUP){
				full_blocks[counter_not_empty].col = j;
				full_blocks[counter_not_empty].row = i;
				counter_not_empty++;
			}
		
		}
	}
	if (counter_not_empty == 0) {
        return; 
  }
	int powerup_index = rand()%counter_not_empty;
	if(powerup_index%2 == 0){
		set_cell(full_blocks[powerup_index].row, full_blocks[powerup_index].col, CLEAR_HALF_POWERUP);
	} else {
		set_cell(full_blocks[powerup_index].row, full_blocks[powerup_index].col, SLOW_DOWN_POWERUP);
	}

}

int check_game_over(){
	return game_over; //used in RIT
}