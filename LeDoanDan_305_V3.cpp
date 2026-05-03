#include <graphics.h>
#include <conio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <mmsystem.h>

#define MAX_QUAI 100
#define MAX_DAN 100
#define FACT_LEVY 0.7071f  // 1/sqrt(2)
#define FACT_KOCH 0.8660f  // sqrt(3)/2
#define RADS 0.01745329f   // PI / 180 (chuy?n d? sang radian)

// =====================================================
// THUAT TOAN BRESENHAM VE DUONG THANG
// =====================================================
void veLineBresenham(int x1, int y1, int x2, int y2, int color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    //Xu ly viec tang hay giam toa do
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;
    while (true) {
        putpixel(x1, y1, color);
        if (x1 == x2 && y1 == y2) 
			break;
		//Xu ly viec duong nam ngag hoac duong nam doc	
        int e2 = 2 * err;
        // TH1: Duong co do doc |m| <= 1 (ngang nhieu hon doc)
        if (e2 > -dy) { err -= dy; x1 += sx; }
        // TH2: Duong co do doc |m| > 1 (doc nhieu hon ngang)
        if (e2 < dx)  { err += dx; y1 += sy; }
    }
}
// =====================================================
// THUAT TOAN MIDPOINT VE DUONG TRON
// =====================================================
void veCircleMidpoint(int xc, int yc, int r, int color) {
    if (r <= 0) return;
    int x = 0, y = r;
    int p = 1 - r;
    while (x <= y) {
        // TH1: Su dung tinh chat doi xung 8 diem
        putpixel(xc + x, yc + y, color);
        putpixel(xc - x, yc + y, color);
        putpixel(xc + x, yc - y, color);
        putpixel(xc - x, yc - y, color);
        putpixel(xc + y, yc + x, color);
        putpixel(xc - y, yc + x, color);
        putpixel(xc + y, yc - x, color);
        putpixel(xc - y, yc - x, color);
        x++;
        // TH2: Cap nhat sai so p dua tren vi tri diem tiep theo so voi bien duong tron
        if (p < 0) p += 2 * x + 1;
        else { y--; p += 2 * (x - y) + 1; }
    }
}
// =====================================================
// TO MAU VUNG - FLOOD FILL
// =====================================================
void toMauDaGiac(int x, int y, int oldColor, int newColor) {
    if (oldColor == newColor) return;
    int stackX[50000], stackY[50000];
    int top = 0;
    stackX[top] = x; stackY[top] = y; top++;

    while (top > 0) {
        top--;
        int cx = stackX[top];
        int cy = stackY[top];
        if (cx < 0 || cx >= getmaxx() || cy < 0 || cy >= getmaxy()) continue;
        if (getpixel(cx, cy) != oldColor) continue;
        putpixel(cx, cy, newColor);
        if (top < 49996) {
            stackX[top] = cx + 1; stackY[top] = cy; top++; 
            stackX[top] = cx - 1; stackY[top] = cy; top++;
            stackX[top] = cx; stackY[top] = cy + 1; top++;
            stackX[top] = cx; stackY[top] = cy - 1; top++;
        }
    }
}

// =====================================================
// HAM TRO GIUP: VE HINH CHU NHAT DAC (dung Bresenham)
// To mau bang cach ve nhieu duong ngang lien tiep
// =====================================================
void veBarBresenham(int x1, int y1, int x2, int y2, int color) {
    // Chinh thu tu toa do de tranh ve nguoc
    if (x1 > x2) { int t = x1; x1 = x2; x2 = t; }
    if (y1 > y2) { int t = y1; y1 = y2; y2 = t; }
    for (int yy = y1; yy <= y2; yy++) {
        veLineBresenham(x1, yy, x2, yy, color);  // Ve tung dong ngang
    }
}
//VE HINH CHU NHAT RONG (dung Bresenham)
void veRectBresenham(int x1, int y1, int x2, int y2, int color) {
    veLineBresenham(x1, y1, x2, y1, color);  // Canh tren
    veLineBresenham(x2, y1, x2, y2, color);  // Canh phai
    veLineBresenham(x2, y2, x1, y2, color);  // Canh duoi
    veLineBresenham(x1, y2, x1, y1, color);  // Canh trai
}

