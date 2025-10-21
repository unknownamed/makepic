# 컴파일러 설정
CC = gcc
CFLAGS = -Wall -g

# 파일 설정
TARGET = makepic
SRC = MAKEPIC.C

# 기본 타겟: 컴파일
all: $(TARGET)

# 컴파일 규칙
$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

# 실행
run: $(TARGET)
	./$(TARGET)

# 정리
clean:
	rm -f $(TARGET)

# .PHONY (실제 파일이 아닌 명령어들)
.PHONY: all run clean
