# Die Bibliothek `std::ranges` im Überblick

[Zurück &bdquo;*Clean Code*&rdquo;](../Clean_Code/Readme_Clean_Code.md)

[Zurück &bdquo;*Performanz und Optimierung*&rdquo;](../Performance_Optimization/Readme_Performance_Optimization.md)

---

## Inhalt

  * [Allgemeines](#link)
  * [Was ist ein *Range*](#link)
  * [*Ranges* versus traditionelle Iteratoren im Vergleich](#link)
  * [Ranges und Concepts (Bereiche und Konzepte)](#link)
  * [Bereichsadaptoren (*Range Adaptors*) und Ansichten (*Views*)](#link)
  * [Alternative Syntax für Ansichten](#link)
  * [Pipelines von Bereichen und Ansichten](#link)
  * [Ansichten können auf einen Bereich auch schreibend zugreifen](#link)
  * [*Lazy Evaluation* (*Lazy* Auswertung)](#link)
  * [*Eager Evaluation* (*Gierige* Auswertung)](#link)
  * [Begrenzte vs. unbegrenzte (unendliche) Ranges](#link10)
  * [Projektionen (*Projections*)](#link12)
  * [Sentinels](#link13)
  * [*Dangling Iterators* / *Borrowed Iterators* ](#link14)
  * [`std::map`: Views für Schlüssel und Werte von Assoziativ-Containern](#link15)
  * [`std::views::common`](#link16)
  * [Das Trio `std::all_of`, `std::any_of` und `std::none_of`](#link17)
  * [Erstes Beispiel: `std::variant`](#link18)
  * [Zweites Beispiel: `std::unordered_map`](#link19)
  * [Drittes Beispiel: *Trimming* von Zeichenketten](#link20)
  * [Viertes Beispiel: Ein Zeitvergleich](#link21)
  * [Literatur](#link22)

---

#### Quellcode

[*Ranges.cpp*](Ranges.cpp)<br />

---

## Allgemeines <a name="link1"></a>

Wir geben in diesem Tutorial keinen vollständigen Überblick über die `std::ranges` Bibliothek:
Es sollen vielmehr einige erste Beispiele für einen Neueinsteiger in *Modern C++* gegeben werden.

Erfahren Sie, wie Sie `std::ranges` für besser lesbaren und effizienteren Code nutzen können,
also für *Clean Code*.

---

## Was ist ein *Range* <a name="link2"></a>

Ein *Range* (*Bereich*) ist ein Konzept, das die Anforderungen an einen Typ definiert,
der eine Iteration über seine Elemente zulässt:

```cpp
template<class T>
concept range = requires(T& t) {
    std::ranges::begin(t);  // iterator to the first element
    std::ranges::end(t);    // end marker ("sentinel")
};
```

  * Ein gültiger Bereich stellt zwei Methoden bereit: `begin()` und `end()`.

  * Im Gegensatz zur Definition des Iteratoren-Konzepts in C++ müssen die Rückgabetypen
  dieser beiden Methoden nicht identisch sein, dazu aber später mehr.

*Beispiele*:<br />
`std::array`, `std::vector`, `std::string_view`, `std::span`, Array im C-Stil usw.

Jeder STL-Container ist ein Bereich, aber nicht jeder Bereich ist ein STL-Container.
Ein Container besitzt seine Elemente und speichert sie.
Ein Bereich verspricht lediglich, dass man sie durchlaufen kann.

Die interessante neue Art von &bdquo;Range&rdquo; (Bereich) ist die &bdquo;View&rdquo; (Ansicht):
eine leichtgewichtige &bdquo;Range&rdquo;, die üblicherweise lediglich auf Elemente verweist oder diese generiert
und ihre Arbeit &bdquo;lazy&rdquo; (verzögert) verrichtet, dazu später wiederum mehr.

Voraussetzungen zum Gebrauch der Bibliothek:
 
```cpp
#include <ranges>
```
Die Datentypen der `std::ranges`-Bibliothek liegen im Namensraum `std::ranges`.

---

## *Ranges* versus traditionelle Iteratoren im Vergleich <a name="link3"></a>

Traditionelle STL-Algorithmen verwenden Iteratorenpaare zur Bezeichnung von Bereichen.

Dies kann fehleranfällig sein und ist darüber hinaus etwas &bdquo;*geschwätzig*&rdquo; (&bdquo;*verbose*&rdquo;).

*Beispiel*:

```cpp
01: std::vector<int> numbers{ 1, 4, 2, 7, 9, 3, 5 };
02: 
03: std::sort(
04:     numbers.begin(), 
05:     numbers.end()
06: );
```

*Beispiel*:

```cpp
01: std::vector<int> numbers{ 1, 4, 2, 7, 9, 3, 5 };
02:
03: std::ranges::sort(numbers);
```

---

## Ranges und Concepts (Bereiche und Konzepte) <a name="link4"></a>

Der Gebrauch von *Range Concepts* trägt dazu bei, bessere und verständlichere Fehlermeldungen zu generieren.
Die Fehlermeldungen, die bei klassischem C++ und der STL erscheinen,
sind manchmal absolut unverständlich und sie treten vor allem in Dateien in Erscheinung,
die korrekt sind. Der Fehler wäre im Regelfall in der Nähe der Template Instanziierungen zu suchen,
was für einen C++ Compiler zunächst einmal nicht die Fehlerursache ist.
Das **reagierende** Verhalten im Falle von Fehlern tritt an anderen Stellen zu Tage.

Bei Gebrauch von *Range Concepts* haben wir es mit einem **proaktiven** Verhalten zu tun:
Es wird die Stelle der Template Instanziierung in Übereinstimmung mit dem Concept analysiert,
im Fehlerfall erfolgt die Fehlermeldung an der Stelle des Fehlers.

*Beispiel*:

```cpp
01: std::list<int> numbers{ 5, 6, 1, 3, 7 };
02: 
03: std::sort(
04:     numbers.begin(),
05:     numbers.end()
06: );
```

Die Fehlermeldung lautet

```
binary '-':
'const std::_List_unchecked_iterator<std::_List_val<std::_List_simple_types<_Ty>>>'
does not define this operator or a conversion to a type acceptable to the predefined operator
```

und sie wird aus der Datei *algorithm.h* in Zeile 8244 gemeldet!

*Beispiel*:

```cpp
01: std::list<int> numbers{ 5, 6, 1, 3, 7 };
02: std::ranges::sort(numbers);
```

Die Fehlermeldung lautet nun

```
   20 |         std::ranges::sort(numbers);
      |         ~~~~~~~~~~~~~~~~~^~~~~~~~~
      |     note:   'std::random_access_iterator_tag' is not a base of 'std::bidirectional_iterator_tag'
      |     concept derived_from = __is_base_of(_Base, _Derived)
      | 
```

Dieses Mal finden wir die Zeilennummer 20 und die korrekte Zuordnung zur Quelldatei vor.

---

## Bereichsadaptoren (*Range Adaptors*) und Ansichten (*Views*) <a name="link"></a>

Um mit Bereichen (*Ranges*) zu arbeiten, führt die Ranges Bibliothek das Konzept der &bdquo;Views&rdquo; (Ansichten) ein.
&bdquo;Views&rdquo; sind so genannte *Lightweight Ranges* (*leichtgewichtige Bereiche*),
die sich kostengünstig erstellen sowie kopieren oder verschieben lassen.

  * Ansichten besitzen *non-owning* (nicht besitzende) Referenzen der Daten.

  * Ansichten können über die Elemente eines Bereichs iterieren
   und dabei die Daten transformieren oder filtern.

  * Ansichten benötigen eine konstante Zeitkomplexität zum Kopieren, Verschieben oder Zuweisen von Ansichten.

Ansichten werden üblicherweise dazu verwendet, eine Teilmenge der Elemente eines
zugrunde liegenden Bereichs &ndash; gegebenenfalls nach einer optionalen Transformation &ndash; ad hoc zu verarbeiten.
So lässt sich beispielsweise eine Ansicht nutzen, um lediglich über die ersten drei Elemente eines Bereichs zu iterieren:

```cpp
01: std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };
02: 
03: for (auto n : std::views::take(numbers, 3)) {      // Range Adaptor
04:     std::print("{} ", n);
05: }
```

*Ausgabe*:

```
1 2 3
```

Bereichsadaptoren sind Hilfsobjekte (Funktionsobjekte), die Views erstellen.
Im letzten Beispiel ist `std::views::take` ein Bereichsadaptor, der eine View erstellt, die auf dem übergebenen Range `numbers` operiert.

`take()` erzeugt in diesem Fall eine View auf die ersten 3 Elemente eines übergebenen Bereichs. Mit

```
std::views::take(numbers, 3)
```

erhalten wir also eine View auf `numbers`, die mit dem dritten Element endet
(oder mit dem letzten Element, falls weniger als drei Elemente vorhanden sind).

Zusammen mit `std::println` kann man das letzte Beispiel noch kompakter erstellen:

```
std::println("{}", std::views::take(numbers, 3));
```

Im Namensraum `std::views` werden verschiedene Range-Adaptoren und -Fabriken zur Erstellung von &bdquo;Views&rdquo; bereitgestellt,
wie beispielsweise `std::views::filter` , `std::views::transform` und `std::views::take`.

Die so erzeugten Views bieten die übliche Schnittstelle für Bereiche:
Mit `begin()`, `end()` und dem Operator `++` kann man über die Elemente iterieren,
während der Operator `*` den Zugriff auf die jeweiligen Werte ermöglicht.

---

## Alternative Syntax für Ansichten <a name="link"></a>

Es gibt eine alternative Syntax für den Aufruf von Range-Adaptoren,
die auf einem als einzelnes Argument übergebenen Range operieren:

```cpp
01: std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };
02: 
03: for (auto n : numbers | std::views::take(3)) {
04:     std::print("{} ", n);
05: }
```

Beide Formen sind gleichwertig. Die Pipeline-Syntax macht es jedoch komfortabler,
eine Abfolge von Views auf einem Bereich zu erstellen,
hierzu gleich noch mehr.

**Bemerkung**:<br />
Es gibt zwei Schreibweisen für die Erzeugung eines `std::ranges::take_view`-Objekts (View),
die möglicherweise Verwirrung stiften können:

```cpp
01: std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };
02: 
03: // Range Adaptor Closure Object
04: std::println("{}", std::views::take(numbers, 3));           // Factory / Range Adaptor
05: 
06: // Creating 'std::ranges::take_view' explicitely
07: std::println("{}", std::ranges::take_view{ numbers, 3 });   // Constructor
```

Beide Varianten führen exakt zum gleichen Ergebnis und Verhalten:
Es wird jeweils ein `std::ranges::take_view`-Objekt erzeugt und die Ausgabe ist `1 2 3`.

Der Unterschied liegt darin, wie das Objekt erzeugt wird &ndash; und welche Vorteile `std::views::take` in komplexeren Szenarien bietet.
Hier sind die Unterschiede im Detail:

#### Funktionsobjekt vs. Klassentemplate

  * `std::views::take`<br />Das ist ein globales Funktionsobjekt, das so genannte *Range Adaptor Closure Object* (*Customization Point Object*).
	 Wenn man es aufruft, entscheidet es intelligent, was die beste Rückgabe ist.
  * `std::ranges::take_view`<br />Das ist die eigentliche Klasse des View-Typs (ein Klassentemplate). Hier ruft man direkt den Konstruktor auf.

Wir machen die Beobachtung, dass Views normalerweise nicht mit ihren Konstruktoren,
sondern durch *Range Adaptoren* (Bereichsadaptoren) erstellt werden. 
Hierfür sprechen einige Gründe.

##### 1. Optimierungen durch Range Adaptoren

In der Regel sollte man die vorhandenen Bereichsadaptoren verwenden, um Views zu erstellen und zu initialisieren.
Sie sind einfacher zu handhaben, agieren oft &bdquo;intelligenter&rdquo; und bieten unter Umständen Optimierungen.
So könnte beispielsweise `take()` lediglich einen `std::string_view` zurückgeben,
falls es sich bei dem übergebenen Bereich bereits um einen `std::string_view` handelt:

  * Leeres Range-Objekt:<br />`std::views::take(std::views::empty<int>, 3)` gibt einfach wieder `std::views::empty<int>` zurück.
  * `std::span` oder `std::string_view`:<br />Wenn man `std::views::take` auf ein `std::span`-Objekt anwendet,
	gibt es direkt einen gekürztes `std::span`-Objekt zurück (z. B. via `.subspan(0, n)`),
	anstatt es unnötig in ein `take_view`-Objekt einzupacken.
  * Verschachtelung:<br />`std::views::take(std::views::take(numbers, 5), 3)` wird direkt zu einem einzigen `take_view` mit der Länge 3 vereinfacht, statt zwei Objekte ineinander zu schachteln.
    Die endgültige Länge ist hier tatsächlich 3 bzw. allgemein das Minimum beider Werte, also `std::min(5, 3)`.

`std::ranges::take_view{ numbers, 3 }` hingegen erzwingt immer die Erstellung einer `take_view`-Instanz &ndash; ohne diese Optimierungen.

##### 2. Unterstützung für den Pipe-Operator (`|`)

Nur `std::views::take` funktioniert als *Range Adaptor Closure Object* mit dem Pipe-Operator,
was das Verketten von Operationen deutlich lesbarer macht:

```cpp
auto result = numbers | std::views::filter(...) | std::views::take(3);
```

Mit `std::ranges::take_view` ist diese Schreibweise nicht möglich.

In normalen Code sollte man fast immer `std::views::take` (bzw. die Pipe-Syntax `numbers | std::views::take(3)`) verwenden,
da es lesbarer ist, sich verketten lässt und unter der Haube oft effizientere Typen erzeugt.

| Merkmal | `std::views::take(r, n)` | `std::ranges::take_view{r, n}` |
| :- | :- | :- |
| Art | Funktionsobjekt (Range Adaptor) | Klassentemplate (View-Typ) |
| Typ-Optimierung | Ja (gibt oft flachere Typen zurück) | Nein (erzeugt immer ein `take_view`-Objekt) |
| Pipe-Syntax (`\|`) | Ja | Nein |
| Empfehlung | Standardnotation im Alltag | Nur nötig, wenn explizit der Typ `take_view` verlangt wird |

*Tabelle* 1: Vergleich von `std::views::take(r, n)` und `std::ranges::take_view{r, n}`.

---

## Pipelines von Bereichen und Ansichten <a name="link"></a>

Da es sich bei einer Ansicht um einen Bereich handelt,
kann man eine Ansicht als Argument für eine andere Ansicht verwenden,
um eine Verkettung zu ermöglichen.

Das Beispiel

```cpp
01: std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };
02:     
03: // creating view explicitely
04: auto view = std::ranges::take_view{ numbers, 3 };
05:     
06: std::println("{}", view);
```

sieht mit Bereichsadaptoren so aus:

```cpp
01: std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };
02: 
03: // creating view with pipeline notation
04: auto view = numbers | std::views::take(3);
05: 
06: std::println("{}", view);
```

*Ausgabe*:

```
[1, 2, 3]
```

Ein weiteres Beispiel:

```cpp
01: std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };
02: 
03: auto view = numbers
04:     | std::views::filter([](auto n) { return n % 2 == 0; })
05:     | std::views::transform([](auto n) { return n * 2; });
06: 
07: std::println("{}", view);
```

*Ausgabe*:

```
[4, 8, 12]
```

Und noch ein etwas komplexeres Beispiel:

```cpp
01: std::vector<int> numbers = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
02: 
03: auto view = numbers
04:     | std::views::filter([](auto n) { return n % 3 == 0; })
05:     | std::views::transform([](auto n) { return n * n; })
06:     | std::views::take(3)
07:     | std::views::reverse;
08: 
09: std::println("{}", view);
```

*Ausgabe*:

```
[81, 36, 9]
```

Syntaktisch gesehen könnte man das letzte Beispiel auch ohne Pipe-Operator formulieren.
Diese Schreibweise ist nicht nachahmenswert,
die übermäßige Verschachtelung führt zu Lesbarkeits- und Wartungsproblemen:

*Beispiel*:


```cpp
01: std::vector<int> numbers = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
02: 
03: // because a view is a range, we can use a view as an argument of another view
04: auto view =
05:     std::views::reverse(
06:         std::views::take(
07:             std::views::transform(
08:                 std::views::filter(numbers, [](auto n) { return n % 3 == 0; }),
09:                 [](auto n) { return n * n; }
10:             ),
11:             3
12:         )
13:     );
14: 
15: std::println("{}", view);
```

---

## Ansichten können auf einen Bereich auch schreibend zugreifen <a name="link8"></a>

Ansichten haben üblicherweise Referenzsemantik.
Das bedeutet, dass Ansichten prinzipiell sowohl zum Lesen als auch zum Schreiben verwendet werden können.

  * Werden Elemente des referenzierten Bereichs geändert, so wurden die Elemente der Ansicht geändert.
  * Werden Elemente der Ansicht geändert, so wurden die Elemente des referenzierten Bereichs geändert.

Es folgen vier Beispiele zu diesem Thema:

```cpp
01: void test_01()
02: {
03:     std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };
04: 
05:     auto view = numbers | std::views::transform([](auto& n) { n *= 2; return n; });
06: 
07:     // simple traversal to trigger execution of the view with the help of 'std::println'
08:     std::println("{}", view);
09: }
10: 
11: void test_02 ()
12: {
13:     std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };
14: 
15:     auto view = numbers | std::views::transform([](auto& n) { n *= 2; return n; });
16: 
17:     // simple traversal to trigger execution of the view with the help of 'std::ranges::for_each'
18:     std::ranges::for_each(
19:         view,
20:         [](auto) {}     // second parameter needed - no-op Lambda
21:     );
22: 
23:     std::println("{}", numbers);
24: }
25: 
26: void test_03()
27: {
28:     std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };
29: 
30:     // better implementation - but no view used
31:     std::ranges::for_each(
32:         numbers,
33:         [](auto& n) { n *= 2; return n; }
34:     );
35: 
36:     std::println("{}", numbers);
37: }
38: 
39: void test_04()
40: {
41:     std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };
42: 
43:     auto view = numbers | std::views::transform([](auto n) { return n * 2; });
44: 
45:     std::ranges::copy(
46:         view,
47:         numbers.begin()        // overwrites numbers directly
48:     );
49: 
50:     std::println("{}", numbers);
51: }
```

Ausgabe:

```
[2, 4, 6, 8, 10, 12]
[2, 4, 6, 8, 10, 12]
[2, 4, 6, 8, 10, 12]
[2, 4, 6, 8, 10, 12]
```

---

## *Lazy Evaluation* (*Lazy* Auswertung) <a name="link8"></a>

Wir halten in Bezug auf Ansichten fest:

  * Eine Ansicht ist lediglich die Beschreibung einer Verarbeitung.

  * Die Verarbeitung findet nicht statt, wenn man die Ansicht definiert.

  * Die eigentliche Verarbeitung wird Element für Element ausgeführt, wenn ein Wert *angefordert* wird.

*Beispiel*:

```cpp
01: auto lazySquares = std::views::iota(1, 10)
02:     | std::views::transform([](auto i) { return i * i; });
03: 
04: for (auto n : lazySquares) {
05:     std::print("{} ", n);     // squares are calculated here
06: }
```

*Ausgabe*:

```
1 4 9 16 25 36 49 64 81
```

oder noch kürzer:

```cpp
01: auto lazySquares = std::views::iota(1, 10)
02:     | std::views::transform([](auto i) { return i * i; });
03: 
04: std::println("{}", lazySquares);    // squares are calculated here
```

*Ausgabe*:

```
[1, 4, 9, 16, 25, 36, 49, 64, 81]
```

Ein weiteres Beispiel zur Berechnung von Primzahlen:

```cpp
01: bool isPrime(int num)
02: {
03:     if (num < 2) return false;
04:     if (num == 2) return true;
05:     if (num % 2 == 0) return false;
06: 
07:     for (int i = 3; i <= num / i; i += 2) {
08:         if (num % i == 0) {
09:             return false;
10:         }
11:     }
12: 
13:     return true;
14: }
15: 
16: void test()
17: {
18:     // filter the numbers to keep only prime numbers and take the first 20
19:     auto primesView = std::views::iota(1'000'001)
20:         | std::views::filter(isPrime)
21:         | std::views::take(5);
22: 
23:     std::println("{}", primesView);     // prime numbers are calculated here
24: }
```

*Ausgabe*:

```
[1000003, 1000033, 1000037, 1000039, 1000081]
```

---

## *Eager Evaluation* (*Gierige* Auswertung) <a name="link9"></a>

Ab C++ 23 gibt es mit `std::ranges::to` eine einfache Möglichkeit,
dass eine View *gierig* ausgewertet wird und das Ergebnis in einem Container gespeichert wird.

`std::ranges::to` ist ein Klassentemplate, der Elementtyp kann infolgedessen weggelassen werden
und wird dann mithilfe von CTAD (*Class Template Argument Deduction*) entsprechend dem Elementtyp der View abgeleitet.


*Beispiel*:

```cpp
01: auto squares = std::views::iota(1, 10)
02:     | std::views::transform([](auto i) { return i * i; })
03:     | std::ranges::to<std::vector>();
04: 
05: for (auto n : squares) {
06:     std::print("{} ", n);
07: }
```

*Ausgabe*:

```
[1, 4, 9, 16, 25, 36, 49, 64, 81]
```

Ein zweites Beispiel:

```cpp
01: std::string_view str{ "hello world" };
02: 
03: auto upper = str
04:     | std::views::transform([](char c) { return std::toupper(c); })
05:     | std::ranges::to<std::string>();
06: 
07: std::println("{} ", upper);
```

*Ausgabe*:

```
HELLO WORLD
```

---

## Begrenzte vs. unbegrenzte (unendliche) Ranges <a name="link10"></a>

`std::views::iota` kann als eine *Range-Factory* angesehen werden,
die eine Sequenz von Elementen generiert, indem sie einen Anfangswert wiederholt inkrementiert.

Die Sequenz kann entweder begrenzt oder unbegrenzt (unendlich) sein.

`std::views::iota(10)` ist eine *lazy* View. Sie erzeugt nur dann einen neuen Wert,
wenn dieser angefordert wird.


*Beispiel*:

```cpp
01: // use bounded std::views::iota with begin and end value
02: std::println("{} ", std::views::iota(0, 10));
03: 
04: // use infinite std::views::iota in combination with std::views::take
05: std::println("{} ", std::views::iota(0) | std::views::take(10));
06: 
07: // use infinite std::views::iota in combination with std::views::take_while
08: std::println("{} ", std::views::iota(0) | std::views::take_while([](int y) { return y < 10; }));
```

*Ausgabe*:

```
[0, 1, 2, 3, 4, 5, 6, 7, 8, 9]
[0, 1, 2, 3, 4, 5, 6, 7, 8, 9]
[0, 1, 2, 3, 4, 5, 6, 7, 8, 9]
```

---

## Projektionen (*Projections*) <a name="link12"></a>

Viele bereichsbasierte Algorithmen haben einen so genannten *Projektionsparameter*,
  einen Rückruf, der jedes Element vor der Verarbeitung transformiert.


*Beispiel*:

```cpp
01: std::vector<int> numbers = { -8, 4, -6, -3, 2, -5, 10, 7, 1, -9 };
02: 
03: // using projection
04: std::ranges::sort(
05:     numbers,
06:     std::ranges::less{},                  // comparison
07:     [](auto n) { return std::abs(n); }    // projection
08: );
09: 
10: std::println("{}", numbers);
```


*Ausgabe*:

```
[1, 2, -3, 4, -5, -6, 7, -8, -9, 10]
```

*Beispiel*:

```cpp
01: std::vector<int> numbers = { -8, 4, -6, -3, 2, -5, 10, 7, 1, -9 };
02: 
03: // using defaulted projection with original value
04: std::ranges::sort(
05:     numbers,
06:     {},   // default: std::ranges::less comparison
07:     {}    // default: identity
08: );
09: 
10: std::println("{}", numbers);
```

*Ausgabe*:

```
[-9, -8, -6, -5, -3, 1, 2, 4, 7, 10]
```

*Beispiel*:

```cpp
01: struct Person
02: {
03:     std::string m_name{};
04:     std::size_t m_age{};
05: };
06: 
07: template <>
08: struct std::formatter<Person>
09: {
10:     constexpr auto parse(std::format_parse_context& ctx) {
11:         return ctx.begin();
12:     }
13: 
14:     auto format(const Person& person, auto& ctx) const {  // need std::formattable<Person, char> context
15:         return std::format_to(ctx.out(), "Name: {}, Age: {}", person.m_name, person.m_age);
16:     }
17: };
18: 
19: // sort struct by different fields
20: std::vector<Person> persons{
21:     { "Sepp",  35 },
22:     { "Hans",  45 },
23:     { "Anton", 40 },
24:     { "Joe",   20 },
25: };
26: 
27: // ascending by name
28: std::ranges::sort(
29:     persons,
30:     {}, 
31:     &Person::m_name
32: );  
33: 
34: std::println("{}", persons);
```

*Ausgabe*:

```
[Name: Anton, Age: 40, Name: Hans, Age: 45, Name: Joe, Age: 20, Name: Sepp, Age: 35]
[Name: Sepp, Age: 35, Name: Joe, Age: 20, Name: Hans, Age: 45, Name: Anton, Age: 40]
[Name: Joe, Age: 20, Name: Sepp, Age: 35, Name: Anton, Age: 40, Name: Hans, Age: 45]
[Name: Hans, Age: 45, Name: Anton, Age: 40, Name: Sepp, Age: 35, Name: Joe, Age: 20]
```

---

## Sentinels <a name="link13"></a>

*Sentinels* stellen das Ende eines Bereichs dar:

Beispiele für Sentinels in der Programmierung:

  * EOF als Ende eines Dateistreams
  * Der Nullterminator `\0` als Ende einer Zeichenfolge im C-Stil
  * `nullptr` als Ende einer verketteten Liste
  * `-1` als Ende einer Liste mit nicht-negativen Ganzzahlen
  * `\n` als Ende einer Zeile

Im Gegensatz zum traditionellen, iteratorenbasierten STL-Ansatz,
bei dem Anfang und Ende einer Sequenz (STL-Container) durch Iteratoren desselben Typs gekennzeichnet sind,
können der Typ des Sentinels und der des Anfangsiterators unterschiedlich sein.

Dieses Feature kann nützlich sein,
wenn das Ende der Sequenz ungewiss ist, bis es während der Iteration erreicht wird.


*Beispiel*:

```cpp
01: struct NegativeNumber
02: {
03:     bool operator== (std::input_iterator auto iter) const {
04:         return *iter < 0;
05:     }
06: };
07: 
08: void test()
09: {
10:     std::vector<int> numbers{ 1, 2, 3, -4, 5, 6 };
11: 
12:     std::ranges::transform(
13:         numbers.begin(),
14:         NegativeNumber{},   // <== sentinel
15:         numbers.begin(),
16:         [](auto n) { return n * n; }
17:     );
18: 
19:     std::println("{}", numbers);
20: }
```

*Ausgabe*:

```
[1, 4, 9, -4, 5, 6]
```

*Beispiel*:

```cpp
01: std::vector<int> numbers{ 1, 2, 3, -4, 5, 6 };
02: 
03: std::ranges::for_each(
04:     numbers.begin(),
05:     NegativeNumber{},     // <== sentinel
06:     [] (auto n) { std::print("{} ", n); }
07: );
08: 
09: std::println("{}", numbers);
```

*Ausgabe*:

```
1 2 3
```

*Beispiel*:

```cpp
01: std::vector<int> numbers{ 1, 2, 3, -4, 5, 6 };
02: 
03: auto range = std::ranges::subrange{
04:     numbers.begin(),
05:     NegativeNumber{}   // <== sentinel
06: };
07: 
08: std::println("{}", range);
```

*Ausgabe*:

```
[1, 2, 3]
```


*Beispiel*:

```cpp
01: struct TerminatingZero
02: {
03:     bool operator== (std::input_iterator auto iter) const {
04:         return *iter == '\0';
05:     }
06: };
07: 
08: void test()
09: {
10:     const char* str = "Hello, World!";
11: 
12:     std::ranges::for_each(
13:         str,
14:         TerminatingZero{},
15:         [] (char c) { std::print("{} ", c); }
16:     );
17: }
```


*Ausgabe*:

```
H e l l o ,   W o r l d !
```

---

## *Dangling Iterators* / *Borrowed Iterators*  <a name="link14"></a>

  * Wenn man einen temporären Bereich an einen Algorithmus übergibt, der einen Iterator zurückgibt,
  ist der zurückgegebene Iterator am Ende der Anweisung ungültig, da der Bereich zerstört wird.

  * Dieses Problem würde nicht auftreten, wenn man einen Bereich mit zwei Argumenten definiert (Anfang und Ende).

  * Die *Ranges* Bibliothek führt zu diesem Zweck das Konzept so genannter *Borrowed Iterators* ein.

  * Wenn der an einen Algorithmus übergebene Range ein temporäres Objekt ist,
  dann ist der Rückgabewert ein Objekt vom Typ `std::ranges::dangling`.

*Beispiel*:

```cpp
01: std::vector<int> getData()
02: {
03:     return std::vector<int> { 1, 2, 3, 4, 5 };
04: }
05: 
06: void test()
07: {
08:     auto pos = std::ranges::find( getData(), 123); 
09: 
10:     std::println("{} ", *pos);
11: }
```

Dieses Beispiel ist *nicht* übersetzungsfähig! Die Fehlermeldung lautet in etwa

```
Error: You cannot dereference an operand of type 'std::ranges::dangling'
```

  * Der Typ `std::ranges::dangling` stellt keinerlei Operationen bereit,
  man kann ihn in einem Programm nicht verwenden!
  Er dient ausschließlich dem Zweck,
  eine praktische Fehlermeldung zu erzeugen,
  um darauf hinzuweisen, was schiefgelaufen ist.

  * Die Lösung des Problems besteht darin, dass man dem temporären Bereich
  einen Namen geben muss:

*Beispiel*:

```cpp
01: const auto& values = getData();               // declare const lvalue reference
02: 
03: auto value{ 3 };
04: 
05: auto pos = std::ranges::find(values, value);
06: 
07: if (pos == values.end()) {
08:     std::println("Value {} not found!", value);
09: }
10: else {
11:     std::println("Value {} found!", *pos);
12: }
```

*Ausgabe*:

```
Value 3 found!
```


---

## `std::map`: Views für Schlüssel und Werte von Assoziativ-Containern <a name="link15"></a>

  * Mit *Ranges* ist es erheblich leichter, auf die Schlüssel und Werte von
  Assoziativ-Containern wie `std::map`, `unordered_map`, etc. zugreifen zu können. 

  * Es gibt sogar gleich mehrere Möglichkeiten bzw. Schreibweisen,
  wir werfen einen Blick auf die Ermittlung der Schlüssel.

  * Klassische Vorgehensweise &ndash; auschließlich Verwendung der STL:

*Beispiel*:

```cpp
01: std::map<std::string, int> map{ 
02:     { "one",   1 }, 
03:     { "two",   2 },
04:     { "three", 3 }, 
05:     { "four",  4 }, 
06:     { "five",  5 } 
07: };
08: 
09: std::vector<std::string> keys{};
10: 
11: std::transform(
12:     map.begin(),
13:     map.end(),
14:     std::back_inserter(keys),
15:     [] (const auto& elem) { return elem.first; }
16: );
17: 
18: for (const auto& key : keys) {
19:     std::print("{} ", key);
20: }
```

*Ausgabe*:

```
five four one three two
```

  * Moderne Vorgehensweise &ndash; Verwendung der *Ranges* Bibliothek:


*Beispiel*:

```cpp
01: std::map<std::string, int> map{
02:     { "one",   1 },
03:     { "two",   2 },
04:     { "three", 3 },
05:     { "four",  4 },
06:     { "five",  5 }
07: };
08: 
09: auto strings{ std::views::keys(map) };
10: 
11: for (const auto& s : strings) { std::print("{} ", s); }
12: std::println();
13:         
14: for (const auto& s : std::views::keys(map)) { std::print("{} ", s); }
15: std::println();
16: 
17: auto keysView = map | std::views::keys;
18: 
19: for (const auto& s : keysView) { 
20:     std::print("{} ", s);
21: }
```

Das Beispiel produziert diesselbe Ausgabe wie das Beispiel zuvor.

---

## `std::views::common` <a name="link16"></a>

Der Gebrauch von `std::views::common` ermöglicht:

  * Kombination von `std::ranges::views` und `std::accumulate` (kein bereichsbasierter Algorithmus)

  * `std::views::common` erstellt eine View mit konsistenten Typen von Anfangs- und Enditeratoren.


*Beispiel*:

```cpp
01: auto numbers = std::views::iota(1) | std::views::take(10);
02:         
03: auto evenNumbers = numbers
04:     | std::views::filter([](int n) { return n % 2 == 0; })
05:     | std::views::common;
06:         
07: int sum{ std::accumulate(evenNumbers.begin(), evenNumbers.end(), 0) };
08:         
09: std::print("Sum: {} ", sum);
```


*Ausgabe*:

```
Sum: 30
```

---

## Das Trio `std::all_of`, `std::any_of` und `std::none_of` <a name="link17"></a>

  * Das Trio der booleschen Algorithmen `std::all_of`, `std::any_of` und `std::none_of`
  liefert die entsprechenden booleschen Reduktionen auf der Grundlage eines unären Prädikats.

  * Während `std::all_of` und `std::none_of` für leere Bereiche *true* zurückgeben,
  erfordert `std::any_of` mindestens ein Argument und gibt für einen leeren Bereich *false* zurück,
  siehe dazu auch die nachfolgende Tabelle.



<table>
 <thead>
   <tr>
    <th>Has <i>true</i> element</th>
    <th colspan="2">Yes</th>
    <th colspan="2">No</th>
  </tr>
  <tr>
    <td><b>Has false element</b></td>
    <td><b>Yes</b></td>
    <td><b>No</b></td>
    <td><b>Yes</b></td>
    <td><b>No</b></td>
  </tr>
 </thead>
 <tbody>
   <tr>
    <td style='text-align:center;'><pre>std::all_of</pre></td>
    <td><i>false</i></td>
    <td><i>true</i></td>
    <td><i>false</i></td>
    <td><i>true</i></td>
  </tr>
  <tr>
    <td style='text-align:center;'><pre>std::any_of</pre></td>
    <td><i>true</i></td>
    <td><i>true</i></td>
    <td><i>false</i></td>
    <td><i>false</i></td>
  </tr>
  <tr>
    <td style='text-align:center;'><pre>std::none_of</pre></td>
    <td><i>false</i></td>
    <td><i>false</i></td>
    <td><i>true</i></td>
    <td><i>true</i></td>
  </tr>
 </tbody>
</table>


*Beispiel*:

```cpp
01: std::vector<int> numbers = { 2, 4, 6, 8, 10 };
02: 
03: bool anyNegative = std::ranges::any_of(numbers, [](int x) { return x < 0; });    // false
04: std::println("any_of:  {} ", anyNegative);
05:         
06: bool noneNegative = std::ranges::none_of(numbers, [](int x) { return x < 0; });  // true
07: std::println("none_of: {} ", noneNegative);
08:         
09: bool allEven = std::ranges::all_of(numbers, [](int x) { return x % 2 == 0; });   //true
10: std::println("all_of:  {} ", allEven);
```

*Ausgabe*:

```
any_of:  false
none_of: true
all_of:  true
```

---

## Erstes Beispiel: `std::variant` <a name="link18"></a>

Wir beenden unsere *Ranges*-Betrachtungen mit einigen Beispielen.
Wir starten mit einem Beispiel zur Klasse `std::variant`:
Diese benutzen wir, um einen Vektor mit Zahlen und Zeichenfolgen zu erzeugen (`std::variant<int, std::string>`).
Nun wollen wir die Zeichenfolgen mit `std::views::filter` herausfiltern:

*Beispiel*:

```cpp
01: std::vector<std::variant<int, std::string>> mixedData = { 1, 2, "three", 4, "five", "six" };
02: 
03: auto stringValues = mixedData 
04:     | std::views::filter([](const auto& var) { return std::holds_alternative<std::string>(var); }
05: );
06: 
07: for (const auto& str : stringValues) {
08:     std::print("{} ", std::get<std::string>(str));
09: }
```

*Ausgabe*:

```
three five six
```

---

## Zweites Beispiel: `std::unordered_map` <a name="link19"></a>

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
15: for (const auto& str : result) {
16:     std::print("{} ", str);
17: }
```

*Ausgabe*:

```
one two three four five
```

---

## Drittes Beispiel: *Trimming* von Zeichenketten <a name="link20"></a>

In diesem Beispiel betrachen wir Zeichenketten.
Mit einer Funktion `trimAlphaToLower` wollen wir nicht-alphabetische Zeichen am Anfang und Ende entfernen.
Also eine Zeichenkette `123Hello456` ist in die Zeichenkette `hello` umzuwandeln.


*Beispiel*:

```cpp
01: auto trimToWord = [](const auto& word) {
02: 
03:     auto not_is_alpha = [](char ch) {
04:         return !std::isalpha(ch);
05:         };
06: 
07:     auto to_lower = [](char ch) {
08:         return std::tolower(ch);
09:         };
10: 
11:     auto view = std::views::all(word)
12:         | std::views::drop_while(not_is_alpha)
13:         | std::views::reverse
14:         | std::views::drop_while(not_is_alpha)
15:         | std::views::reverse
16:         | std::views::transform(to_lower)
17:         | std::ranges::to<std::string>();
18: 
19:     std::string result{ view.begin(), view.end() };
20: 
21:     return result;
22: };
23: 
24: std::string word{ "123HELLO456" };
25: std::println("Word: {}", word);
26: 
27: word = trimToWord(word);
28: std::println("Word: {}", word);
```

*Ausgabe*:

```
Word: 123HELLO456
Word: hello
```

---

## Viertes Beispiel: Ein Zeitvergleich <a name="link21"></a>

Wann kann man bei Verwendung der *ranges*-Bibliothek Zeit einsparen?
Zum Beispiel bei der Vermeidung von Zwischenspeichern, wenn der Arbeitsaufwand pro Element gering ist.

Ein Beispiel hierfür ist eine Kette aus Filter-, Transformations- und Summierungsoperationen auf einem großen Vektor einfacher Werte.

Bei der klassischen Vorgehensweise wird nach jedem Schritt ein Vektor alloziert und beschrieben,
um ihn anschließend wieder auszulesen. Die &bdquo;lazy&rdquo; (verzögerte) Variante
hingegen führt einen einzigen Durchlauf ohne zusätzliche Allokationen durch.

Dies ist besonders dann vorteilhaft, wenn die Schleife eher durch die Speicherbandbreite als durch die Rechenleistung begrenzt wird.
Eine Leistungssteigerung ist jedoch nicht garantiert:
Der tatsächliche Gewinn hängt von der Datenmenge sowie davon ab, wie effizient der Compiler die Operationskette optimiert.

*Beispiel*:

```cpp
01: std::int64_t memoryBoundClassic(const std::vector<int>& numbers)
02: {
03:     // intermediate container 1: ~1/3 of the data is written ...
04:     std::vector<int> divisible;
05:     std::copy_if(
06:         numbers.begin(), 
07:         numbers.end(), 
08:         std::back_inserter(divisible), 
09:         isDivisibleBy3
10:     );
11: 
12:     // intermediate container 2: ... and again, now with 8 byte elements
13:     std::vector<std::int64_t> doubled;
14:     std::transform(
15:         divisible.begin(), 
16:         divisible.end(), 
17:         std::back_inserter(doubled), 
18:         twice
19:     );
20: 
21:     // ... and everything is read a third time
22:     auto result = std::accumulate(
23:         doubled.begin(), 
24:         doubled.end(),
25:         std::int64_t{ 0 }
26:     );
27:         
28:     return result;
29: }
```

versus

*Beispiel*:

```cpp
01: std::int64_t memoryBoundRanges(const std::vector<int>& numbers)
02: {
03:     auto pipeline = numbers
04:         | std::views::filter(isDivisibleBy3)
05:         | std::views::transform(twice);
06: 
07:     // one pass over the data, no allocations
08:     // needed: implicit conversion from int to std::int64_t
09:     std::int64_t sum = 0;
10:     for (auto n : pipeline) {
11:         sum += n;
12:     }
13: 
14:     return sum;
15: }
```

versus

*Beispiel*:

```cpp
01: std::int64_t memoryBoundHandwritten(const std::vector<int>& numbers)
02: {
03:     std::int64_t sum = 0;
04:     for (int n : numbers) {
05:         if (n % 3 == 0) {
06:             sum += 2LL * n;
07:         }
08:     }
09:     return sum;
10: }
```

*Ausgabe*:

```
Scenario: memory-bound, cheap operations, all results needed

STL           : checksum: 3333333366666666
Elapsed time: 363 milliseconds.

std::ranges   : checksum: 3333333366666666
Elapsed time: 166 milliseconds.

hand-written : checksum: 3333333366666666
Elapsed time: 62 milliseconds.
```


---

## Literatur <a name="link22"></a>

Die Beispiele und Anregungen dieses Abschnitts wurden sehr stark inspiriert von dem Aufsatz
[&bdquo;C++ 20 Ranges. Practical examples&rdquo;](https://indico.gsi.de/event/19561/contributions/78837/attachments/46921/67160/cpp_ranges.pdf)
von *Semen Lebedev*.

Weitere interessante Beispiele zu Ranges und Views findet man unter

&ldquo;[Range-v3 practical examples](https://www.walletfox.com/course/examples_range_v3.php)&rdquo; von *Walletfox.com*

und unter

&ldquo;[A little bit of code &ndash; C++20 Ranges](https://itnext.io/a-little-bit-of-code-c-20-ranges-c6a6f7eae401/)&rdquo; von Vanand Gasparyan.

Ebenfalls lesenswert ist der Artikel

[C++20 Ranges: The Key Advantage - Algorithm Composition](https://www.cppstories.com/2022/ranges-composition) von Marius Bancila.


---

[Zurück](../Clean_Code/Readme_Clean_Code.md)

---
