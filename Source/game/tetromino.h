#define TETRO_I   0
#define TETRO_J   1
#define TETRO_L   2
#define TETRO_O   3
#define TETRO_S   4
#define TETRO_T   5
#define TETRO_Z   6



typedef struct {
	int shape[4][4][4]; // 1st: rotation 2nd: row 3rd:column 
  int color;       
} Tetromino;

extern const Tetromino TETROMINOS[7];
