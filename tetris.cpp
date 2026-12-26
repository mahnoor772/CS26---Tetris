// Mahnoor Tariq BSCS26050


#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Picture img; // Draw everything into this Picture and display() will show it in a window.

bool game_over = false;
int colors[8][3] = {
    { 0,0,0 },
    { 160,0,240 },
    { 240,240,0 },
    { 0,240,240 },
    { 0,0,240 },
    { 240,160,0 },
    { 240,0,0 },
    { 0,240,0 }
};

int pieceNum = 0;
int piece_col_on_board = 3;
int piece_row_on_board = 0;

const int cell_size = 30;
const int board_rows = 20;
const int board_cols = 10;

int board[board_rows][board_cols];
int curr_shape[4][4];
int temporary[4][4];
int backup[4][4];

void colour_1px(int x, int y, int r, int g, int b) {
    if (x < img.W && x >= 0 && y >= 0 && y < img.H) {
        if (r >= 0 && r < 256 && g >= 0 && g < 256 && b >= 0 && b < 256) {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
        }
    }
}

void colour_1square(int col, int row, int r, int g, int b) {
    // col is 0 to 9 because each square will be 30x30 px
    // row is 0 to 19
    int px_x = col * cell_size;
    int px_y = row * cell_size;
    int i = px_x + cell_size;
    int j = px_y + cell_size;
    while (px_x < i) {
        while (px_y < j) {
            colour_1px(px_x, px_y, r, g, b);
            px_y++;
        }
        px_x++;
        px_y = row * cell_size;
    }
}

void draw_board() { 
    int x = 0;
    int y = 0;
    while (x < board_rows) {
        while (y < board_cols) {
            if (board[x][y] == 0) {
                colour_1square(y, x, 90, 90, 90);
            }
            else {
                colour_1square(y, x, colors[board[x][y]][0], colors[board[x][y]][1], colors[board[x][y]][2]);
            }
            y++;
        }
        y = 0;
        x++;
    }
}

int pieces[7][4][4] = {
    { { 1,1,1,0 },   // T shape
        { 0,1,0,0 },
        { 0,0,0,0 },
        { 0,0,0,0 }
    },

    { { 1,1,0,0 },   // O shape
        { 1,1,0,0 },
        { 0,0,0,0 },
        { 0,0,0,0 }

    },

    { { 1,0,0,0 },  // I shape
        { 1,0,0,0 },
        { 1,0,0,0 },
        { 1,0,0,0 }
    },

    {   { 0,1,0,0 },  // J shape
        { 0,1,0,0 },
        { 1,1,0,0 },
        { 0,0,0,0 }

    },

    {   { 1,0,0,0 },  // L shape
        { 1,0,0,0 },
        { 1,1,0,0 },
        { 0,0,0,0 }

    },

    { { 1,1,0,0 },    // Z shape
        { 0,1,1,0 },
        { 0,0,0,0 },
        { 0,0,0,0 }
    },

    { { 0,1,1,0 },    // S shape
        { 1,1,0,0 },
        { 0,0,0,0 },
        { 0,0,0,0 }

    }
};


void draw_piece() {
    int board_column, board_row;
    int x = 0;
    int y = 0;
    while (x < 4) {
        while (y < 4) {
            board_column = piece_col_on_board + y;
            board_row = piece_row_on_board + x;
            if (curr_shape[x][y] == 1) {
                colour_1square(board_column, board_row, colors[pieceNum+1][0], colors[pieceNum+1][1], colors[pieceNum+1][2]);

            }
            y++;
        }
        y = 0;
        x++;
    }
}

void copy_curr_piece() {
    int board_column, board_row;
    int x = 0;
    int y = 0;
    while (x < 4) {
        while (y < 4) {
            if (curr_shape[x][y] == 1) {
                board_row = piece_row_on_board + x;
                board_column = piece_col_on_board + y;
                board[board_row][board_column] = pieceNum + 1;
            }
            y++;
        }
        y = 0;
        x++;
    }
}


void reset_piece() {
    piece_row_on_board = 0;
    piece_col_on_board = 3;
    pieceNum = rand() % 7;
    int x = 0;
    int y = 0;
    while (x < 4) {
        while (y < 4) {
            curr_shape[x][y] = pieces[pieceNum][x][y];
            y++;
        }
        y = 0;
        x++;
    }
}

bool collision_check(int row, int col) {
    int x = 0;
    int y = 0;
    
    while (x < 4) {
        
        while (y < 4) {
            if (curr_shape[x][y] == 1) {
                int r = row + x;
                int c = col + y;
                if (r<0 || r>=board_rows) {
                    return false;
                }
                if (c < 0 || c >= board_cols) {
                    return false;
                }

                if (board[r][c] != 0) {
                    return false;
                }
         
            }
            
            y++;
        }
        y = 0;
        x++;
    }
    return true;
    
}