// =====================================================
// HAM TRO GIUP: VE ELLIPSE (Midpoint Ellipse Algorithm)
// =====================================================
void veEllipseMidpoint(int xc, int yc, int rx, int ry, int color) {
    if (rx <= 0 || ry <= 0) return;  // TH bien: ban kinh khong hop le
    long rx2 = (long)rx * rx;
    long ry2 = (long)ry * ry;
    long x = 0, y = ry;
    long p1 = ry2 - rx2 * ry + rx2 / 4;
    // Vung 1: Do doc < 1 (goc 0..~45 do), buoc chinh la tang X
    while (2 * ry2 * x < 2 * rx2 * y) {
        // Ve 4 diem doi xung (ellipse chi co 4 phan doi xung, khac tron 8 phan)
        putpixel(xc + x, yc + y, color); putpixel(xc - x, yc + y, color);
        putpixel(xc + x, yc - y, color); putpixel(xc - x, yc - y, color);
        x++;
        // TH: p1 < 0 -> diem E (x+1, y), giu y nguyen
        if (p1 < 0) p1 += 2 * ry2 * x + ry2;
        // TH: p1 >= 0 -> diem SE (x+1, y-1), giam y
        else { y--; p1 += 2 * ry2 * x - 2 * rx2 * y + ry2; }
    }
    // Vung 2: Do doc > 1 (goc ~45..90 do), buoc chinh la giam Y
    long p2v = (long)(ry2) * (x) * (x) + (long)rx2 * (y - 1) * (y - 1) - (long)rx2 * ry2;
    while (y >= 0) {
        putpixel(xc + x, yc + y, color); putpixel(xc - x, yc + y, color);
        putpixel(xc + x, yc - y, color); putpixel(xc - x, yc - y, color);
        y--;
        p2v += rx2 * (1 - 2 * y);
        // TH: p2v >= 0 -> tang them X de bam sat duong cong
        if (p2v >= 0) { x++; p2v += ry2 * (2 * x + 1); }
        // TH: p2v < 0 -> giu X, chi giam Y
    }
}
// HAM TRO GIUP: TO MAU ELLIPSE (vien + dac)
void toMauEllipse(int xc, int yc, int rx, int ry, int fillColor, int borderColor) {
    veEllipseMidpoint(xc, yc, rx, ry, borderColor);   // Ve bien truoc
    // To mau dac: quet tung dong ngang nam trong ellipse
    for (int yy = yc - ry + 1; yy < yc + ry; yy++) {
        int dy = yy - yc;
        int dx = (int)(rx * sqrt(1.0 - (double)dy * dy / ((double)ry * ry)));
        veLineBresenham(xc - dx + 1, yy, xc + dx - 1, yy, fillColor);
    }
}
// =====================================================
// THUAT TOAN VE DUONG CONG FARACTAl
// =====================================================
//Duong cong Dragon

void Dragon(int n, float x1, float y1, float x2, float y2, int centerX) {
    if (n > 0) {
        float xn = (x1 + x2 + y1 - y2) / 2.0f;
        float yn = (y1 + y2 + x2 - x1) / 2.0f;
        Dragon(n-1, x1, y1, xn, yn, centerX);
        Dragon(n-1, x2, y2, xn, yn, centerX);
    } else {
        veLineBresenham((int)x1, (int)y1, (int)x2, (int)y2, YELLOW);
        int x1r = 2*centerX - (int)x1;
        int x2r = 2*centerX - (int)x2;
        veLineBresenham(x1r, (int)y1, x2r, (int)y2, YELLOW);
    }
}
//Duong cong LevyC
void Levy(int n, float x1, float y1, float x2, float y2) {
    if (n > 0) {
        float xn = (x1 + x2 + y2 - y1) / 2.0f;
        float yn = (y1 + y2 + x1 - x2) / 2.0f;
        Levy(n - 1, x1, y1, xn, yn);
        Levy(n - 1, xn, yn, x2, y2);
    } else {
        veLineBresenham((int)x1, (int)y1, (int)x2, (int)y2, YELLOW);
    }
}
//Duong cong Koch
void Koch(int n, float x1, float y1, float x2, float y2) {
    if (n == 0) {
        veLineBresenham(x1, y1, x2, y2, WHITE);
    } else {
        float dx = (x2 - x1) / 3;
        float dy = (y2 - y1) / 3;
        float xA = x1 + dx, yA = y1 + dy;
        float xB = x1 + 2*dx, yB = y1 + 2*dy;
        float angle = 60 * M_PI / 180;
        float xC = xA + dx*cos(angle) - dy*sin(angle);
        float yC = yA + dx*sin(angle) + dy*cos(angle);
        Koch(n-1, x1, y1, xA, yA);
        Koch(n-1, xA, yA, xC, yC);
        Koch(n-1, xC, yC, xB, yB);
        Koch(n-1, xB, yB, x2, y2);
    }
}
// =====================================================
// CAU TRUC DU LIEU
// =====================================================
struct Quai { int x, y; bool song; int loai; };
struct Dan  { float x, y, vx, vy; bool song; };

