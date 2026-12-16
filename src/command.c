// コマンドの解釈と実行
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "command.h"

// strtok で切り出し中の文字列から、整数の引数を n 個読み取る
static Result read_int_args(int *args, int n) {
    for (int i = 0; i < n; i++) {
        const char *s = strtok(NULL, " ");
        if (s == NULL) {
            return ERRLACKARGS;
        }
        char *e;
        const long v = strtol(s, &e, 10);
        if (*e != '\0') {
            return ERRNONINT;
        }
        args[i] = (int)v;
    }
    return DRAWN;
}

// 描画コマンドを1つ実行する (履歴には触らない)
// 描画コマンドを増やすときは、ここに追加する
static Result draw_command(const char *command, Canvas *c) {
    char buf[COMMAND_LEN];
    strncpy(buf, command, COMMAND_LEN - 1);
    buf[COMMAND_LEN - 1] = '\0';

    const char *s = strtok(buf, " ");
    if (s == NULL) {
        return UNKNOWN;
    }

    if (strcmp(s, "line") == 0) {
        int p[4];  // p[0]: x0, p[1]: y0, p[2]: x1, p[3]: y1
        const Result r = read_int_args(p, 4);
        if (r != DRAWN) {
            return r;
        }
        draw_line(c, p[0], p[1], p[2], p[3]);
        return DRAWN;
    }
    if (strcmp(s, "rect") == 0) {
        int p[4];
        const Result r = read_int_args(p, 4);
        if (r != DRAWN) {
            return r;
        }
        draw_rect(c, p[0], p[1], p[2], p[3]);
        return DRAWN;
    }

    if (strcmp(s, "circle") == 0) {
        int p[3];
        const Result r = read_int_args(p, 3);
        if (r != DRAWN) {
            return r;
        }
        draw_circle(c, p[0], p[1], p[2]);
        return DRAWN;
    }
    return UNKNOWN;
}

// キャンバスを白紙に戻し、履歴のコマンドを最初からすべて実行しなおす
static void redraw(const History *his, Canvas *c) {
    reset_canvas(c);
    const size_t n = count_history(his);
    for (size_t i = 0; i < n; i++) {
        draw_command(get_history(his, i), c);
    }
}

// 履歴をファイルに保存する
static void save_history(const char *filename, const History *his) {
    if (filename == NULL) {
        filename = "history.txt";
    }

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        fprintf(stderr, "error: cannot open %s.\n", filename);
        return;
    }

    const size_t n = count_history(his);
    for (size_t i = 0; i < n; i++) {
        fprintf(fp, "%s\n", get_history(his, i));
    }

    fclose(fp);
}

Result interpret_command(const char *command, History *his, Canvas *c) {
    // 末尾の改行を取り除いたコピーを作る
    char line[COMMAND_LEN];
    strncpy(line, command, COMMAND_LEN - 1);
    line[COMMAND_LEN - 1] = '\0';
    line[strcspn(line, "\n")] = '\0';

    // 最初の単語 (コマンド名) を取り出す
    char buf[COMMAND_LEN];
    strcpy(buf, line);
    const char *s = strtok(buf, " ");
    if (s == NULL) {  // 改行だけ入力された場合
        return UNKNOWN;
    }

    if (strcmp(s, "quit") == 0) {
        return EXIT;
    }

    if (strcmp(s, "save") == 0) {
        save_history(strtok(NULL, " "), his);
        return SAVE;
    }

    if (strcmp(s, "undo") == 0) {
        if (count_history(his) == 0) {
            return NOCOMMAND;
        }
        pop_history(his);  // 最新のコマンドを履歴から削除して
        redraw(his, c);    // 残りを最初から描きなおす
        return UNDO;
    }

    // それ以外は描画コマンドとして実行し、成功したら履歴に追加する
    const Result r = draw_command(line, c);
    if (r == DRAWN && !push_history(his, line)) {
        redraw(his, c);  // 履歴に追加できなかったので、描画を取り消す
        return ERRFULL;
    }
    return r;
}

const char *strresult(Result res) {
    switch (res) {
        case EXIT:        return "";
        case DRAWN:       return "drawn";
        case UNDO:        return "undo!";
        case SAVE:        return "history saved";
        case UNKNOWN:     return "error: unknown command";
        case ERRNONINT:   return "error: non-int value is included";
        case ERRLACKARGS: return "error: too few arguments";
        case ERRFULL:     return "error: history is full";
        case NOCOMMAND:   return "error: no command in history";
    }
    return "";
}
