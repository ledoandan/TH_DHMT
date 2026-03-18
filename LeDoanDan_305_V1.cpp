#include <graphics.h>
#include <conio.h>
#include <math.h>

//Quai
void veQuaiTron(int x, int y)
{
    setfillstyle(SOLID_FILL, LIGHTGRAY);
    fillellipse(x, y, 15, 15);

    setfillstyle(SOLID_FILL, BLACK);
    fillellipse(x - 5, y - 5, 3, 3);
    fillellipse(x + 5, y - 5, 3, 3);
    
    arc(x, y + 3, 200, 340, 6);
}
void veRobot(int x, int y)
{
    setfillstyle(SOLID_FILL, LIGHTGRAY);
    bar(x -15, y -15, x +15, y +15);

    setfillstyle(SOLID_FILL, RED);
    bar(x -8, y -8, x -3, y -3);
    bar(x +3, y -8, x +8, y -3);
	
	setcolor(RED);
    line(x -5, y +5, x +5, y +5);
}
void veQuai()
{
	veQuaiTron(100,40);
	veQuaiTron(200,150);
	veQuaiTron(300,80);
	veQuaiTron(400,240);
	veRobot(250,260);
	veRobot(380,130);
	veRobot(70,180);
}
 
//-------------end Quai
//Ve tru sung
void veTru(int x, int y)
{
	//Vong sáng bao quanh tru sung
    setcolor(LIGHTBLUE);
    circle(x, y, 43);
    circle(x, y, 40);

	//Ve than tru
    setfillstyle(SOLID_FILL, BLUE);
    fillellipse(x, y, 35, 35);

    setfillstyle(SOLID_FILL, DARKGRAY);
    fillellipse(x, y, 25, 25);

	//Ve mat tru sung
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(x - 8, y, 4, 7);
    fillellipse(x + 8, y, 4, 7);

    setcolor(BLACK);
    circle(x, y, 35);
    
    //Ve nong sung
    setfillstyle(SOLID_FILL, DARKGRAY);
    bar(x - 4, y - 45, x + 4, y - 25);

    setfillstyle(SOLID_FILL, YELLOW);
    bar(x - 2, y - 50, x + 2, y - 45);
}
//Ve thanh mau
void veThanhMau()
{
    int x = 70;
    int y = 535;

    setcolor(WHITE);
    rectangle(x, y, x + 100, y + 15);

    setfillstyle(SOLID_FILL, RED);
    bar(x + 3, y + 3, x + 70, y + 13);

}

//Ve thanh EXP
void veThanhEXP()
{
    int x = 360;
    int y = 535;

    setcolor(WHITE);
    rectangle(x, y, x + 100, y + 15);

    setfillstyle(SOLID_FILL, BLUE);
    bar(x + 3, y + 3, x + 40, y + 13);

}
//Ve dan
void veDan(int x, int y)
{
    
    setcolor(YELLOW);
    setlinestyle(SOLID_LINE, 0, 3);
    line(x, y, x, y + 20);

    setcolor(LIGHTRED);
    line(x, y + 5, x, y + 10);

    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(x, y, 4, 6);

    setcolor(LIGHTBLUE);
    circle(x, y, 6);
}
// Ve nut Pause (Tam dung)
void veNutPause(int x, int y)
{
    setcolor(LIGHTBLUE);
    setlinestyle(SOLID_LINE, 0, 3);
    rectangle(x, y, x + 25, y + 25);

    setfillstyle(SOLID_FILL, LIGHTBLUE);
    bar(x + 7, y + 6, x + 10 , y + 19);
    bar(x + 15, y + 6, x + 18, y + 19);
}

//Them hieu ung cho backround
void veBackground()
{
    for(int i = 0; i < 20; i++) 
    {
        int x = rand() % 800; 
        int y = rand() % 600; 

        putpixel(x, y, WHITE);
    }
}

int main()
{
    initwindow(500, 600);
    int tgSpam=rand() % 120 + 30;
	int demFrame=0;
	
	
    while(!kbhit())
    {
    	cleardevice();
    	
    	//name
    	setcolor(WHITE);
		settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
		outtextxy(190, 10, "Game: Thu thanh");
		
		//diem
		setcolor(WHITE);
		settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
		outtextxy(200, 30, "Score: 1234");
		
		//khiên
		setcolor(CYAN);
    	setlinestyle(SOLID_LINE, 0, 1);
    	circle(250, 850, 400);
		
		veQuai();
		
		veTru(250, 530);
		
		veDan(250,430);
		veDan(250,370);
		veDan(250,300);
		
		veThanhMau();
		setcolor(CYAN);
    	setlinestyle(SOLID_LINE, 0, 2);
		outtextxy(35, 538, "HP:");
		
		veThanhEXP();
		setcolor(CYAN);
    	setlinestyle(SOLID_LINE, 0, 2);
		outtextxy(320, 538, "EXP:");
		
		veNutPause(460,10);
		veBackground();
		
        delay(160); 
    }
	
    closegraph();
}
