#include<stdio.h>
#include<conio.h>
#include<graphics.h>
#include<stdlib.h>
#include<string.h>
#define SIZE 20

char names[SIZE][20];
int scores[SIZE];
int count = 0;

FILE *fp;
void toplist(void);
int choice ,loop=1;
int score=0;
char *name[20];
/* Draw Player Car */
void drawPlayerCar(int x, int y)
{
    setcolor(8);
    setfillstyle(SOLID_FILL,8);
    rectangle(x, y, x+40, y+60); // 40 for width and 60 for height of car
    floodfill(x+1,y+1,8);

    setcolor(WHITE);
    setfillstyle(SOLID_FILL,WHITE);
    rectangle(x+10, y+10, x+30, y+50); // for car window/body
    floodfill(x+15,y+15,WHITE);
}

/* Draw Enemy Car */
void drawEnemyCar(int x, int y)
{
    setcolor(BLUE);
    setfillstyle(SOLID_FILL, BLUE);
    rectangle(x, y, x+40, y+60);
    floodfill(x+1,y+1,BLUE);

    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);

    rectangle(x+10, y+10, x+30, y+50);  // same structure as above these are the moving cars
    floodfill(x+11,y+11,WHITE);
}

/* Draw Road */
void drawRoad()
{
    int i;
    for(i = 0; i < 480; i += 40)
    {
	setcolor(8);
	line(200, i, 200, i+20);
	line(440, i, 440, i+20);
	setcolor(15);
	line(315, i, 315, i+20);
    }
}

/* Collision Detection */
int collision(int px, int py, int ex, int ey)
{
    if(px < ex+40 && px+40 > ex && py < ey+60 && py+60 > ey)
	return 1;
    return 0;
}

void Game(){

    int px = 300, py = 380;     // Player position
    int ex = 300, ey=0;      // Enemy position
    int i;
    char ch;
    char str[20];
	while(1)
	{
	cleardevice();

	drawRoad();
	drawPlayerCar(px, py);
	drawEnemyCar(ex, ey);
	ey += 10;       // Enemy speed
	score++;

	if(ey > 480)
	{
	    ey = 0;
	    ex = 220 + rand()%160;
	}
	setcolor(15);

	sprintf(str, "%s Your Score: %d",name, score);
	//sprintf("\n%s Your Score is %d",name,score);
	outtextxy(10, 10, str);

	if(kbhit())
	{
	    ch = getch();

	   if(ch == 27) break;   // ESC

	    if(ch == 0)
	    {
		ch = getch();
		if(ch == 75 && px > 220) px -= 20;  // Left
		if(ch == 77 && px < 380) px += 20;  // Right

		if(ch == 72){
			py-=10; //up arrow
		}

		if(ch ==80){

			py +=20;//down arrow
		 }
	    }
	}

	if(collision(px, py, ex, ey))
	{
	    cleardevice();
	    setcolor(RED);
	    outtextxy(267, 200, "GAME OVER");
	   // printf("%s Your Score Is %d",name,score);
	    outtextxy(250, 220, str);

	    fp = fopen("C:\\TURBOC3\\DSA100\\score.txt","a");
	    fprintf(fp, "%s %d\n",name,score);
	    fclose(fp);


	    getch();

	    clrscr();

	    break;
	}

	delay(40);
    }
    score =0;
}
//for all players
void toplist(){
      /*	struct node *head = NULL, *temp ,*newNode;

	newNode =(struct node *)malloc(sizeof(struct node));
	if(newNode == NULL) {
		printf("\nMemory Allocation Failed\n");
	}*/
	char line[40];
	int y = 100;
	cleardevice();
	clrscr();
	setcolor(BLACK);
	outtextxy(260,40,"All Players List");
	outtextxy(260,70,"================");
	fp = fopen("C:\\TURBOC3\\DSA100\\score.txt","r");
	if(fp ==NULL) {
		outtextxy(200,120,"No Records Found!");
		getch();
		return;
	}
	setcolor(12);
	while(fscanf(fp, "%s %d",name,&score)!=EOF)
	{       rectangle(400,399,250,30);
		sprintf(line,"         %s : %d",name,score);
		outtextxy(200,y,line);
		y +=20;
	}
	fclose(fp);

	getch();
}
// for leaderboard of players
 void readScores()
{
    FILE *fp;
    count = 0;

    fp = fopen("C:\\TURBOC3\\DSA100\\score.txt", "r");
    if(fp == NULL)
	return;

    while (fscanf(fp, "%s %d", names[count], &scores[count]) != EOF)
    {
	count++;
    }

    fclose(fp);
}

