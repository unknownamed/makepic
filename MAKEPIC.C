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
    char prev_char;//undo를 하면 방금 적은건 날라가고 이전값으로 대체되어야해서 필요함
    char current_char;//문자가 한개씩 바뀌기 때문에 현재문자 하나 저장
}Record;

Record map_history[100];//배열 저장 앞뒤로 되돌리기 위함, 보통 뒤로가기 앞으로 가기를 수십번씩 사용하지 않음
int current_history = -1;//배열 번호 0 - 99이므로 -1은 배열에 아무것도 없는것임
int total_history = 0;//100개까지 다 찼는지 검사할때 사용, 순환 index에서 몇개까지 쓸껀지 계산해서 유효 index 계산에 사용
int first_history = 0;//제일 먼저 기록되어 제일 오래된 기록 버리기위해 위치 저장, 유효 index 계산에 사용

void mon(void);
void make(void);
void filesave(int nowx,int nowy);
void filewrite1(void);
void filewrite2(void);
void prxy(int x,int y,char *msg);
void cls(void);
void record_map(int nowx, int nowy, int picx, int picy, char prev_char, char current_char);//추가 기능 구현 : 앞/뒤로 되돌리기 위한 맵의 정보를 저장
Record undo();//추가 기능 구현 : 뒤로 되돌리기 기능
Record redo();//추가 기능 구현 : 앞으로 되돌리기 기능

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
    // 입력 유효성 검사 추가 (longx)
    while(longx < 1 || longx > 20){
        textcolor(9);
        prxy(45,12,"Invalid! Enter 1~20");
        textcolor(11);
        prxy(45,10,"How many count for x(1~20): ");
        scanf("%d",&longx);
    }
    prxy(45,11,"How many count for y(1~20):");
	scanf("%d",&longy);
    // 입력 유효성 검사 추가 (longy)
    while(longy < 1 || longy > 20){
        textcolor(9);
        prxy(45,12,"Invalid! Enter 1~20");
        textcolor(11);
        prxy(45,11,"How many count for y(1~20): ");
        scanf("%d",&longy);
    }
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
    
    record_map(nowx, nowy, picx, picy, picture[picy][picx], picture[picy][picx]);//맨 처음 시작 값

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
        case UP    : if(nowy==whereY){prxy(45,20,"You can't go there(UP)          ");gotoxy(nowx,nowy);}
                     else{
                        nowy=nowy-1;              // 현재 커서 위치 -1
                        gotoxy(nowx,nowy);        // 현재 커서 위치 -1 로 커서 이동
                        picy--;                   // 배열 위치 이동 (위로)
                     }
                     break;
        case DOWN  : if(nowy==whereY+longy-1){prxy(45,20,"You can't go there(DOWN)        ");gotoxy(nowx,nowy);}
                     else{
                        nowy=nowy+1;              // 현재 커서 위치 +1
                        gotoxy(nowx,nowy);        // 현재 커서 위치 +1 로 커서 이동
                        picy++;                   // 배열 위치 이동 (아래로)
                     }
                     break;

        case '1'   : if(picture[picy][picx] != '*'){//원래 찍혀있던 문자가 입력된 문자랑 같을때는 변경하지 않음 다르면 실제로 변한것임
                        char prev_char = picture[picy][picx];//변경 이전 문자 저장 undo를 위해
                        picture[picy][picx]='*';     // 배열에 저장
                        putch('*');                  // 터미널에 '*' 표시
                        gotoxy(nowx,nowy);           // '*' 입력으로 밀려나서 커서 원위치
                        record_map(nowx, nowy, picx, picy, prev_char, picture[picy][picx]);//실제 문자 변경일어날때만 저장
                    } 
                     break;

        case '2'   : if(picture[picy][picx] != '0'){//원래 찍혀있던 문자가 입력된 문자랑 같을때는 변경하지 않음 다르면 실제로 변한것임
                        char prev_char = picture[picy][picx];//변경 이전 문자 저장 undo를 위해
                        picture[picy][picx]='0';     // 배열에 저장
                        putch('0');                  // 터미널에 '0' 표시
                        gotoxy(nowx,nowy);           // '0' 입력으로 밀려난 커서 원 위치
                        record_map(nowx, nowy, picx, picy, prev_char, picture[picy][picx]);//실제 문자 변경일어날때만 저장 
                    }  
                     break;

        case '3'   : if(picture[picy][picx] != 'o'){//원래 찍혀있던 문자가 입력된 문자랑 같을때는 변경하지 않음 다르면 실제로 변한것임
                        char prev_char = picture[picy][picx];//변경 이전 문자 저장 undo를 위해
                        picture[picy][picx]='o';     // 배열에 저장
                        putch('o');                  // 터미널에 'o' 표시
                        gotoxy(nowx,nowy);           // 'o' 입력으로 밀려난 커서 원 위치
                        record_map(nowx, nowy, picx, picy, prev_char, picture[picy][picx]);//실제 문자 변경일어날때만 저장 
                    }   
                     break;
        
        case '4'   : if(picture[picy][picx] != ' '){//원래 찍혀있던 문자가 입력된 문자랑 같을때는 변경하지 않음 다르면 실제로 변한것임
                        char prev_char = picture[picy][picx];//변경 이전 문자 저장 undo를 위해
                        picture[picy][picx]=' ';     // 배열에 저장
                        putch(' ');                  // 터미널에 ' ' 표시
                        gotoxy(nowx,nowy);           // 'o' 입력으로 밀려난 커서 원 위치
                        record_map(nowx, nowy, picx, picy, prev_char, picture[picy][picx]);//실제 문자 변경일어날때만 저장 
                    }   
                     break;

        case 'q'   : filesave(nowx,nowy);         // 파일 저장 후 종료
                     exit(0);
                     break;

        case 'x'   : exit(0);
                     break;
        
        case 's'   : filesave(nowx,nowy);         // 파일 저장
                     break;
        
        // 그림 초기화 기능 추가
        case 'r'   : for(int y=0; y<longy; y++){
                         for(int x=0; x<longx; x++){
                             picture[y][x]=' ';       // picture 배열 모두 공백으로 초기화
                         }
                     }
                     cls();                           // 화면 클리어
                     mon();                           // 메뉴와 격자 다시 그리기
                     // 기록 초기화
                     current_history = -1;
                     total_history = 0;
                     first_history = 0;
                     // 좌표 초기화
                     nowx=whereX-1;
                     nowy=whereY;
                     picx=0, picy=0;
                     // 초기화 된 상태를 첫 번째 기록으로 저장
                     record_map(nowx, nowy, picx, picy, picture[picy][picx], picture[picy][picx]);
                     gotoxy(nowx, nowy);              // 커서 처음 위치로 이동
                     break;
        // undo 기능 구현 : 실행 취소
        case 'j'   : 
            {   
                Record restored = undo();
                if(restored.current_x != -1){//undo이후 make내부의 정보 업데이트
                    nowx = restored.current_x;
                    nowy = restored.current_y;
                    picx = restored.picture_x;
                    picy = restored.picture_y;
                }
                break;
            }
        // redo 기능 구현 : 실행 취소 했던 작업 다시 복원
        case 'k'   : 
            {   
                Record restored = redo();
                if(restored.current_x != -1){//redo이후 make내부의 정보 업데이트
                    nowx = restored.current_x;
                    nowy = restored.current_y;
                    picx = restored.picture_x;
                    picy = restored.picture_y;
                }
                break;
            }
        /*
            자유 선택 기능: 커서 위치 삭제
            case '4'와 차이를 두기 위해 백스페이스 방식으로 구현
        */
        case 'e'   :
            {
                // 삭제될 위치를 이동 전에 저장 (undo/redo 적용 위해)
                int deleted_x = nowx;
                int deleted_y = nowy;
                int deleted_picx = picx;
                int deleted_picy = picy;
                char prev = picture[picy][picx];
                
                // 현재 위치 삭제 (공백으로 변경)
                picture[picy][picx] = ' ';
                putch(' ');
                gotoxy(nowx, nowy);

                // 백스페이스 동작: 커서 이동
                if(nowx > whereX-1){
                    nowx = nowx - 2;
                    picx--;
                    gotoxy(nowx, nowy);
                    // undo/redo 를 위해 삭제된 위치 기록
                    record_map(deleted_x, deleted_y, deleted_picx, deleted_picy, prev, ' ');
                } else if(nowy > whereY){
                    // 맨 왼쪽이면 위 줄의 끝으로 이동 (맨 위쪽이 아닌 겨우)
                    nowy--;
                    picy--;
                    nowx = whereX - 1 + (longx - 1) * 2;
                    picx = longx - 1;
                    gotoxy(nowx, nowy);
                    // undo/redo 를 위해 삭제된 위치 기록
                    record_map(deleted_x, deleted_y, deleted_picx, deleted_picy, prev, ' ');
                } else {
                    // 맨 왼쪽 위의 경우 이동 X
                    gotoxy(nowx, nowy);
                    prxy(45, 20, "At start position      ");
                    gotoxy(nowx, nowy);
                }
                break;
            }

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
     char filename[10],buff[20];//,buff2[100]; 불필요하여 주석처리 했습니다.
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
            //첫중괄호부터 마지막 중괄호를 제외한 부분의 줄바꿈을 넣는다.
            if(tempx==0) putc('\n', fp);
            //파일포인터에 picture[tempy][tempx]와 그걸 감싼 '(작은 따옴표)를 출력한다.
            fprintf(fp, "'%c'", picture[tempy][tempx]);
            //마지막 중괄호가 전에 줄바꿈을 넣는다.
            if(tempx == longx-1 && tempy == longy-1) putc('\n', fp);
        }
     }
     putc('}',fp);putc(';',fp);
     fclose(fp);
	 prxy(45,22,"                         ");
}