Quai dsQuai[MAX_QUAI];
Dan  dsDan[MAX_DAN];
int  score = 0;

// =====================================================
// VE CAC DOI TUONG GAME
// =====================================================

// Ve quai hinh tron: dung Midpoint Circle + Flood Fill
void veQuaiTron(int x, int y) {
    veCircleMidpoint(x, y, 15, WHITE);          // Vien ngoai
    toMauDaGiac(x, y, BLACK, LIGHTGRAY);        // To mau than
    veCircleMidpoint(x - 5, y - 5, 2, WHITE);  // Mat trai
    veCircleMidpoint(x + 5, y - 5, 2, WHITE);  // Mat phai
}

// Ve quai Robot: dung Bresenham (duong thang + hinh chu nhat)
void veRobot(int x, int y) {
    veBarBresenham(x - 15, y - 15, x + 15, y + 15, LIGHTGRAY);  // Than
    veBarBresenham(x - 8, y - 8, x - 3, y - 3, RED);            // Mat trai
    veBarBresenham(x + 3, y - 8, x + 8, y - 3, RED);            // Mat phai
    veLineBresenham(x - 5, y + 5, x + 5, y + 5, RED);           // Mieng
}

// Ve vien dan: ket hop Bresenham + Midpoint Circle
void veDanHieuUng(int x, int y) {
    Levy(10, x-5, y, x+5, y);
    toMauEllipse(x, y, 4, 6, YELLOW, YELLOW);
    veCircleMidpoint(x, y, 6, LIGHTBLUE);
}

// Ve tru phong thu: ket hop ca 3 thuat toan
void veTru(int x, int y) {
	Dragon(10, x - 40, y - 10, x - 100, y - 60, x);
    veCircleMidpoint(x, y, 43, LIGHTBLUE);          // Vong khien ngoai
    veCircleMidpoint(x, y, 40, LIGHTBLUE);          // Vong khien trong
    toMauEllipse(x, y, 35, 35, BLUE, BLUE);         // De tru (dung ellipse dac voi rx=ry -> hinh tron dac)
    toMauEllipse(x, y, 25, 25, DARKGRAY, DARKGRAY); // Loi tru
    toMauEllipse(x - 8, y, 4, 7, YELLOW, YELLOW);  // Den ben trai
    toMauEllipse(x + 8, y, 4, 7, YELLOW, YELLOW);  // Den ben phai
    veCircleMidpoint(x, y, 35, BLACK);              // Vien tron ngoai cung
    veBarBresenham(x - 4, y - 45, x + 4, y - 25, DARKGRAY); // Cot tru (TH hinh chu nhat doc)
    veBarBresenham(x - 2, y - 50, x + 2, y - 45, YELLOW);   // Dau cot (TH hinh chu nhat nho)
    setcolor(LIGHTCYAN);
}

