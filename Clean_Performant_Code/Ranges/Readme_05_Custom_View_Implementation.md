# Implementierung einer benutzerdefinierten *View*

---

[Zurück](Readme_Ranges.md)

---

[Quellcode](Ranges_05_Custom_View_Implementation.cpp)

---

## Allgemeines

Ein Beispiel für eine &bdquo;View&rdquo; (Ansicht) ist eine Klasse `twice_view`,
die jedes Element zweimal ausgibt (aus `1, 2, 3` wird `1, 1, 2, 2, 3, 3`).
Die Logik ist sehr überschaubar, sodass der Fokus darauf liegen kann, wie eine solche View aufgebaut ist.
Sie verwendet ausschließlich die Standardbibliothek; das vollständige Programm inklusive einer Demo findet sich in
[Ranges_05_Custom_View_Implementation.cpp](Ranges_05_Custom_View_Implementation.cpp).

### 1. View-Klasse

Die View-Klasse enthält die zugrunde liegende View und leitet sich von der Klasse `view_interface` ab.
Letztere Klasse stellt Methoden wie `front()`, `empty()`, `operator bool` und weitere bereit &ndash; abhängig von den Fähigkeiten des Iterators:

```cpp
template <std::ranges::view V>
    requires std::ranges::forward_range<V>
class twice_view : public std::ranges::view_interface<twice_view<V>>
{
    V m_base{}; 
    // Iterator, Sentinel, begin(), end(), size()
};
```

### 2. Iterator-Klasse

Der Iterator übernimmt die eigentliche Arbeit.
Er speichert eine aktuelle Position und merkt sich, ob er sich gerade bei der zweiten Kopie eines Elements befindet:

```cpp
constexpr iterator& operator++()
{
    if (m_second) {
        ++m_current; 
    }
    m_second = !m_second; 
    return *this;
}
```

### 3. &bdquo;Sentinel&rdquo;

Ein &bdquo;Sentinel&rdquo; (Wächter) deckt Ranges ab, bei denen `begin()` und `end()`
unterschiedliche Typen aufweisen &ndash; ein Beispiel hierfür ist `std::views::iota(1)`.

### 4. &bdquo;Deduction Guide&rdquo;

Eine &bdquo;Deduction Guide&rdquo; (Typableitungshilfe) ermöglicht die Schreibweise `twice_view{vec}`.
Sie kapselt den Container mittels `std::views::all_t`, sodass die View keinen *Lvalue*-Container kopiert.

### 5. Adaptor-Objekt

Ein &bdquo;Adaptor-Objekt&rdquo; ermöglicht die Verwendung der Pipe-Syntax:

```cpp
for (int n : numbers | std::views::filter(isOdd) | my::twice) { ... }
```

---

[Zurück](Readme_Ranges.md)

---
