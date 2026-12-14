ЛР4-5 - ассемблер и GNU make
Вариант 6
Белёв Г.Ю., БИБ244

Часть 1, вариант 6: дан массив из 10 слов; записать 1, если чётных и
нечётных элементов поровну, иначе 0. Модификатор C — не более трёх
регистров общего назначения, не считая RSP.
Часть 2, вариант 6: дан двумерный массив int32_t; найти наибольший по
модулю элемент и его позицию (элемент, строка, столбец), сборка через
make.

Ассемблер: GNU as, вызывается через gcc. Синтаксис AT&T.
Система: Linux x86_64; проверено в Ubuntu 26.04 LTS (WSL1), gcc, GNU make.

УСТАНОВКА
Ubuntu/Debian: sudo apt install gcc make gdb binutils
Fedora:        sudo dnf install gcc make gdb binutils

ЧАСТЬ 1
make part1
./bin/part1

Без make:
gcc -g -nostdlib -static -no-pie -Wl,-e,_start src/part1.S -o part1
./part1

Ожидаемый результат (в GDB):
res_base = 1
res_mod = 1
ok = 1

Входной массив задаётся в файле src/part1.S в переменной input.

ЧАСТЬ 2
make part2
make run ARGS="-r 3 -c 4 -s 42"    матрица 3x4, зерно 42

Ожидаемый вывод:
seed=42
input 3 x 4:
312 888 -832 -430
30 842 897 -44
276 859 -422 -132
N=6 variant=6 impl=asm rows=3 cols=4
status=OK value=897 row=1 col=2

Параметры make:
N=6                      номер в списке группы
IMPL=asm|ref             реализация
DATA=rand|file|stdin     источник данных по умолчанию
ARGS="..."               аргументы программы для make run

Примеры:
make run ARGS="-r 4 -c 4 -s 1 -a -50 -b 50"   матрица 4x4, диапазон -50..50
make run ARGS="-r 2 -c 3 -f tests/input.txt"  матрица из файла
make DATA=stdin
make IMPL=ref

Цели: all, part1, part2, part1-selfcheck, test, check, run, listing,
clean, help.

Отчёт: акисп45.pdf.
