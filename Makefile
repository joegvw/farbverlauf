CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude -Iexternal/SDL3/include
LDFLAGS = -Lexternal/SDL3/lib -lSDL3

SRC = $(wildcard src/*.c)
TARGET = build/app.exe

all: $(TARGET)

$(TARGET): $(SRC)
	@if not exist build mkdir build
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)
	@if not exist build\SDL3.dll copy /Y external\SDL3\bin\SDL3.dll build\SDL3.dll >nul

clean:
	@if exist build\app.exe del /Q build\app.exe
	@if exist build\SDL3.dll del /Q build\SDL3.dll