//used bubble sort to sort data in decending order
 void sortScores()
{
    int i, j, tempScore;
    char tempName[20];

    for(i = 0; i < count - 1; i++)
    {
	for(j = i + 1; j < count; j++)
	{
	    if(scores[i] < scores[j])
	    {
		tempScore = scores[i];
		scores[i] = scores[j];
		scores[j] = tempScore;

		strcpy(tempName, names[i]);
		strcpy(names[i], names[j]);
		strcpy(names[j], tempName);
	    }
	}
    }
}

void showList()
{
    int i, y = 100;
    readScores();
    sortScores();

    cleardevice();
    clrscr();
    outtextxy(300, 40, "TOP 5 PLAYERS");
    outtextxy(295, 70, "==============");

    for(i = 0; i < count && i < 5; i++)
    {
	char line[40];
	sprintf(line, "%d. %s : %d", i+1, names[i], scores[i]);
	outtextxy(200, y, line);
	y += 20;
    }
}
void animatedTopList()
{
    int i, y, k,finalY;
    char line[50];

    cleardevice();
    setcolor(WHITE);
    outtextxy(250, 30, "TOP 5 PLAYERS");
    outtextxy(250, 50, "==============");

    for(i = 0; i < count && i < 5; i++)
    {
	finalY = 100 + i * 30;   // final position of each name
	setcolor(BLUE);
	sprintf(line, "      %d. %s : %d", i+1, names[i], scores[i]);

	// animate from top to finalY
	for(y = 0; y <= finalY; y += 5)
	{
	    cleardevice();

	    // redraw title every time
	    setcolor(WHITE);
	    outtextxy(250, 30, "TOP 5 PLAYERS");
	    outtextxy(250, 50, "==============");

	    // redraw previous names (already fixed)
	    for(k = 0; k < i; k++)
	    {
		char temp[50];
		setcolor(5);
		sprintf(temp, "      %d. %s : %d",
			k+1, names[k], scores[k]);
		outtextxy(200, 100 + k*30, temp);
	    }

	    // draw moving name
	    outtextxy(200, y, line);

	    delay(30);   // controls speed
	}
    }

    getch();
}

void main(){
	int gd = DETECT, gm;
	int choice, loop=1;
	initgraph(&gd,&gm,"C:\\TURBOC3\\BGI");
	clrscr();
	while(loop){
		printf("\n----------------------\n");
		printf("\n1. Play Game\n");
		printf("\n2. All Player's List\n");
		printf("\n3. Top Ranker Player\n");
		printf("\n4. Exit\n");
		printf("\n----------------------\n");
		printf("Enter Your Choice :");
		scanf("%d",&choice);
		switch(choice){
			case 1:
			printf("\n1. Play Game\n");
			printf("\nValidate Your Self First!\n");
			printf("Enter Your Name :");
			scanf("%s",&name);


			printf("\nEnter 1 To Start %s\n",name);
			printf("\nEnter 2 To Exit  %s\n",name);
			scanf("%d",&choice);
				switch(choice){
					case 1:
					printf("\nCongrats! Game started\n");
					Game();
					break;
					case 2:
					printf("\nSee You Again %s!\n",name);
					break;
				}
			break;
			case 2:
			printf("\n2. All Player's List\n");
			toplist();
			break;
			case 3:
			printf("\n3. Top Ranker Player\n");
			//readScores();
			//sortScores();
			showList();
			animatedTopList();
			break;
			case 4:
			printf("\n4. Exit\n");
			printf("Exiting..\n");
			loop =0;
			break;
		}
	}
	getch();
	closegraph();

}