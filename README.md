# OAiP-Laba7

Лабораторная работа №7 по ОАиП (БГУИР), тема «Работа со строками», вариант 5.
Три задачи на Си с динамической памятью, своими функциями строк и готовый
отчёт с листингами и реальными прогонами.

## Быстрый запуск

```bash
git clone https://github.com/sehaxe/OAiP-Laba7
cd OAiP-Laba7/home
make            # соберёт 1/main, 2/main, 3/main
./1/main
./2/main
./3/main
```

Нужен только `gcc`. Готовый отчёт: `home/report/main.pdf`.

## Задачи

| № | Условие (вариант 5) | Файл |
|----|---------------------|------|
| 1 | Удалить k-е слово | `home/1/main.c` |
| 2 | Вставить S0 после каждого вхождения C | `home/2/main.c` |
| 3 | Сортировать массив строк по убыванию длины самого длинного слова вставками | `home/3/main.c` |

## Пересборка отчёта

```bash
cd home
make report     # gcc -> term.json -> report/main.pdf
```

Нужны `gcc`, `python3` и `typst`. Блок-схем в этой работе нет.

Общее — `home/common.h`: `read_int`, `read_line`, `read_text`, `xmalloc`,
свои `text_len`, `text_copy`. `string.h` не используется.
Компиляция: `gcc -std=c11 -Wall -Wextra -Werror -pedantic`.

## Структура

```
home/1/main.c .. home/3/main.c   задачи
home/common.h                    ввод, память, строки
home/report/main.typ             исходник отчёта
home/report/main.pdf             готовый отчёт
home/report/assets/term.json     реальный вывод программ
template/oaip.typ                оформление отчёта
```