void rotate_piece() {
    int x = 0;
    int y = 0;
    while (x < 4) {
        while (y < 4) {
            backup[x][y] = curr_shape[x][y];  //incase we want to undo the rotation
            y++;
        }
        y = 0;
        x++;
    }
    x = 0;
    y = 0;
    while (x < 4) {
        while (y < 4) {
            temporary[x][y] = curr_shape[3 - y][x];  // rotates the shape 
            y++;
        }
        y = 0;
        x++;
    }

    x = 0;
    y = 0;
    while (x < 4) {
        while (y < 4) {
            curr_shape[x][y] = temporary[x][y];
            y++;
        }
        y = 0;
        x++;

    }
    if (collision_check(piece_row_on_board, piece_col_on_board) == false) { // if the shape doesnt fit
        x = 0;
        y = 0;
        while (x < 4) {
            while (y < 4) {
                curr_shape[x][y] = backup[x][y];
                y++;
            }
            y = 0;
            x++;
        }
    }
}

bool is_row_full(int row) {
    int y = 0;
    while (y < 10) {
        if (board[row][y] == 0) {
            return false;
        }
        y++;
    }
    return true;
}

void remove_row(int row_to_remove) {
    int x = row_to_remove;
    int y = 0;
    while (x > 0) {
        while (y < board_cols) {
            board[x][y] = board[x - 1][y];
            y++;
        }
        y = 0;
        x--;
    }
    board[0][0] = 0;
    board[0][1] = 0;
    board[0][2] = 0;
    board[0][3] = 0;
    board[0][4] = 0;
    board[0][5] = 0;
    board[0][6] = 0;
    board[0][7] = 0;
    board[0][8] = 0;
    board[0][9] = 0;

}


int clear_lines() {

    int x = 19;
    int num_rows_removed = 0;
    while (x >= 0 ) {
        if (is_row_full(x) == true) {
            remove_row(x);
            num_rows_removed++;
        }
        else {
            x--;
        }
    }
    return num_rows_removed;
}

void reset_game() {
    int x = 0;
    int y = 0;
    while (x < board_rows) {
        while (y < board_cols) {
            board[x][y] = 0;
            y++;
        }
        y = 0;
        x++;
    }

    game_over = false;
    reset_piece();

}

int main() {
    img.W = 300;
    img.H = 600;

    cout << "Q: quit\n";
    double fall_delay = 0.5;
    double last_fall_time = 0;
    srand(time(0));
    reset_piece();
    if (collision_check(piece_row_on_board,piece_col_on_board) == false) {
        game_over = true;
    }

    if (is_key_pressed('Q')) {
        close_display();   // display() returns false next time, so the loop ends
    }
    
    if (game_over == false) {
        while (display(img, 60)) {
            
            // Your game goes here.
            double curr_time = get_time();
            bool can_fall;

            double diff = curr_time - last_fall_time;

            
            if (is_key_pressed(262) == true) {//right arrow key
                if (collision_check(piece_row_on_board, piece_col_on_board + 1) == true) {
                    piece_col_on_board++;
                }
            }
            if (is_key_pressed(263) == true) { //left arrow key
                if (collision_check(piece_row_on_board, piece_col_on_board - 1) == true) {
                    piece_col_on_board--;
                }
            }
            if (is_key_pressed(265) == true) {//up arrow key
                rotate_piece();
            }

            if (diff >= fall_delay) {
                can_fall = collision_check(piece_row_on_board + 1, piece_col_on_board);

                if (can_fall == true) {
                    if (is_key_down(264) == true) { //down arrow key
                        fall_delay = 0.1;
                    }
                    if (is_key_down(264) == false) {
                        fall_delay = 0.5;
                    }
                    piece_row_on_board++;
                }
                else {
                    copy_curr_piece();
                    clear_lines();
                    reset_piece();
                    if (collision_check(piece_row_on_board,piece_col_on_board) == false) {
                        game_over = true;
                    }
                }
                last_fall_time = get_time();
            }
            draw_board();
            draw_piece();
        }
    }
    else{
        if (is_key_pressed('R')) {
            reset_game();
            last_fall_time = 0;
        }
        int x = 7;
        int y = 0;
        while (x < 14) {
            while (y < 10) {
                colour_1square(y, x, 86, 3, 6); //dark red
                y++;
            }
            x++;
            y = 0;
        }

    }

    return 0;
}



/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ tetris.cpp helper.cpp -o tetris_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./tetris_app.exe

Build and run on macOS:
g++ -std=c++17 tetris.cpp helper.cpp -o tetris_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
tetris_app

Build and run on Linux:
g++ -std=c++17 -O2 tetris.cpp helper.cpp -o tetris_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./tetris_app
*/
