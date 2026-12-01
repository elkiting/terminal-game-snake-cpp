#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string>
#include <fstream> 
#include "menu.h"
using namespace std;

#define MAX_LEN 200
#define HIGHSCORE_FILE "highscore.txt"
#define LEBAR 40
#define TINGGI 20

char arenaMap[TINGGI][LEBAR];
int kecepatanDelay = 130000;
bool portalAktif = false;

int loadHighScore() {
    ifstream file(HIGHSCORE_FILE);
    int score = 0;
    if (file.is_open()) {
        file >> score;
        file.close();
    }
    return score;
}

void saveHighScore(int score) {
    ofstream file(HIGHSCORE_FILE);
    if (file.is_open()) {
        file << score;
        file.close();
    }
}

void muatPetaLevel(int lvl) {
    string layout[TINGGI];

    if (lvl == 1) {
        kecepatanDelay = 130000;
        portalAktif = false;
        layout[0] = "#======================================#";
        for (int i = 1; i < TINGGI - 1; i++) {
            layout[i] = "|                                      |";
        }
        layout[19] = "#======================================#";
    } else if (lvl == 2) {
        kecepatanDelay = 100000;
        portalAktif = false;
        layout[0]  = "#======================================#";
        layout[1]  = "|                                      |";
        layout[2]  = "|                                      |";
        layout[3]  = "|                                      |";
        layout[4]  = "|                                      |";
        layout[5]  = "|       ########################       |";
        layout[6]  = "|                                      |";
        layout[7]  = "|                                      |";
        layout[8]  = "|                                      |";
        layout[9]  = "|                                      |";
        layout[10] = "|                                      |";
        layout[11] = "|                                      |";
        layout[12] = "|                                      |";
        layout[13] = "|                                      |";
        layout[14] = "|       ########################       |";
        layout[15] = "|                                      |";
        layout[16] = "|                                      |";
        layout[17] = "|                                      |";
        layout[18] = "|                                      |";
        layout[19] = "#======================================#";
    } else {
        kecepatanDelay = 75000;
        portalAktif = true;
        layout[0]  = "#======================================#";
        layout[1]  = "|                                      |";
        layout[2]  = "|                                      |";
        layout[3]  = "|                                      |";
        layout[4]  = "|    ##########          ##########    |";
        layout[5]  = "|    #                            #    |";
        layout[6]  = "|    #                            #    |";
        layout[7]  = "|    #                            #    |";
        layout[8]  = "|                                      |";
        layout[9]  = "|                                      |";
        layout[10] = "|                                      |";
        layout[11] = "|                                      |";
        layout[12] = "|    #                            #    |";
        layout[13] = "|    #                            #    |";
        layout[14] = "|    #                            #    |";
        layout[15] = "|    ##########          ##########    |";
        layout[16] = "|                                      |";
        layout[17] = "|                                      |";
        layout[18] = "|                                      |";
        layout[19] = "#======================================#";
    }

    for (int y = 0; y < TINGGI; y++) {
        for (int x = 0; x < LEBAR; x++) {
            arenaMap[y][x] = layout[y][x];
        }
    }

    if (portalAktif) {
        arenaMap[10][2] = 'P';
        arenaMap[10][37] = 'P';
    }
}

