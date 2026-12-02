nasm -f win64 cvt_gray.asm -o cvt_gray.obj
gcc -c main.c -o main.obj -m64
gcc main.obj cvt_gray.obj -o grayscale.exe -m64
grayscale.exe
pause