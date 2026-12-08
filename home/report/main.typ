// Отчёт по лабораторной работе №7 по ОАиП (БГУИР, группа 658304,
// вариант 5). Листинги читаются из ../1/main.c .. ../3/main.c,
// терминальные окна — из реальных запусков (make report).

#import "../../template/oaip.typ": *

#show: oaip.with(
  lab: 7,
  title: "Работа со строками",
  group: "658304",
  variant: 5,
  student: "Дерновский А. П.",
  teacher: "Селезнев А. И.",
  city: "Минск",
  year: 2026,
  goal: [Научиться динамически выделять память для работы со строками, писать собственные функции обработки строк и сортировать массив строк. Лабораторная работа включает в себя 3 задачи для выполнения. Задачи решаются последовательно.],
)

#let listing-no = counter("listing")
#let listing(source, caption: none, lang: "c", line-numbers: true, size: 0.62em) = {
  listing-no.step()
  block(
    width: 100%, fill: luma(248), radius: 4pt, inset: 10pt, breakable: true,
    {
      set align(left)
      set text(font: ("DejaVu Sans Mono", "Liberation Mono"), size: size)
      set par(justify: false, leading: 0.62em, spacing: 0.62em, first-line-indent: 0mm)
      set raw(align: left, tab-size: 4)
      show raw.line: it => if line-numbers {
        box(width: 1.9em, align(right, text(fill: luma(120), str(it.number)))) + h(6pt) + it
      } else {
        it
      }
      raw(source, lang: lang)
    },
  )
  v(0.35em)
  align(center, text(size: 0.9em, context [
    Листинг #listing-no.display().first(). #caption
  ]))
}

Во всех трёх задачах строки хранятся в динамической памяти: под каждую
строку выделяется ровно `длина + 1` байт. Библиотека `string.h` не
используется: длина, копирование и сравнение строк реализованы своими
функциями в `common.h`. Ввод устроен через `fgets`; целые читаются
через `fgets` и `strtol`. В третьей задаче массив строк — это
динамический массив указателей на строки, то есть двумерная структура
`char **`.

#{
  show figure.where(kind: "listing"): set block(breakable: true)
  listing(read("../common.h"), caption: [Общий модуль ввода и работы со строками], size: 0.62em)
}

#heading(numbering: none, outlined: false)[Задание № 1]

*Описание задания.* Дана строка. Удалить $k$-е слово.

*Ход решения.* Строка просматривается слева направо. Разделителями
считаются пробел и табуляция. Для каждого слова запоминаются его начало
и конец; слова нумеруются с единицы. В результат переносятся все слова,
кроме $k$-го, между словами ставится ровно один пробел. Если слов меньше
$k$, строка выводится без изменений.

В примере `one two three` при $k = 2$ получается `one three`.

#{
  show figure.where(kind: "listing"): set block(breakable: true)
  listing(read("../1/main.c"), caption: [Программа к заданию № 1], size: 0.62em)
}

#terminal("/home/report/assets/term.json", n: 1, caption: [Результаты выполнения задания № 1])

#pagebreak()

#heading(numbering: none, outlined: false)[Задание № 2]

*Описание задания.* Дан символ $C$ и строки $S$, $S_0$. После каждого
вхождения $C$ в строку $S$ вставить строку $S_0$.

*Ход решения.* Сначала считается число вхождений $C$ в $S$. Затем
выделяется ровно `len(S) + count * len(S0) + 1` байт. Строка $S$
переписывается посимвольно; после каждого совпадения с $C$ в результат
дописывается $S_0$. В примере `abcabc` с $C = a$ и $S_0 = X$ получается
`aXbcaXbc`.

#{
  show figure.where(kind: "listing"): set block(breakable: true)
  listing(read("../2/main.c"), caption: [Программа к заданию № 2], size: 0.62em)
}

#terminal("/home/report/assets/term.json", n: 2, caption: [Результаты выполнения задания № 2])

#pagebreak()

#heading(numbering: none, outlined: false)[Задание № 3]

*Описание задания.* Отсортировать методом вставок массив строк по
убыванию длины самого длинного слова в каждой строке.

*Ход решения.* Массив строк хранится как `char **`: под массив указателей
и под каждую строку память выделяется отдельно. Функция `longest_word_len`
проходит строку и находит максимальную длину слова, разделителями считаются
пробел и табуляция. Сортировка вставками переставляет указатели, а не
копирует строки; при равной длине строки сравниваются по алфавиту. В примере
`aa bb`, `hello`, `cat` после сортировки идут `hello`, `cat`, `aa bb`.

#{
  show figure.where(kind: "listing"): set block(breakable: true)
  listing(read("../3/main.c"), caption: [Программа к заданию № 3], size: 0.62em)
}

#terminal("/home/report/assets/term.json", n: 3, caption: [Результаты выполнения задания № 3])