int playGame(Difficulty difficulty) {
    int lvl = 1;
    if (difficulty == Difficulty::Normal) lvl = 2;
    else if (difficulty == Difficulty::Hard) lvl = 3;
    muatPetaLevel(lvl);

    int w = LEBAR, h = TINGGI;
    int x = 20, y = 10;

    int ularX[MAX_LEN];
    int ularY[MAX_LEN];
    int panjangUlar = 1;
    ularX[0] = x;
    ularY[0] = y;

    int arah = 0;
    int skor = 0;
    bool gameOver = false;
    int tick = 0;

    int delay = kecepatanDelay;

    int makanX, makanY;
    do {
        makanX = rand() % (w - 2) + 1;
        makanY = rand() % (h - 2) + 1;
    } while (arenaMap[makanY][makanX] != ' ');

    nodelay(stdscr, TRUE);

    while (!gameOver) {
        int ch = getch();
        if (ch == 'q' || ch == 'Q') break;

        if (ch == KEY_UP && arah != 2) arah = 1;
        if (ch == KEY_DOWN && arah != 1) arah = 2;
        if (ch == KEY_LEFT && arah != 4) arah = 3;
        if (ch == KEY_RIGHT && arah != 3) arah = 4;

        bool bolehJalan = (arah == 3 || arah == 4) || ((arah == 1 || arah == 2) && (tick % 2 == 0));

        if (arah != 0 && bolehJalan) {
            int nextX = x;
            int nextY = y;
            if (arah == 1) nextY--;
            if (arah == 2) nextY++;
            if (arah == 3) nextX--;
            if (arah == 4) nextX++;

            if (nextX <= 0 || nextX >= w - 1 || nextY <= 0 || nextY >= h - 1 ||
                arenaMap[nextY][nextX] == '#') {
                gameOver = true;
            }
            // portal
            if (!gameOver && portalAktif && arenaMap[nextY][nextX] == 'P') {
                if (nextX == 2 && nextY == 10) nextX = 37;
                else if (nextX == 37 && nextY == 10) nextX = 2;
            }

            if (!gameOver) {
                for (int i = 0; i < panjangUlar; i++) {
                    if (ularX[i] == nextX && ularY[i] == nextY) {
                        gameOver = true;
                        break;
                    }
                }
            }
            if (gameOver) break;

            for (int i = panjangUlar - 1; i > 0; i--) {
                ularX[i] = ularX[i - 1];
                ularY[i] = ularY[i - 1];
            }
            x = nextX;
            y = nextY;
            ularX[0] = x;
            ularY[0] = y;

            if (x == makanX && y == makanY) {
                skor += 10;
                if (panjangUlar < MAX_LEN) {
                    panjangUlar++;
                }

                bool posisiValid;
                do {
                    makanX = rand() % (w - 2) + 1;
                    makanY = rand() % (h - 2) + 1;
                    posisiValid = (arenaMap[makanY][makanX] == ' ');

                    for (int i = 0; i < panjangUlar; i++) {
                        if (ularX[i] == makanX && ularY[i] == makanY) {
                            posisiValid = false;
                            break;
                        }
                    }
                } while (!posisiValid);
            }
        }
        clear();

        // Hitung ukuran terminal & titik awal (offset) agar tampilan berada di tengah
        int termH, termW;
        getmaxyx(stdscr, termH, termW);
        int startX = (termW - w) / 2;
        int startY = (termH - (h + 2)) / 2;
        if (startX < 0) startX = 0;
        if (startY < 0) startY = 0;

        for (int row = 0; row < h; row++) {
            for (int col = 0; col < w; col++) {
                if (arenaMap[row][col] != ' ') {
                    mvaddch(startY + row, startX + col, arenaMap[row][col]);
                }
            }
        }
        mvprintw(startY + makanY, startX + makanX, "X");
        mvprintw(startY + ularY[0], startX + ularX[0], "O");
        for (int i = 1; i < panjangUlar; i++) {
            mvprintw(startY + ularY[i], startX + ularX[i], "o");
        }

        mvprintw(startY + h + 1, startX, "Skor: %d  |  Level: %s  |  'Q' keluar", skor, difficultyName(difficulty));
        refresh();

        tick++;
        usleep(delay);
    }

    nodelay(stdscr, FALSE);
    clear();

    // Pusatkan tampilan Game Over berdasarkan ukuran layar terminal
    int termH, termW;
    getmaxyx(stdscr, termH, termW);
    mvprintw(termH / 2 - 1, (termW - 10) / 2, "GAME OVER!");
    mvprintw(termH / 2,     (termW - 15) / 2, "Skor Akhir: %d", skor);
    mvprintw(termH / 2 + 2, (termW - 24) / 2, "Tekan tombol apa saja...");
    refresh();
    getch();

    return skor;
}

int main() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(FALSE);
    srand(time(NULL));

    int highScore = loadHighScore();
    bool running = true;

    while (running) {
        nodelay(stdscr, FALSE);
        MenuAction action = showMainMenu(highScore);

        if (action == MenuAction::Start) {
            Difficulty level = chooseDifficulty();
            if (level != Difficulty::Back) {
                int lastScore = playGame(level);
                if (lastScore > highScore) {
                    highScore = lastScore;
                    saveHighScore(highScore);
                }
            }
        } else if (action == MenuAction::HighScore) {
            showHighScore(highScore);
        } else if (action == MenuAction::Quit) {
            running = false;
        }
    }

    endwin();
    return 0;
}