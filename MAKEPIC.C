#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <stdarg.h>

void clrscr() {
    printf("\033[2J\033[1;1H");
    fflush(stdout);
}

void gotoxy(int x, int y) {
    printf("\033[%d;%dH", y, x);
    fflush(stdout);
}

void textcolor(int color) {
    // Linux에서는 컬러를 ANSI escape code로 처리할 수 있음. 여기서는 무시.

        switch(color){
        
        case 9 :  {
            int RED = 1;////main에 9 제일 작은 숫자 이걸 시작점(ANSI 코드 순서대로) 15(30검정은 배경색이랑 같아서 안보여서 빼고 빨강부터)
            printf("\033[3%dm", RED);//빨간색 적용
            fflush(stdout);//바로 터미널에 적용(출력시키기)
            break;
        }
   
        case 10 :  {
            int GREEN = 2;//초록
            printf("\033[3%dm", GREEN);//색 적용
            fflush(stdout);//바로 터미널에 적용(출력시키기)
            break;
        }
        
        case 11 :  {
            int YELLOW = 3;//노랑
            printf("\033[3%dm", YELLOW);//색 적용
            fflush(stdout);//바로 터미널에 적용(출력시키기)
            break;
        }

        case 12 :  {
            int BLUE = 4;//파랑
            printf("\033[3%dm", BLUE);//색 적용
            fflush(stdout);//바로 터미널에 적용(출력시키기)
            break;
        }
        
        case 13 :  {
            int MAGENTA = 5;//마젠타
            printf("\033[3%dm", MAGENTA);//색 적용
            fflush(stdout);//바로 터미널에 적용(출력시키기)
            break;
        }
        
        case 14 :  {
            int CYAN = 6;//시안
            printf("\033[3%dm", CYAN);//색 적용
            fflush(stdout);//바로 터미널에 적용(출력시키기)
            break;
        }
        
        case 15 :  {
            int WHITE = 7;//하얀색
            printf("\033[3%dm", WHITE);//색 적용
            fflush(stdout);//바로 터미널에 적용(출력시키기)
            break;
        }
        
        case 16 :  {   
            int ORIGIN = 9;//터미널 기본색 설정값
            printf("\033[3%dm", ORIGIN);//색 적용
            fflush(stdout);//바로 터미널에 적용(출력시키기)
            break;
        }
    }
}

int getch(void) {
    struct termios oldattr, newattr;
    int ch;
    tcgetattr(STDIN_FILENO, &oldattr);
    newattr = oldattr;
    newattr.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newattr);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldattr);
    return ch;
}

void putch(char c) {
    putchar(c);
    fflush(stdout);
}

void cprintf(const char *format, ...) {
    va_list args;
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
    fflush(stdout);
}

// 화살표 키 대신 일반 키로 변경
#define whereX 3
#define whereY 3
#define LEFT 'a'    // 왼쪽 화살표 대신 'a' 사용
#define RIGHT 'd'   // 오른쪽 화살표 대신 'd' 사용
#define UP 'w'      // 위쪽 화살표 대신 'w' 사용
#define DOWN 'z'    // 아래쪽 화살표 대신 'z' 사용

typedef struct {//한 상태 저장
    int picture_x;//배열 위치까지 앞뒤로 되돌리기 위해
    int picture_y;//배열 위치까지 앞뒤로 되돌리기 위해
    int current_x;//커서 위치까지 앞뒤로 되돌리기 위해
    int current_y;//커서 위치까지 앞뒤로 되돌리기 위해
    char current_char;//문자가 한개씩 바뀌기 때문에 현재문자 하나 저장
}Record;

Record map_history[100];//배열 저장 redo undo 보통 수십번씩은 하지않음
int current_history = -1;//배열 번호 0 - 99이므로 -1은 배열에 아무것도 없는것임
int total_history = -1;//0-99개까지 다 찼는지 검사할때 0부터 세서 100으로 인덱스 잘못 접근 막으려고

void mon(void);
void make(void);
void filesave(int nowx,int nowy);
void filewrite1(void);
void filewrite2(void);
void prxy(int x,int y,char *msg);
void cls(void);
void record_map(int nowx, int nowy, int picx, int picy, char current_char);//추가 기능 구현 : 앞/뒤로 되돌리기 위한 맵의 정보를 저장, 처음 시작되었을때 초기값 ' '
void undo(void);//추가 기능 구현 : 뒤로 되돌리기 기능
void redo(void);//추가 기능 구현 : 앞으로 되돌리기 기능

