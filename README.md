# Makepic · 터미널 문자 그림판

빈 도화지의 가로·세로 크기를 정하고 키보드로 커서를 옮겨 문자를 찍는 터미널 그림판입니다. 그림 파일의 픽셀 대신 각 칸의 좌표와 문자를 관리하는 고급자료구조 10팀의 C 과제입니다.

1·2·3으로 별표와 원을 놓고, 4로 칸을 비웁니다. 잘못 놓았으면 소문자 `j`로 이전 문자와 위치를 복원하고 `k`로 다시 적용합니다. 완성한 그림은 파일로 저장할 수 있습니다.

<a href="https://cdn.jsdelivr.net/gh/unknownamed/makepic@5b991e8a059d8860a5f1d40bea1a75bce9be1fe1/docs/demo/walkthrough.mp4"><img src="docs/demo/walkthrough.gif" width="700" alt="Ubuntu에서 직접 빌드하고 조작한 터미널 · 8×5 도화지, 문자 배치, 실행 취소와 다시 실행"></a>

[시연 영상 재생 · MP4](https://cdn.jsdelivr.net/gh/unknownamed/makepic@5b991e8a059d8860a5f1d40bea1a75bce9be1fe1/docs/demo/walkthrough.mp4) · Ubuntu에서 직접 빌드하고 조작한 터미널 · 8×5 도화지, 문자 배치, 실행 취소와 다시 실행

## 한 글자를 바꾸면 무엇을 저장하나요?

| 단계 | 코드에서 볼 부분 |
| --- | --- |
| 커서를 옮기고 문자를 입력합니다. | `make`에서 입력을 받아 그림의 해당 칸을 바꿉니다. |
| 수정 전후를 기록합니다. | `record_map`에 좌표, 이전 문자, 새 문자를 넘겨 편집 이력을 남깁니다. |
| 작업을 파일로 남깁니다. | `filesave`에서 저장을 처리합니다. |

[그림판 소스](MAKEPIC.C) · [빌드 설정](makefile)

## 실행

`termios`를 제공하는 Unix 계열 터미널에서 저장소 루트를 열고 실행합니다. Windows에서는 WSL의 Ubuntu에서 GCC와 Make를 사용합니다. 소스 이름이 대문자 `.C`라 Makefile이 C 언어 모드를 명시합니다.

```sh
make
make run
```

[팀 원본 저장소](https://github.com/Gongdang0314/makepic) · [기존 팀 README](https://github.com/unknownamed/makepic/blob/f98ed52cf6c192ea6201dd38a4f85d58f3fc45fd/README.md)
