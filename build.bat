@echo off
echo Building Library Management System...

REM Create directories if they don't exist
if not exist "obj" mkdir obj
if not exist "bin" mkdir bin

REM Compile source files
gcc -Wall -Wextra -std=c99 -Iinclude -c src/main.cpp -o obj/main.o
gcc -Wall -Wextra -std=c99 -Iinclude -c src/menu.cpp -o obj/menu.o
gcc -Wall -Wextra -std=c99 -Iinclude -c src/reader.cpp -o obj/reader.o
gcc -Wall -Wextra -std=c99 -Iinclude -c src/book.cpp -o obj/book.o
gcc -Wall -Wextra -std=c99 -Iinclude -c src/borrow.cpp -o obj/borrow.o
gcc -Wall -Wextra -std=c99 -Iinclude -c src/mockdata.cpp -o obj/mockdata.o
gcc -Wall -Wextra -std=c99 -Iinclude -c src/statistics.cpp -o obj/statistics.o

REM Link object files
gcc obj/main.o obj/menu.o obj/reader.o obj/book.o obj/borrow.o obj/mockdata.o obj/statistics.o -o bin/library_management.exe

if %ERRORLEVEL% EQU 0 (
    echo Build successful!
    echo Executable created: bin/library_management.exe
) else (
    echo Build failed!
    exit /b 1
)

echo.
echo To run the program, use: bin\library_management.exe
pause
