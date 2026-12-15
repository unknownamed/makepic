# Makepic · 터미널 문자 그림판

가로·세로 크기(1~20칸)를 정하고 키보드로 커서를 움직여 `*`, `0`, `o` 문자를 찍는 C 터미널 그림판입니다. 그림 파일 대신 칸마다 문자 하나를 배열에 저장하고, 실행 취소·다시 실행·파일 저장을 지원합니다.

<img src="docs/demo/walkthrough.gif" width="700" alt="터미널에서 12x7 도화지에 웃는 얼굴을 그리고 실행 취소·다시 실행 후 파일로 저장하는 시연">

[시연 영상 재생 · MP4](https://cdn.jsdelivr.net/gh/unknownamed/makepic@5b991e8a059d8860a5f1d40bea1a75bce9be1fe1/docs/demo/walkthrough.mp4)

위 시연은 WSL Ubuntu에서 12×7 도화지에 웃는 얼굴을 그리고, `j`(실행 취소)와 `k`(다시 실행)를 세 번씩 누른 뒤 `s`로 `smile.txt`에 저장해 내용을 확인한 것입니다. 아래는 8×5 도화지에서 같은 칸을 `o`로 덮어쓰고 실행 취소·다시 실행을 눌러 본 도화지 부분의 실제 출력입니다.

```text
별표를 놓고 (2, 1)에 도착한 상태
 *, ,0,o, , , , ,
  , ,*, , , , , ,

같은 칸에 3(o)을 입력
 *, ,0,o, , , , ,
  , ,o, , , , , ,

j (실행 취소)
 *, ,0,o, , , , ,
  , ,*, , , , , ,

k (다시 실행)
 *, ,0,o, , , , ,
  , ,o, , , , , ,
```

`C` · `GCC` · `Make`

| 항목 | 내용 |
| --- | --- |
| 기간 | 2025년 10월 ~ 11월 |
| 형태 | 수업 팀 과제 (고급자료구조 10팀) |
| 맡은 부분 | 글자 색 출력, 되돌리기·다시 실행 기록 |

## 주요 기능

| 키 | 동작 |
| --- | --- |
| `w` `z` `a` `d` | 커서를 위·아래·왼쪽·오른쪽으로 이동 |
| `1` `2` `3` `4` | `*`, `0`, `o`, 공백을 찍기 |
| `e` | 커서 위치 지우기 |
| `j` `k` | 실행 취소, 다시 실행 |
| `r` | 도화지 초기화 |
| `s` `q` `x` | 저장, 저장 후 종료, 종료 |

- `s`를 누르면 각 문자를 `'*'`처럼 작은따옴표로 감싸 저장할지(`y`), 문자만 저장할지(`n`)를 고르고 파일 이름을 입력합니다. 파일은 `{ ... };` 형태의 배열 초기화 모양으로 만들어집니다.
- 칸을 바꿀 때마다 좌표와 이전 문자, 새 문자를 기록합니다(`record_map`). 별표를 원으로 덮어쓴 뒤 `j`를 누르면 별표가 돌아오고 `k`를 누르면 다시 원이 됩니다.
- 크기 입력이 1~20을 벗어나면 다시 입력받습니다.

## 내가 한 일

`feature/textcolor-fuction` 브랜치에서 두 기능을 구현했습니다.

- **글자 색 출력**: 콘솔 글자 색을 바꾸는 `textcolor()`를 만들고, 메뉴와 도화지 출력에 색을 입혔습니다. [3ab7554](https://github.com/Gongdang0314/makepic/commit/3ab755460266537542774d87ec618943c34c83d3)
- **되돌리기·다시 실행 기록**: 칸을 바꿀 때마다 좌표와 바꾸기 전·후 문자를 저장하는 `record_map()`과, 이 기록으로 한 단계씩 되돌리고 다시 실행하는 `undo()`·`redo()`의 기록 구조를 만들었습니다. [92333eb](https://github.com/Gongdang0314/makepic/commit/92333eb40c0105f71fd423c71afed928ffc3f24b) · [6f15189](https://github.com/Gongdang0314/makepic/commit/6f151893d6bee8462666dbd7d984bb08b69ccf48) · [aad125d](https://github.com/Gongdang0314/makepic/commit/aad125dd0836171277aeeb8b9abe4aeeb228c506)

## 실행 방법

`termios`를 제공하는 Unix 계열 터미널에서 실행합니다. 소스 확장자가 대문자 `.C`라서 `makefile`이 `-x c`로 C 언어를 지정합니다. WSL Ubuntu 24.04(GCC 13.3)에서 이 명령으로 빌드와 실행을 확인했습니다.

```sh
make
make run
```

먼저 가로와 세로 칸 수를 입력하면 도화지가 나타납니다.

## 구조

```text
makepic/
├── MAKEPIC.C       입력 처리, 편집 기록(undo/redo), 화면 출력, 파일 저장
├── makefile        gcc -x c 로 빌드, make run 으로 실행
└── docs/demo/      시연 영상과 GIF
```

## 참고

- 원본 팀 저장소: [Gongdang0314/makepic](https://github.com/Gongdang0314/makepic)
- 팀이 작성한 원래 README: [보기](https://github.com/unknownamed/makepic/blob/f98ed52cf6c192ea6201dd38a4f85d58f3fc45fd/README.md)
