// キャンバスの確保・描画・表示と、画面の制御
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "canvas.h"

Canvas *init_canvas(int width, int height, char pen) {
    Canvas *c = malloc(sizeof(Canvas));
    char **rows = malloc(width * sizeof(char *));
    char *cells = malloc(width * height);
    if (c == NULL || rows == NULL || cells == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    // width * height 文字分をまとめて確保し、canvas[x] が各列の先頭を指すようにする
    memset(cells, ' ', width * height);
    for (int x = 0; x < width; x++) {
        rows[x] = cells + x * height;
    }

    *c = (Canvas){ .width = width, .height = height, .canvas = rows, .pen = pen };
    return c;
}

void reset_canvas(Canvas *c) {
    memset(c->canvas[0], ' ', c->width * c->height);
}

void print_canvas(const Canvas *c) {
    // 上の壁
    printf("+");
    for (int x = 0; x < c->width; x++) printf("-");
    printf("+\n");

    // 左右の壁と内側
    for (int y = 0; y < c->height; y++) {
        printf("|");
        for (int x = 0; x < c->width; x++) {
            putchar(c->canvas[x][y]);
        }
        printf("|\n");
    }

    // 下の壁
    printf("+");
    for (int x = 0; x < c->width; x++) printf("-");
    printf("+\n");
    fflush(stdout);
}

void free_canvas(Canvas *c) {
    free(c->canvas[0]);  // まとめて確保した文字の領域
    free(c->canvas);
    free(c);
}

static int max(int a, int b) {
    return (a > b) ? a : b;
}

// キャンバスの範囲内なら点を打つ
static void draw_point(Canvas *c, int x, int y) {
    if (x >= 0 && x < c->width && y >= 0 && y < c->height) {
        c->canvas[x][y] = c->pen;
    }
}

// 長い方の軸に沿って n 等分し、点を打っていく
void draw_line(Canvas *c, int x0, int y0, int x1, int y1) {
    const int n = max(abs(x1 - x0), abs(y1 - y0));
    draw_point(c, x0, y0);
    for (int i = 1; i <= n; i++) {
        const int x = x0 + i * (x1 - x0) / n;
        const int y = y0 + i * (y1 - y0) / n;
        draw_point(c, x, y);
    }
}
void draw_rect(Canvas *c, int x0, int y0, int x1, int y1) {
    draw_line(c, x0, y0, x1, y0);
    draw_line(c, x1, y0, x1, y1);
    draw_line(c, x1, y1, x0, y1);
    draw_line(c, x0, y1, x0, y0);
}
void draw_circle(Canvas *c, int x0, int y0, int r) {
    if (r < 0) {
        return;
    }
    if (r == 0) {
        draw_point(c, x0, y0);
        return;
    }
    const int min_d2 = r * r - r;
    const int max_d2 = r * r + r;
    for (int x = x0 - r; x <= x0 + r; x++) {
        for (int y = y0 - r; y <= y0 + r; y++) {
            const int dx = x - x0;
            const int dy = y - y0;
            const int d2 = dx * dx + dy * dy;
            if (d2 > min_d2 && d2 <= max_d2) {
                draw_point(c, x, y);
            }
        }
    }
}

// 以下は ANSI エスケープシーケンスによる画面の制御
void rewind_screen(int line) {
    printf("\x1b[%dA", line);
}

void clear_line(void) {
    printf("\x1b[2K");
}

void clear_screen(void) {
    printf("\x1b[2J");
}