// Ve giao dien nguoi choi
void veUI(int hp, int exp) {
    outtextxy(35, 538, "HP:");
    veRectBresenham(70, 535, 170, 550, WHITE);       // Khung thanh HP
    veBarBresenham(73, 538, 73 + hp, 547, RED);      // Muc HP hien tai

    outtextxy(320, 538, "EXP:");
    veRectBresenham(360, 535, 460, 550, WHITE);      // Khung thanh EXP
    veBarBresenham(363, 538, 363 + exp, 547, BLUE);  // Muc EXP hien tai

    setcolor(WHITE);
    outtextxy(190, 10, "Game: Thu Thanh");
    char s[20];
    sprintf(s, "Score: %d", score);
    outtextxy(200, 30, s);

    // Nut Pause
    veRectBresenham(460, 10, 485, 35, LIGHTBLUE);
    veBarBresenham(467, 16, 470, 29, LIGHTBLUE);
    veBarBresenham(475, 16, 478, 29, LIGHTBLUE);
    
    // Vong khien cua tru ban
    veCircleMidpoint(250, 800, 360, CYAN);
}
// =====================================================
// LOGIC GAME
// =====================================================
void taoQuai() {
    for (int i = 0; i < MAX_QUAI; i++) {
        if (!dsQuai[i].song) {
            dsQuai[i].x    = rand() % 450 + 25;
            dsQuai[i].y    = 0;
            dsQuai[i].song = true;
            dsQuai[i].loai = rand() % 2;
            break;
        }
    }
}

void taoDan(int tx, int ty, int mx, int my) {
    float dx   = mx - tx, dy = my - ty;
    float dist = sqrt(dx * dx + dy * dy);
    if (dist == 0) return;
    for (int i = 0; i < MAX_DAN; i++) {
        if (!dsDan[i].song) {
            dsDan[i].x    = tx; dsDan[i].y = ty;
            dsDan[i].vx   = (dx / dist) * 30;
            dsDan[i].vy   = (dy / dist) * 30;
            dsDan[i].song = true;
            break;
        }
    }
}

void xuLyVaCham() {
    for (int i = 0; i < MAX_DAN; i++) {
        if (!dsDan[i].song) continue;
        for (int j = 0; j < MAX_QUAI; j++) {
            if (!dsQuai[j].song) continue;
            float dist = sqrt(pow(dsDan[i].x - dsQuai[j].x, 2) + pow(dsDan[i].y - dsQuai[j].y, 2));
            if (dist < 20) {
                dsDan[i].song  = false;
                dsQuai[j].song = false;
                score += 10;
                PlaySound(TEXT("TiengTieuDiet.wav"), NULL, SND_FILENAME | SND_ASYNC);
            }
        }
    }
}

// =====================================================
// MAIN - DOUBLE BUFFERING chong nhay man hinh
// =====================================================
int main() {
    initwindow(500, 600, "Thu Thanh");
    srand(time(NULL));

    setactivepage(1);
    setvisualpage(0);

    int tgSpawn  = 50;
    int demFrame = 0;
    int activePg = 0;

    while (!kbhit()) {
        // Input chuot
        if (ismouseclick(WM_LBUTTONDOWN)) {
            int mx, my;
            getmouseclick(WM_LBUTTONDOWN, mx, my);
            taoDan(250, 530, mx, my);
            PlaySound(TEXT("TiengBan.wav"), NULL, SND_FILENAME | SND_ASYNC);
        }

        // Cap nhat logic
        demFrame++;
        if (demFrame > tgSpawn) { taoQuai(); demFrame = 0; tgSpawn = rand() % 50 + 20; }

        for (int i = 0; i < MAX_QUAI; i++)
            if (dsQuai[i].song) { dsQuai[i].y += 3; if (dsQuai[i].y > 600) dsQuai[i].song = false; }

        for (int i = 0; i < MAX_DAN; i++)
            if (dsDan[i].song) {
                dsDan[i].x += dsDan[i].vx; dsDan[i].y += dsDan[i].vy;
                if (dsDan[i].y < 0 || dsDan[i].x < 0 || dsDan[i].x > 500) dsDan[i].song = false;
            }
        xuLyVaCham();

        // Ve vao trang an (double buffer)
        activePg = 1 - activePg;
        setactivepage(activePg);
        cleardevice();

        for (int i = 0; i < 15; i++) putpixel(rand() % 500, rand() % 600, WHITE);

        for (int i = 0; i < MAX_QUAI; i++)
            if (dsQuai[i].song)
                (dsQuai[i].loai == 0) ? veQuaiTron(dsQuai[i].x, dsQuai[i].y) : veRobot(dsQuai[i].x, dsQuai[i].y);

        for (int i = 0; i < MAX_DAN; i++)
            if (dsDan[i].song) veDanHieuUng((int)dsDan[i].x, (int)dsDan[i].y);

        veTru(250, 530);
        veUI(70, 40);

        setvisualpage(activePg);
        delay(20);
    }

    closegraph();
    return 0;
}