char picture[25][25]=
   {{' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '},
    {' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' ',' '}};

int longx=10,longy=10;
int main()
{
    FILE *fp;
    int allxy[101],lastxy;
    char readline,ch,filename,sel;
    cls();
	textcolor(10);
	prxy(10,7,"You can make pictures with \"*,0,o\"");
	textcolor(9);
	prxy(25,3," P I C T U R E   M A K E E R ");
	textcolor(11);
	prxy(45,10,"How many count for x(1~20):");
	scanf("%d",&longx);
    prxy(45,11,"How many count for y(1~20):");
	scanf("%d",&longy);
    /*lastxy=longx*longy;*/
    textcolor(15);
    cls();
    mon();
    gotoxy(whereX-1,whereY);
    make();
    return 0;
}
void make() 
{
    int nowx=whereX-1,nowy=whereY,picx=0,picy=0;
    char go,yn;
    while(1/*(go=getch())!='!'*/){
    go=getch();
    switch(go){
        case LEFT  : if(nowx==whereX-1){prxy(45,20,"You can't go there(LEFT)        ");gotoxy(nowx,nowy);}
                     else{
                        nowx=nowx-2;
                        gotoxy(nowx,nowy);
                        picx--;
                        }
                     break;
        case RIGHT : if(nowx==(whereX-3+(longx*2))){prxy(45,20,"You can't go there(RIGHT)       ");gotoxy(nowx,nowy);}
                     else{
                        nowx=nowx+2;
                        gotoxy(nowx,nowy);
                        picx++;
                        }
                     break;
        case UP    : 

        case DOWN  : 

        case '1'   :

        case '2'   :

        case '3'   :

        case 'q'   : 

        case 'x'   : exit(0);
		case 's'   : 
        case '4'   :


        default    : gotoxy(nowx,nowy);
                     /*putch(go);*/
                     break;
            }
        }

}

void filesave(int nowx,int nowy)
{
    int yn;
	prxy(45,22,"Save with \" \' \" or now (y/n/q): ");
	yn=getch();
	prxy(45,22,"                                        ");
	if(yn=='y'){
	filewrite1();gotoxy(nowx,nowy);}
    else if(yn=='n'){
	filewrite2();gotoxy(nowx,nowy);}
	else {gotoxy(nowx,nowy);}
}

void filewrite1()
{
     FILE *fp;
     char filename[10],buff[20],buff2[100];
     int tempx,tempy;
     prxy(45,22,"File Name:");
     scanf("%s",filename);
     sprintf(buff,"%s",filename);
     if((fp=fopen(buff,"w+t"))==NULL){prxy(45,20,"File open error");exit(0);}
     putc('{',fp);
     for(tempy=0;tempy<longy;tempy++)
     {
        for(tempx=0;tempx<longx;tempx++)
        {
            /* 복구 */
        }
     }
     putc('}',fp);putc(';',fp);
     fclose(fp);
	 prxy(45,22,"                         ");
}

void filewrite2()
{
     FILE *fp;
     char filename[10],buff[20],buff2[100];
     int tempx,tempy;
     prxy(45,22,"File Name:");
     scanf("%s",filename);
     sprintf(buff,"%s",filename);
     if((fp=fopen(buff,"w+t"))==NULL){prxy(45,20,"File open error");exit(0);}
     putc('{',fp);
     for(tempy=0;tempy<longy;tempy++)
     {
        for(tempx=0;tempx<longx;tempx++)
        {
            /* 복구 */
        }
     }
     putc('}',fp);putc(';',fp);
	 fclose(fp);
	 prxy(45,22,"                         ");
}

void mon() /* 메뉴 화면 출력 */
{
    int x,y,tempy,myx,myy;
    myx=(2*longx)+whereX;
    myy=longy+whereX;
    tempy=myy;
    for(x=whereX;x<myx;x=x+2)
    {
        /* 복구 */ 
    }
         textcolor(11);
 	prxy(48,5,"--- M E N U ---");
     textcolor(10);
 	prxy(48,6," 1 . put \"*\"");
 	prxy(48,7," 2 . put \"0\"");
 	prxy(48,8," 3 . put \"o\"");
 	prxy(48,9," 4 . put \" \"");
 	prxy(48,10," w . move up");
 	prxy(48,11," z . move down");
 	prxy(48,12," a . move left");
 	prxy(48,13," d . move right");
 	prxy(48,14," s . save");
 	prxy(48,15," q . save & exit");
 	prxy(48,16," x . exit");
     textcolor(15);
}
void cls(void)
{
    clrscr();
}
void prxy(int x,int y,char *msg)
{
    gotoxy(x,y);
	cprintf("%s",msg);
}


void record_map(int nowx, int nowy, int picx, int picy, char current_char)//make에서의 nowx, nowy, picx, picy, picture[picx][picy]를 가져와서 현재상태 저장 
{
    //스택이 다찼을때 경우 생각해야함 인덱스 조정, undo이후 변경사항이 생겨 이후 기록들이 무의미해져도 삭제해야함, 추후 구현 필요

    current_history++;//현재 히스토리가 추가되어 현재 히스토리 위치 올라감
    total_history++;//현재 히스토리 하나 추가되어 총 히스토리 개수 올라감
    map_history[current_history].current_x = nowx;//현재 새로 추가된 기록이기에 전체 기록에 현재기록을 추가한다.
    map_history[current_history].current_y = nowy;
    map_history[current_history].picture_x = picx;
    map_history[current_history].picture_y = picy;
    map_history[current_history].current_char = current_char;
}

void undo(void)
{   
    if (current_history <= 0) return;// 이전 상태 없음

    current_history--;//상태를 이전상태로 바꿈 index만 조정

    gotoxy(map_history[current_history].current_x, map_history[current_history].current_y);//커서위치 이전상태
    putch(map_history[current_history].current_char);//문자 이전상태
 
    picture[map_history[current_history].picture_y][map_history[current_history].picture_x] = map_history[current_history].current_char;//파일로 저장할때 배열을 저장하고 있어야 다시 그릴수 있음
}   

void redo(void)
{   
    if (current_history == total_history) return;// 이후 상태 없음
    
    current_history++;//상태를 이후상태로 바꿈 index만 조정

    gotoxy(map_history[current_history].current_x, map_history[current_history].current_y);//커서위치 이후상태
    putch(map_history[current_history].current_char);//문자 이후상태

    picture[map_history[current_history].picture_y][map_history[current_history].picture_x] = map_history[current_history].current_char;//파일로 저장할때 배열을 저장하고 있어야 다시 그릴수 있음
}