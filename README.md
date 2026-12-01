# Makepic · 터미널 문자 그림판

화면의 좌표에 문자를 놓아 그림을 만들고 파일로 저장하는 고급자료구조 10팀의 C 과제입니다. 그림을 수정한 뒤 이전 상태로 되돌릴 수 있도록 편집 이력을 보관합니다.

## 한 글자를 바꾸면 무엇을 저장하나요?

| 단계 | 코드에서 볼 부분 |
| --- | --- |
| 커서를 옮기고 문자를 입력합니다. | `make`에서 입력을 받아 그림의 해당 칸을 바꿉니다. |
| 수정 전후를 기록합니다. | `record_map`에 좌표, 이전 문자, 새 문자를 넘겨 편집 이력을 남깁니다. |
| 작업을 파일로 남깁니다. | `filesave`에서 저장을 처리합니다. |

[그림판 소스](MAKEPIC.C) · [빌드 설정](makefile)

## 실행

`termios`를 제공하는 Unix 계열 터미널에서 저장소 루트를 열고 실행합니다.

```sh
make
make run
```

[팀 원본 저장소](https://github.com/Gongdang0314/makepic) · [기존 팀 README](https://github.com/unknownamed/makepic/blob/f98ed52cf6c192ea6201dd38a4f85d58f3fc45fd/README.md)