void filewrite2()
{
     FILE *fp;
     char filename[10],buff[20];//,buff2[100]; 불필요하여 주석처리 했습니다.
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
            //첫중괄호부터 마지막 중괄호를 제외한 부분의 줄바꿈을 넣는다.
            if(tempx==0) putc('\n', fp);
            //파일포인터에 picture[tempy][tempx]를 출력한다.
            putc(picture[tempy][tempx], fp);
            //마지막 중괄호가 전에 줄바꿈을 넣는다.
            if(tempx == longx-1 && tempy == longy-1) putc('\n', fp);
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
    myy=longy+whereY;
    tempy=myy;
    for(x=whereX;x<myx;x=x+2)
    {
		for (y= whereY; y<myy; y++){ //행 반복:whereY에서 시작해서 myy-1까지 출력
			gotoxy(x,y); //현재 출력할 위치로 커서를 옮김
			putchar(','); // 각 칸을 ','문자로 표시
		}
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
    prxy(48,14," j . undo");
    prxy(48,15," k . redo");
    prxy(48,16," r . init");
    prxy(48,17," e . delete");
 	prxy(48,18," s . save");
 	prxy(48,19," q . save & exit");
 	prxy(48,20," x . exit");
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

//make에서 함수 첫 시작시 저장 필요 이후 실제 변경이 될경우만 변경 후 결과 저장 필요
void record_map(int nowx, int nowy, int picx, int picy, char prev_char, char current_char)//make에서의 nowx, nowy, picx, picy, picture[picx][picy]를 가져와서 현재상태 저장 
{
    int last_history = (first_history + total_history - 1) % 100;//제일 최신 기록, 0부터 시작이라 -1
    int next_history = (current_history + 1) % 100;//스택 내의 기록 위치 계산(최대범위 넘어갈 경우 대비)
    
    //기록이 하나도 없을때 방지 바꿀필요도 없고 계산도 안맞음
    if (total_history > 0 && current_history != last_history){//현재 상태가 제일 최신상태가 아닐때 - undo를 했을때, 기록은 바뀐게 있을때 record_map호출함, undo하고 다른 조작이 들어갔다는 의미
        int num_history = (current_history - first_history + 100) % 100 + 1;//처음 기록부터 현재 기록까지의 개수, 차이값이 음수일수 있어서 양수화 이후 + 1해서 개수구함
        total_history = num_history + 1;//total_history의 개수 이후로는 무시하여 쓸모없어진 이후 기록 삭제 효과를 냄, 현재 변경된 상태도 저장해서 총기록수 증가
    }

    else {//기록 저장
        if (total_history == 100){//스택이 꽉 찼을때 제일 오래된 기록을 삭제해야함, 2번째로 오래된 기록이 제일 오래된 기록으로 갱신됨
            first_history = (first_history + 1) % 100;
        } 
    
        else if (total_history < 100){
            total_history++;//꽉 안찼으면 기록 추가
        }
    }
    
    current_history = next_history;//현재 상태를 기록할 곳의 인덱스

    map_history[current_history].current_x = nowx;//현재 상태 기록, undo이후 새롭게 변경하여 현재 상태를 다시 저장해줘야함
    map_history[current_history].current_y = nowy;
    map_history[current_history].picture_x = picx;
    map_history[current_history].picture_y = picy;
    map_history[current_history].prev_char = prev_char;
    map_history[current_history].current_char = current_char;
}

Record undo()//뒤로 복원을 하기 위해 이전 이후의 상태를 둘다 저장해야한다. make 시작시 기록 한번 키로 값이 변경되면 변경후 기록 한번  
{   
    Record invalid = {-1, -1, -1, -1, '\0'};    // 실패 시 반환값
    if (current_history == -1 || current_history == first_history) return invalid;//저장된것이 없거나 이전 상태 없음

    gotoxy(map_history[current_history].current_x, map_history[current_history].current_y);//바뀐 문자 위치
    putch(map_history[current_history].prev_char);//문자 이전상태로 바꾸기
    gotoxy(map_history[current_history].current_x, map_history[current_history].current_y);//커서가 문자를 복원하면서 다시 우로 한칸 이동해서 다시 원상복구 시킴 이전 커서 위치
    
    picture[map_history[current_history].picture_y][map_history[current_history].picture_x] = map_history[current_history].prev_char;//파일로 저장할때 배열을 저장하고 있어야 다시 그릴수 있음

    current_history = (current_history + 100 - 1) % 100;//현재상태를 이전상태로 바꿈 index만 조정 -1만 추가, 순환 index라서 음수 나올수도 있음 양수화 추가

    return map_history[current_history];//전역변수의 실제값처럼 make내부의 값도 실제값과 같이 업데이트하려고
}   

Record redo()//앞으로 복원을 하기 위해 이전 이후의 상태를 둘다 저장하여 뒤로 간뒤 앞으로 되돌아가기가 가능해진다. make 시작시 기록 한번 키로 값이 변경되면 변경후 기록 한번 
{   
    Record invalid = {-1, -1, -1, -1, '\0'};    // 실패 시 반환값
    if (total_history == 0) return invalid;//저장된것 없음
    int last_history = (first_history + total_history - 1) % 100;//끝기록, 0부터 시작이라서 -1, 총개수가 0이아니라서 음수 안나와서 양수화 불필요
    if (last_history == current_history) return invalid;//이후 상태가 없음 
    
    current_history = (current_history + 1) % 100;//상태를 이후상태로 바꿈 index만 조정 +1 추가, 양수화 필요없음 음수가 나올수가 없음 + 2을 해주고 배열 index값 최소는 0이라서 
    
    gotoxy(map_history[current_history].current_x, map_history[current_history].current_y);//바뀐 문자 위치
    putch(map_history[current_history].current_char);//문자 이후상태로 바꾸기
    gotoxy(map_history[current_history].current_x, map_history[current_history].current_y);//커서가 문자를 복원하면서 다시 우로 한칸 이동해서 다시 원상복구 시킴 이후 커서 위치

    picture[map_history[current_history].picture_y][map_history[current_history].picture_x] = map_history[current_history].current_char;//파일로 저장할때 배열을 저장하고 있어야 다시 그릴수 있음

    return map_history[current_history];//전역변수의 실제값처럼 make내부의 값도 실제값과 같이 업데이트하려고
}