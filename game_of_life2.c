#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>

#define HIGHT 25
#define WIDTH 80

int** input();
void output(int** pic);
int decision(int** pic, int itop, int imid, int ibot, int jleft, int jmid, int jright);
void checkneigh(int** now, int*** next);
void free_matrix(int*** matrix);
void delay_ms(int ms) { napms(ms); }

int main() {
    initscr();
    cbreak();
    noecho();
    nodelay(stdscr, TRUE);
    int fail = 0;
    int** now = input();
    if (now == NULL) fail = 1;
    flushinp();
    if (freopen("/dev/tty", "r", stdin) == NULL) {
        fail = 1;
    }
    int** next = malloc(HIGHT * sizeof(int*));
    int* data = malloc(HIGHT * WIDTH * sizeof(int));
    for (int i = 0; i < HIGHT; i++) {
        next[i] = data + i * WIDTH;
    }
    if (!fail) {
        int delay = 100;
        while (1) {
            checkneigh(now, &next);
            output(next);
            printw("DELAY: %d\n", delay);
            refresh();
            int** temp = now;
            now = next;
            next = temp;
            int ch = getch();
            if (ch == 'A' || ch == 'a') {
                if (delay > 10) delay -= 10;
            } else if (ch == 'Z' || ch == 'z') {
                if (delay < 200) delay += 10;
            } else if (ch == ' ') {
                break;
            }
            delay_ms(delay);
        }
    } else {
        printw("n/a");
    }

    free_matrix(&now);
    free_matrix(&next);
    endwin();
    return 0;
}

int** input() {
    int pic[HIGHT][WIDTH];
    int fail = 0;

    for (int i = 0; i < HIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (scanf("%d", &pic[i][j]) != 1) {
                fail = 1;
            }
        }
    }

    int** result = malloc(HIGHT * sizeof(int*));
    int* data = malloc(HIGHT * WIDTH * sizeof(int));

    for (int i = 0; i < HIGHT; i++) {
        result[i] = data + i * WIDTH;
        for (int j = 0; j < WIDTH; j++) {
            result[i][j] = pic[i][j];
        }
    }
    if (fail) {
        result = NULL;
        free(data);
        free(result);
    }
    return result;
}

void free_matrix(int*** matrix) {
    if (matrix == NULL || *matrix == NULL) {
        return;
    }

    free((*matrix)[0]);
    free(*matrix);
    *matrix = NULL;
}

void output(int** pic) {
    clear();
    for (int i = 0; i < HIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (pic[i][j]) {
                printw("%c", 'O');
            } else {
                printw("%c", '.');
            }
        }
        printw("\n");
    }
    printw("\n SPACE - exit; \'A\' - zoom in, \'Z\' - zoom out\n\n");
}

void checkneigh(int** now, int*** next) {
    for (int i = 0; i < HIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int itop, imid, ibot;
            int jleft, jmid, jright;
            if (i == 0) {
                itop = HIGHT - 1;
                ibot = i + 1;
            } else if (i == HIGHT - 1) {
                ibot = 0;
                itop = i - 1;
            } else {
                itop = i - 1;
                ibot = i + 1;
            }
            imid = i;
            if (j == 0) {
                jleft = WIDTH - 1;
                jright = j + 1;
            } else if (j == WIDTH - 1) {
                jright = 0;
                jleft = j - 1;
            } else {
                jright = j + 1;
                jleft = j - 1;
            }
            jmid = j;
            (*next)[i][j] = decision(now, itop, imid, ibot, jleft, jmid, jright);
        }
    }
}

int decision(int** pic, int itop, int imid, int ibot, int jleft, int jmid, int jright) {
    int alive = 0;
    int decision;
    if (pic[itop][jleft] == 1) {
        alive++;
    }
    if (pic[imid][jleft] == 1) {
        alive++;
    }
    if (pic[ibot][jleft] == 1) {
        alive++;
    }
    if (pic[itop][jmid] == 1) {
        alive++;
    }
    if (pic[itop][jright] == 1) {
        alive++;
    }
    if (pic[imid][jright] == 1) {
        alive++;
    }
    if (pic[ibot][jright] == 1) {
        alive++;
    }
    if (pic[ibot][jmid] == 1) {
        alive++;
    }
    if ((alive >= 2 && alive <= 3 && pic[imid][jmid]) || (alive == 3 && !pic[imid][jmid])) {
        decision = 1;
    } else {
        decision = 0;
    }
    return decision;
}