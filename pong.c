#include <math.h>
#include <stdio.h>

void court();
void drawleft();
void drawright();
void clear_screen();

int main () {
    int x, y, racket_length, startPos;
    startPos = 12;
    x = 80;
    y = 25;
    racket_length = 3;
    drawright(startPos,racket_length, y, x);
    court(x, y);
    drawleft(startPos, racket_length, y);
    return 0;
}

void court(int x, int y) {
    printf("\033[H");
    for (int i = 0; i < y; i++) {
        for (int j = 0; j < x; j++) {
            if (j == x - 1) { printf("\n"); continue; }
            
            if (i == 0 || i == y - 1) { printf("-"); continue; }
            
            if ((i != 0 && i != y - 1) && (j == 39 || j == 40)) { printf("|"); } else { printf(" "); }
        }
    }
    
}

void drawleft(int pos, int length, int ycourt) {
    printf("\033[H");
    int count = 0;
    for (int i = 0; i < ycourt; i++) {
        if (i >= pos - (length/2) && i <= pos + (length/2) && count != length) {
            printf("|\n");
            count++;
        } else { printf("\n"); }
    }
}

void drawright(int pos, int length, int ycourt, int xcourt) {
    printf("\033[H");
    int count = 0;
    for (int i = 0; i < ycourt; i++) {
        for (int j = 0; j < xcourt; j++){
            if (j != xcourt - 1) { printf(" "); continue; }
            if (i >= pos - (length/2) && i <= pos + (length/2) && count !=  length) {
                printf("|\n");
                count++;
            } else { printf("\n"); }
        }
    }
}

void clear_screen() {
    printf("\033[2J");   // очистить весь экран
    printf("\033[H");    // переместить курсор в начало (0,0)
    fflush(stdout);
}
