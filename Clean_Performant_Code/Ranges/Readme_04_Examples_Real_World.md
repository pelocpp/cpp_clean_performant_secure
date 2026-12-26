# Einige &bdquo;Real-World&rdquo;-Beispiele

[Zurück](Readme_Ranges.md)

---

[Quellcode](Ranges_04_Examples_Real_World.cpp)

---

## Das Filter-Map-Reduce Pattern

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

## Konvertierung Binär nach Dezimal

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

## CSV-Dateien (*Comma-Separated Values*) 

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

  * Zerlegene Sie eine CSV-Datei mit diesem Inhalt in einzelne Zeilen und extrahieren Sie jeweils den Namen und den Score-Wert an der dritten Stelle.
  Welcher Person hat den größten Score-Wert?

  
*Ausgabe*:

```
Best: Anna (98)
```

---

## Literaturhinweise

Gute Beispiele zu Ranges und Views findet man unter

&bdquo;[Range-v3 practical examples](https://www.walletfox.com/course/examples_range_v3.php/)&rdquo;

und unter

&bdquo;[A little bit of code &ndash; C++20 Ranges](https://itnext.io/a-little-bit-of-code-c-20-ranges-c6a6f7eae401/)&rdquo;

---

[Zurück](Readme_Ranges.md)

---
