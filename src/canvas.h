#pragma once

// キャンバス: width × height の文字の2次元配列
typedef struct {
    int width;
    int height;
    char **canvas;
    char pen;  // 描画に使う文字
} Canvas;

// Canvas を扱う関数
Canvas *init_canvas(int width, int height, char pen);
void reset_canvas(Canvas *c);
void print_canvas(const Canvas *c);
void free_canvas(Canvas *c);
void draw_line(Canvas *c, int x0, int y0, int x1, int y1);
void draw_rect(Canvas *c, int x0, int y0, int x1, int y1);
void draw_circle(Canvas *c, int x0, int y0, int r);

// 画面を制御する関数
void rewind_screen(int line);  // カーソルを line 行だけ上に戻す
void clear_line(void);         // カーソルのある行を消す
void clear_screen(void);       // 画面全体を消す
