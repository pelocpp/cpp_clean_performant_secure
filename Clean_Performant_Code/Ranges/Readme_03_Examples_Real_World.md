# &bdquo;Real-World&rdquo;-Beispiele

---

[Zurück](Readme_Ranges.md)

---

## Inhalt

  * [`std::variant`-Objekte mit unterschiedlichem Inhalt](#link1)
  * [`std::unordered_map` und eine Transformation](#link2)
  * [*Trimming* von Zeichenketten](#link3)
  * [Das Filter-Map-Reduce Pattern](#link4)
  * [Konvertierung Binär nach Dezimal](#link5)
  * [CSV-Dateien (*Comma-Separated Values*)](#link6)
  * [Anzahl der Teilzeichenketten einer Zeichenkette](#link7)
  * [Umwandlung ganzer Zahlen in eine römische Zahl](#link8)
  * [Kalender für ein gegebenes Jahr](#link9)
  * [Literaturhinweise](#link9)

---

[Quellcode](Ranges_04_Examples_Real_World.cpp)

---

## `std::variant`-Objekte mit unterschiedlichem Inhalt <a name="link1"></a>

Wir beenden unsere *Ranges*-Betrachtungen mit einigen Beispielen.
Wir starten mit einem Beispiel zur Klasse `std::variant`:
Diese benutzen wir, um einen Vektor mit Zahlen und Zeichenfolgen zu erzeugen (`std::variant<int, std::string>`).
Nun wollen wir die Zeichenfolgen mit `std::views::filter` herausfiltern:

*Beispiel*:

```cpp
01: std::vector<std::variant<int, std::string>> mixedData = { 
02:     1, 2, "three", 4, "five", "six" 
03: };
04: 
05: auto someVariants = mixedData
06:     | std::views::filter([](const auto& var) { return std::holds_alternative<std::string>(var); }
07: );
08:         
09: // someVariants is a (limited) range of std::variant<int, std::string> elements, 
10: // so std::println doesn't work
11: for (const auto& str : someVariants) {
12:     std::print("{} ", std::get<std::string>(str));
13: }
14: std::println();
```

*Ausgabe*:

```
three five six
```

---

## `std::unordered_map` und eine Transformation <a name="link2"></a>

Das Transformieren von Elementen eines Bereichs erfordert nicht unbedingt,
dass der resultierende Bereich Elemente desselben Typs enthält.
Man kann Elementen Elemente eines anderen Typs zuordnen.

*Beispiel*:

```cpp
01: std::vector<int> numbers{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
02: 
03: std::unordered_map<int, std::string> map {
04:     { 1, "one"   },
05:     { 2, "two"   },
06:     { 3, "three" },
07:     { 4, "four"  },
08:     { 5, "five"  }
09: };
10: 
11: auto result = numbers
12:     | std::views::filter([](auto n) { return n <= 5; })
13:     | std::views::transform([&](auto n) { return map[n]; });
14: 
15: std::println("{} ", result);

```

*Ausgabe*:

```
["one", "two", "three", "four", "five"]
```

---

## *Trimming* von Zeichenketten <a name="link3"></a>

In diesem Beispiel betrachen wir Zeichenketten.
Mit einer Funktion `trimAlphaToLower` wollen wir nicht-alphabetische Zeichen am Anfang und Ende entfernen.
Also eine Zeichenkette `123Hello456` ist in die Zeichenkette `hello` umzuwandeln.


*Beispiel*:

```cpp
01: auto trimToWord = [](const auto& word) {
02: 
03:     auto notIsAlpha = [] (unsigned char ch) {
04:         return !std::isalpha(ch);
05:     };
06: 
07:     auto toLower = [] (unsigned char ch) {
08:         return static_cast<char>(std::tolower(ch));
09:     };
10: 
11:     auto view = std::views::all(word)
12:         | std::views::drop_while(notIsAlpha)
13:         | std::views::reverse
14:         | std::views::drop_while(notIsAlpha)
15:         | std::views::reverse
16:         | std::views::transform(toLower);
17: 
18:     return std::string{ view.begin(), view.end() };
19: };
20: 
21: std::string word{ "123HELLO456" };
22: std::println("Word: {}", word);
23: 
24: word = trimToWord(word);
25: std::println("Word: {}", word);
```

*Ausgabe*:

```
Word: 123HELLO456
Word: hello
```

---

## Das Filter-Map-Reduce Pattern <a name="link4"></a>

&bdquo;Filter-Map-Reduce&bdquo; beschreibt ein Pattern, bei dem eine Menge von Daten in einer Abfolge
von bestimmten Schritten verarbeitet wird. Dabei ist `reduce` eine andere Bezeichnung für `fold`.

Offensichtlich ist die Reihenfolge dabei wichtig:

  * *Filter*: Zunächst findet eine Filterung der Elemente aus einer bestimmten Menge von Elementen statt.
  * *Map*: Danach erfolgt eine Transformation der noch vorhandenen Elemente in einen neuen Datentyp.
  * *Reduce*: Schließlich wird das Zwischenergebnis, eine modifizierte Teilmenge der Ausgangsmenge, auf ein Endergebnis reduziert.

Wir betrachten das Muster am Beispiel einer Buchhandlung.
Dabei soll ein Buch aus folgenden Informationen bestehen:

```cpp
struct Book {
    std::string m_title;
    std::string m_author;
    int m_year;
    double m_price;
};
```

Legen Sie eine Reihe von Büchern in einem STL-Container Ihrer Wahl ab.
Es wäre von Vorteil, wenn einige Bücher vor 1990 und einige andere danach erschienen sind.
Setzen Sie das Pattern an Hand folgender Fragestellung um:

&bdquo;Wie lauten die Titel aller Bücher, die nach 1990 erschienen sind?&rdquo;

*Beispiel*:

```cpp
// testing 'Filter-Map-Reduce' Pattern
struct Book {
    std::string m_title;
    std::string m_author;
    int m_year;
    double m_price;
};

std::list<Book> books {
    {"C", "Dennis Ritchie", 1972, 11.99 } ,
    {"Java", "James Gosling", 1995, 19.99 },
    {"C++", "Bjarne Stroustrup", 1985, 20.00 },
    {"C#", "Anders Hejlsberg", 2000, 29.99 }
};

// your implementation ...

std::println("Result: {}", result);
```

*Ausgabe*:

```
Java, C#
```

---

## Konvertierung Binär nach Dezimal <a name="link5"></a>

Die Konvertierung einer binären Zahl in ihre dezimale Darstellung 
kann man auch mit der &bdquo;*Ranges*&rdquo;-Bibliothek in C++ 20 lösen &ndash;
wenngleich der Lerneffekt hier im Vordergrund steht.

Wir legen zu Grunde, dass die Ziffern der Binärdarstellung in einem Bereich vorliegen.
Um die nachfolgenden Erläuterungen an einem Beispiel festzumachen, wollen wir die binäre Zahl `1110` betrachten:

  * Kehren Sie die anfängliche Binärdarstellung mithilfe von `std::views::reverse` um (im Beispiel erhalten Sie `[0, 1, 1, 1]`).
    Dadurch können wir mit der Potenz 2<sup>0</sup> beginnen.
  * Generieren Sie den Bereich `[0, 1, 2, 3]` mithilfe von `std::views::iota`.
  * Verwenden Sie `std::views::transform` und den Shift-Operator, um `[0, 1, 2, 3]` in
    <code>[2<sup>0</sup>, 2<sup>1</sup>, 2<sup>2</sup>, 2<sup>3</sup>]</code> umzuwandeln.
  * Verwenden Sie nun `std::views::zip_transform`, um den umgekehrten Binärbereich `[0, 1, 1, 1]` mit
    den Zweierpotenzen `[1, 2, 4, 8]` zu multiplizieren und `std::ranges::fold_left`, um deren Summe zu berechnen.

---

## CSV-Dateien (*Comma-Separated Values*) <a name="link6"></a>

CSV-Dateien (*Comma-Separated Values*) sind eine einfache Textdateien für Tabellendaten,
in der Datensätze zeilenweise stehen und Spalten durch Trennzeichen wie ein Komma (`,`) voneinander abgegrenzt sind,
zum Beispiel

```
id,name,score
101,Jack,95
102,Anton,82
103,Clive,91
104,Anna,98
105,Tom,87
```

  * Zerlegene Sie eine CSV-Datei mit diesem Inhalt in einzelne Zeilen und extrahieren Sie den Namen.
  Als Ausgabe ist eine nummerierte Liste mit den Namen auszugeben:

  
*Ausgabe*:

```
Row 0: Jack
Row 1: Anton
Row 2: Clive
Row 3: Anna
Row 4: Tom
```

  * Zerlegene Sie eine CSV-Datei mit diesem Inhalt in einzelne Zeilen und extrahieren Sie jeweils den Namen und den Score-Wert (an der dritten Stelle).
  Welcher Person hat den größten Score-Wert?

  
*Ausgabe*:

```
Best: Anna (98)
```

---

## Anzahl der Teilzeichenketten einer Zeichenkette <a name="link7"></a>

Bestimmen Sie die Anzahl der Teilzeichenketten (Wörter) in einer Zeichenkette.

```cpp
std::string_view text{ "The quick brown fox jumps over the lazy dog" };

// your implementation ...

std::println("{}", count);
```

---

## Umwandlung ganzer Zahlen in eine römische Zahl <a name="link8"></a>

Schreiben Sie eine Funktion `toRoman`, die eine ganze Zahl (`int value`) mit einem *Greedy-Algorithmus* (gierigen Algorithmus) in eine römische Zahl umwandelt.

---

## Kalender für ein gegebenes Jahr <a name="link9"></a>

Diese Aufgabe besteht darin, ein Programm zu schreiben, das den Kalender für ein gegebenes Jahr ausgibt.

Das Beispiel dient mehr zu Demonstrations- und Lernzwecken. In einem *Production-Quality* Programm würde man das Problem sicherlich anders umsetzen.


*Ausgabe*:

```
Enter year: 2026

January
 Sun Mon Tue Wed Thu Fri Sat
                   1   2   3
   4   5   6   7   8   9  10
  11  12  13  14  15  16  17
  18  19  20  21  22  23  24
  25  26  27  28  29  30  31

February
 Sun Mon Tue Wed Thu Fri Sat
   1   2   3   4   5   6   7
   8   9  10  11  12  13  14
  15  16  17  18  19  20  21
  22  23  24  25  26  27  28

March
 Sun Mon Tue Wed Thu Fri Sat
   1   2   3   4   5   6   7
   8   9  10  11  12  13  14
  15  16  17  18  19  20  21
  22  23  24  25  26  27  28
  29  30  31

April
 Sun Mon Tue Wed Thu Fri Sat
               1   2   3   4
   5   6   7   8   9  10  11
  12  13  14  15  16  17  18
  19  20  21  22  23  24  25
  26  27  28  29  30

May
 Sun Mon Tue Wed Thu Fri Sat
                       1   2
   3   4   5   6   7   8   9
  10  11  12  13  14  15  16
  17  18  19  20  21  22  23
  24  25  26  27  28  29  30
  31

June
 Sun Mon Tue Wed Thu Fri Sat
       1   2   3   4   5   6
   7   8   9  10  11  12  13
  14  15  16  17  18  19  20
  21  22  23  24  25  26  27
  28  29  30

July
 Sun Mon Tue Wed Thu Fri Sat
               1   2   3   4
   5   6   7   8   9  10  11
  12  13  14  15  16  17  18
  19  20  21  22  23  24  25
  26  27  28  29  30  31

August
 Sun Mon Tue Wed Thu Fri Sat
                           1
   2   3   4   5   6   7   8
   9  10  11  12  13  14  15
  16  17  18  19  20  21  22
  23  24  25  26  27  28  29
  30  31

September
 Sun Mon Tue Wed Thu Fri Sat
           1   2   3   4   5
   6   7   8   9  10  11  12
  13  14  15  16  17  18  19
  20  21  22  23  24  25  26
  27  28  29  30

October
 Sun Mon Tue Wed Thu Fri Sat
                   1   2   3
   4   5   6   7   8   9  10
  11  12  13  14  15  16  17
  18  19  20  21  22  23  24
  25  26  27  28  29  30  31

November
 Sun Mon Tue Wed Thu Fri Sat
   1   2   3   4   5   6   7
   8   9  10  11  12  13  14
  15  16  17  18  19  20  21
  22  23  24  25  26  27  28
  29  30

December
 Sun Mon Tue Wed Thu Fri Sat
           1   2   3   4   5
   6   7   8   9  10  11  12
  13  14  15  16  17  18  19
  20  21  22  23  24  25  26
  27  28  29  30  31
```

---

## Literaturhinweise <a name="link10"></a>

Gute Beispiele zu Ranges und Views findet man unter

&bdquo;[Range-v3 practical examples](https://www.walletfox.com/course/examples_range_v3.php/)&rdquo;

und unter

&bdquo;[A little bit of code &ndash; C++20 Ranges](https://itnext.io/a-little-bit-of-code-c-20-ranges-c6a6f7eae401/)&rdquo;

---

[Zurück](Readme_Ranges.md)

---
