#include "drawer.h"

static Dirty_Cell dirty_list[ROWS * COLUMNS];  //cells to redrw
static int dirty_count = 0;
static int displayed_score = -1;
static int displayed_high_score = -1;
static int displayed_lines = -1;

void add_to_dirty_list(int row, int col) {
  if (dirty_count<(ROWS * COLUMNS)) {
    dirty_list[dirty_count].row = row;
    dirty_list[dirty_count].col = col;
    dirty_count++;
  }
}

void refresh_field(int field[ROWS][COLUMNS]) {
  int i;
  for (i = 0; i<dirty_count; i++) {
    int r = dirty_list[i].row;
    int c = dirty_list[i].col;
    int pixel_x = PADDING_X + (c * BASE_BLOCK_DIM);
    int pixel_y = PADDING_Y + (r * BASE_BLOCK_DIM);
		int color;
    if (field[r][c] == CLEAR_HALF_POWERUP) {
      LCD_DrawSquare(pixel_x, pixel_y, BASE_BLOCK_DIM, White);
			GUI_Text(pixel_x, pixel_y, (uint8_t *)"CH", Green, White);
		
    } else if (field[r][c] == SLOW_DOWN_POWERUP) {
      LCD_DrawSquare(pixel_x, pixel_y, BASE_BLOCK_DIM, White);
			GUI_Text(pixel_x, pixel_y, (uint8_t *)"SD", Blue, White);
    } else if (field[r][c] != 0) {
      LCD_DrawSquare(pixel_x, pixel_y, BASE_BLOCK_DIM, field[r][c]);
    } else {
			int pixel_y_bottom = pixel_y + BASE_BLOCK_DIM - 1;
      int pixel_x_end = pixel_x + BASE_BLOCK_DIM - 1;
      LCD_DrawSquare(pixel_x, pixel_y, BASE_BLOCK_DIM, Black);
    }
  }
    
  dirty_count = 0;
}

void reset_drawer_list(void) {
  dirty_count = 0;
}



void draw_tetromino(volatile Falling_Tetromino *ft){
  int i;
	int	j;
  for(i=0; i<4; i++){
    for(j=0; j<4; j++){
      if(ft->t->shape[ft->rot][i][j] == 1){
        LCD_DrawSquare(ft->x_pos + (j*BASE_BLOCK_DIM), ft->y_pos + (i*BASE_BLOCK_DIM), BASE_BLOCK_DIM, ft->t->color);
      }
    }
  }
}

void erase_falling_tetromino(volatile Falling_Tetromino *ft){
  int i;
	int j;
  for(i = 0; i<4; i++){
    for(j = 0;j<4; j++){
      if(ft->t->shape[ft->rot][i][j] == 1){
        LCD_DrawSquare(ft->x_pos + (j*BASE_BLOCK_DIM),ft->y_pos + (i*BASE_BLOCK_DIM), BASE_BLOCK_DIM, Black);
      }
   }
  }
}

void draw_field(){ //only the borders
  LCD_DrawLine(PADDING_X - 1, PADDING_Y - 1, PADDING_X + FIELD_WIDTH + 1, PADDING_Y - 1, White);
  LCD_DrawLine(PADDING_X + FIELD_WIDTH + 1, PADDING_Y - 1, PADDING_X + FIELD_WIDTH + 1, PADDING_Y + FIELD_HEIGHT + 1, White);
  LCD_DrawLine(PADDING_X + FIELD_WIDTH + 1, PADDING_Y + FIELD_HEIGHT + 1, PADDING_X - 1, PADDING_Y + FIELD_HEIGHT + 1, White);
  LCD_DrawLine(PADDING_X - 1, PADDING_Y + FIELD_HEIGHT + 1, PADDING_X - 1, PADDING_Y - 1, White);
}



void draw_static_interface() {
  GUI_Text(SCORE_POS_X, SCORE_POS_Y + 0, (uint8_t *)"TOP", Red, Black);   
  GUI_Text(SCORE_POS_X, SCORE_POS_Y + 60, (uint8_t *)"SCORE", Red, Black);  
  GUI_Text(SCORE_POS_X, SCORE_POS_Y + 120, (uint8_t *)"LINES", Red, Black);
    
  displayed_score = -1;
  displayed_high_score = -1;
  displayed_lines = -1;
}

void refresh_score_values(int current_score, int cleared_lines, int high_score) {
  char str_buff[12];
  if (high_score != displayed_high_score) {
    int_to_string(high_score, str_buff);
    GUI_Text(SCORE_POS_X, SCORE_POS_Y + 20, (uint8_t *)"        ", Black, Black); 
    GUI_Text(SCORE_POS_X, SCORE_POS_Y + 20, (uint8_t *)str_buff, Yellow, Black); 
    displayed_high_score = high_score;
  }
  if (current_score != displayed_score) {
    int_to_string(current_score, str_buff);
    GUI_Text(SCORE_POS_X, SCORE_POS_Y + 80, (uint8_t *)"        ", Black, Black); 
    GUI_Text(SCORE_POS_X, SCORE_POS_Y + 80, (uint8_t *)str_buff, White, Black);
    displayed_score = current_score;
	}
  if (cleared_lines != displayed_lines) {
    int_to_string(cleared_lines, str_buff);
    GUI_Text(SCORE_POS_X, SCORE_POS_Y + 140, (uint8_t *)"        ", Black, Black);
    GUI_Text(SCORE_POS_X, SCORE_POS_Y + 140, (uint8_t *)str_buff, White, Black);
    displayed_lines = cleared_lines;
  }
}


void int_to_string(int num, char* str) { //import the library maybe?
  int i = 0;
  int j = 0;
  char temp[12];
  if (num == 0) {
    str[0] = '0';
    str[1] = '\0'; 
    return;
  }
  while (num > 0) {
   temp[i++] = (num % 10) + '0'; 
   num /= 10;
  }
  while (i > 0) {
   str[j++] = temp[--i];
  }
  str[j] = '\0'; 
}