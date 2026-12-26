// ===========================================================================
// Ranges_02_Views_in_Detail.cpp // Ranges
// ===========================================================================

#include <algorithm>
#include <cstdint>
#include <functional>
#include <map>
#include <numeric>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// ==========================================================================

void ranges_10_iota_view()
{
    // bounded range: generates numbers from 1 up to (but not including) 6
    for (auto n : std::views::iota(1, 6)) {
        std::print("{} ", n);
    }
    std::println();

    // unbounded (infinite) range: starts at 10, stopped by views::take
    auto infiniteSequence = std::views::iota(10)
        | std::views::take(4);

    for (auto n : infiniteSequence) {
        std::print("{} ", n);
    }
    std::println();

    // works too
    std::println("{}", infiniteSequence);
    std::println("{:n}", infiniteSequence);    // omits the outer square brackets []
    std::println("{::04d}", infiniteSequence); // passes a format specifier (with a double colon) on to each individual element
    // (in this case, 4 digits with leading zeros).
}

// ==========================================================================

/*

std::views::counted(it, n) ist eine Range Factory(wie iota).
Sie erzeugt eine komplett neue View aus einem einzelnen Start - Iterator(vec.begin() + 1) und einer Länge(3).
Da sie keine Eingabe - Range entgegennimmt, unterstützt sie keine | -Syntax.

Gilt auch für iota

*/

void ranges_10_counted_view()
{
    // create a view of 3 elements starting from the second element (index 1)
    std::vector<int> vec = { 1, 2, 3, 4, 5 };

    for (auto n : std::views::counted(vec.begin() + 1, 3)) {
        std::print("{} ", n);
    }
    std::println();
}

// ==========================================================================

void ranges_10_filter_and_take_view()
{
    std::vector<int> numbers = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

    auto view = numbers
        | std::views::filter([](int x) { return x % 2 == 0; })
        | std::views::take(3);

    for (auto n : view) {
        std::print("{} ", n);
    }
    std::println();
}

// ==========================================================================

void ranges_10_join_01()
{
    // flattens a range of ranges into a single, lazily evaluated sequence
    // without any copies or intermediate containers

    std::vector<std::vector<int>> nestedRange = {
        { 1, 2 },
        { 3 },
        { 4, 5, 6 }
    };

    for (auto n : nestedRange | std::views::join) {
        std::print("{} ", n);
    }
    std::println();
}

void ranges_10_join_02()
{
    // std::views::join_with:
    // flattens a range of ranges while inserting a delimiter,
    // either a single element or a range, between each sub-range

    using namespace std::string_view_literals;

    // join numbers with a single-element delimiter (0)
    std::vector<std::vector<int>> rows{ { 1, 2 },{ 3, 4 },{ 5, 6 } };
    auto flat = rows | std::views::join_with(0);
    std::println("{}", flat);                               // [1, 2, 0, 3, 4, 0, 5, 6]
     
    // join strings with a multi-character range delimiter (", ")
    std::vector<std::string_view> words{ "AAA", "BBB", "CCC" };
    auto joined = words | std::views::join_with(", "sv);
    std::println("{}", joined);                             // ['A', 'A', 'A', ',', ' ', 'B', 'B', 'B', ',', ' ', 'C', 'C', 'C']

    // materialize into a std::string (C++23 ranges::to)
    auto text = joined | std::ranges::to<std::string>();
    std::println("{}", text);                               // AAA, BBB, CCC
}

void ranges_10_join()
{
    ranges_10_join_01();
    ranges_10_join_02();
}

// ==========================================================================

void ranges_10_fold_left_01()
{
    // std::ranges::fold_left is a C++23 range algorithm in <algorithm>
    // that reduces a range from left to right using an initial value init
    // and a binary callable f, evaluating f(f(...f(init, x1), x2), ..., xn) 
    // (or returning init if the range is empty).

    std::vector<int> vec{ 1, 2, 3, 4 };

    // sum (explicit operator, no default like std::accumulate)
    int sum = std::ranges::fold_left(vec, 0, std::plus<>{}); // 10

    // slice with iterators
    int mid_sum = std::ranges::fold_left(vec.begin() + 1, vec.end() - 1, 0, std::plus<>{});       // 5

    // piped view as the input range
    // pairs | std::views::values yields 2.f, 3.f, and 3.5f on the fly
    std::vector<std::pair<char, float>> pairs{ { 'A', 2.f },{ 'B', 3.f },{ 'C', 4.f } };
    float prod = std::ranges::fold_left(pairs | std::views::values, 3.0f, std::multiplies<>{});   // 3.0f * 2.0f * 3.0f * 4.0f = 72.0

    // fold to a different type with a lambda
    auto joined = std::ranges::fold_left(vec, std::string{ "start" }, [](std::string acc, auto x) {
        return acc + ":" + std::to_string(x);
        });
}

void ranges_10_fold_left()
{
    ranges_10_fold_left_01();
}


// ==========================================================================

void ranges_10_single()
{
    // creates a range view containing exactly one single element,
    // without allocating a container such as an std::vector in memory.

    for (auto n : std::views::single(123)) {
        std::print("{} ", n);
    }
    std::println();
}

// ==========================================================================

void ranges_10_empty()
{
    // std::views::empty: Range Factory => creates an empty view
    auto emptyIntsView = std::views::empty<int>;

    for (auto n : emptyIntsView) {
        std::print("{} ", n);    // not reached
    }

    std::vector<int> numbers = { 1, 2, 3 };

    // std::ranges::empty: Customization Point Object (CPO)
    // checks whether a range is empty (requires a range as a parameter
    bool isVecEmpty = std::ranges::empty(numbers);              // false
    bool isViewEmpty = std::ranges::empty(emptyIntsView);       // true

    std::println("isVecEmpty:  {} ", isVecEmpty);
    std::println("isViewEmpty: {} ", isViewEmpty);
    std::println();
}

// ==========================================================================

void ranges_10_split_01()
{
    std::vector<int> numbers = { 1, 2, 0, 3, 4, 5, 0, 6 };

    // split range at each 0 value
    for (auto group : numbers | std::views::split(0)) {
        std::print("{{ ");
        for (int n : group) {
            std::print("{} ", n);
        }
        std::print("}} ");
    }
    std::println();
}

void ranges_10_split_02()
{
    // I would like to store the sub-groups, which are separated by 0,
    // in a new container of type std::vector<std::vector<int>>

    std::vector<int> numbers = { 1, 2, 0, 3, 4, 5, 0, 6 };

    // converts the outer view and the inner subranges into std::vector
    auto container = numbers
        | std::views::split(0)
        | std::ranges::to<std::vector<std::vector<int>>>();

    for (const auto& inner : container) {
        std::print("{{ ");
        for (int n : inner) {
            std::print("{} ", n);
        }
        std::println("}}");
    }

    // Note: Recursive std::ranges::to (C++23): std::ranges::to<std::vector<std::vector<int>>>()
    // automatically detects nested ranges and materializes
    // both the inner subrange views and the outer split_view.
}

void ranges_10_split()
{
    ranges_10_split_01();
    ranges_10_split_02();
}

// ==========================================================================

void ranges_10_chunk_01()
{
    // divides a range into consecutive blocks (subranges) of a fixed size n,
    // where the last block may be smaller if the number of elements is not divisible by n.

    std::vector<int> numbers = { 1, 2, 3, 4, 5, 6, 7 };

    // divide the container numbers into blocks of 3 elements each: {1,2,3}, {4,5,6}, {7}
    for (auto chunk : numbers | std::views::chunk(3)) {
        std::print("{{ ");
        for (int n : chunk) {
            std::print("{} ", n);
        }
        std::print("}} ");
    }
    std::println();
}

void ranges_10_chunk_02()
{
    // divides a range into consecutive blocks (subranges) of a fixed size n,
    // where the last block may be smaller if the number of elements is not divisible by n.

    std::vector<int> numbers = { 1, 2, 3, 4, 5, 6, 7 };

    // converts the outer view and the inner subranges into std::vector
    auto container = numbers
        | std::views::chunk(3)
        | std::ranges::to<std::vector<std::vector<int>>>();

    for (const auto& inner : container) {
        std::print("{{ ");
        for (int n : inner) {
            std::print("{} ", n);
        }
        std::println("}}");
    }
    std::println();
}

void ranges_10_chunk_03()
{
    std::vector<int> numbers = { 1, 2, 2, 3, 1, 4, 5, 2 };

    // Groups sequences that are sorted in ascending or non-decreasing order (prev <= next)
    // Splits whenever the next value is smaller than the previous one
    auto groups = numbers | std::views::chunk_by([](int prev, int next) {
        return prev <= next;
        }
    );

    for (const auto& group : groups) {
        std::print("{{ ");
        for (int n : group) {
            std::print("{} ", n);
        }
        std::println("}}");
    }
}

void ranges_10_chunk()
{
    //ranges_10_chunk_01();
    //ranges_10_chunk_02();
    ranges_10_chunk_03();
}

// ==========================================================================

void ranges_10_slide()
{
    // creates a sliding window of a fixed size n,
    // which moves forward by exactly one element at each step.
    // As a result, the generated sub-ranges overlap.

    std::vector<int> numbers = { 1, 2, 2, 3, 1, 4, 5, 2 };

    // Creates overlapping windows of size 3: {1,2,3}, {2,3,4}, {3,4,5}
    for (auto window : numbers | std::views::slide(3)) {
        std::print("{{ ");
        for (int n : window) {
            std::print("{} ", n);
        }
        std::println("}}");
    }
}

// ==========================================================================

void ranges_10_stride()
{
    // selects every nth element of a range, starting with the very first element (index 0, n, 2*n, ...).

    std::vector<int> numbers = { 10, 20, 30, 40, 50, 60, 70 };

    for (int n : numbers | std::views::stride(3)) {
        std::print("{} ", n);
    }
    std::println();
}

// ==========================================================================

void ranges_10_zip_01()
{
    // combines two or more ranges element-wise into a view of tuples (std::tuple),
    // with iteration ending automatically as soon as the shortest range is exhausted.

    std::vector<int> ids = { 101, 102, 103, 104 };

    std::vector<std::string> names = { "Sepp", "Anton", "Sepp" };

    // pairs up ids and names(stops after 3 elements, since names is shorter)
    for (auto&& [id, name] : std::views::zip(ids, names)) {
        std::println("{}: {}", id, name);
    }
    std::println();

    // shorter
    std::println("{}", std::views::zip(ids, names));
}

void ranges_10_zip_02()
{
    // combines two or more ranges element-wise into a view of tuples (std::tuple),
    // with iteration ending automatically as soon as the shortest range is exhausted.

    std::vector<int> ids = { 101, 102, 103, 104 };

    std::vector<std::string> names = { "Sepp", "Anton", "Sepp" };

    // Materialized as std::vector<std::tuple<int, std::string>> (actual copies of the values)
    auto vec = std::views::zip(ids, names)
        | std::ranges::to<std::vector<std::tuple<int, std::string>>>();

    for (const auto& [id, name] : vec) {
        std::println("{}: {}", id, name);
    }

    std::println();
}

void ranges_10_zip_03()
{
    // combines two or more ranges element-wise into a view of tuples (std::tuple),
    // with iteration ending automatically as soon as the shortest range is exhausted.

    std::vector<int> ids = { 101, 102, 103, 104 };

    std::vector<std::string> names = { "Sepp", "Anton", "Sepp" };

    // Trying to avoid copies
    auto vec = std::views::zip(ids, names)
        | std::ranges::to<std::vector<std::tuple<int&, std::string&>>>();

    for (const auto& [id, name] : vec) {
        std::println("{}: {}", id, name);
    }

    // Note: A change in `vec` directly modifies the original vector.
    std::get<1>(vec[0]) = "Hans";

    std::println("Original names[0]: {}", names[0]); // Output: Original names[0]: Hans

    std::println();
}

void ranges_10_zip()
{
    ranges_10_zip_01();
    ranges_10_zip_02();
    ranges_10_zip_03();
}

// ==========================================================================

void ranges_10_adjacent()
{
    // creates a lazy view of tuples, each containing N directly adjacent elements
    // (a sliding window of a fixed, compile-time size N that advances by 1 at each step)

    std::vector<int> numbers = { 10, 20, 30, 40, 50, 60 };

    // tuples of 3 adjacent elements: (10, 20, 30), (20, 30, 40), (30, 40, 50), (40, 50, 60)
    for (auto [a, b, c] : numbers | std::views::adjacent<3>) {
        std::println("{} - {} - {}", a, b, c);
    }

    // pairs of 2 adjacent elements: (10, 20), (20, 30), (30, 40), (40, 50), (50, 60)
    for (auto [prev, next] : numbers | std::views::pairwise) {
        std::println("{} - {}", prev, next);
    }
}

// ==========================================================================

void ranges_10_adjacent_transform()
{
    // combines `adjacent<N>` and `transform` into a single step:
    // it takes N adjacent elements at a time and passes them directly
    // to `fn` as individual function arguments,
    // rather than first constructing a tuple.

    std::vector<int> numbers = { 10, 25, 40, 35, 60 };

    // moving average over 3 adjacent elements each
    auto movingAverages = numbers | std::views::adjacent_transform<3>(
        [](int a, int b, int c) {
            std::println("{} - {} - {}", a, b, c);
            return (a + b + c) / 3.0;
        }
    );

    for (double avg : movingAverages) {
        std::println("Average: {:.1f} ", avg);
    }
    std::println(); // Output: 25.0 33.3 45.0

    // moving difference over 2 adjacent elements each
    auto diffs = numbers | std::views::pairwise_transform(
        [](int prev, int next) {
            std::println("{} - {}", prev, next);
            return next - prev;
        }
    );

    for (int d : diffs) {
        std::println("Difference: {} ", d);
    }
    std::println(); // Output: 15 15 -5 25
}

// ==========================================================================

void ranges_10_cartesian_product()
{
    // generates the Cartesian product of any number of ranges;
    // that is, every possible combination consisting of one element from each input range,
    // represented as an std::tuple without the need to write nested for-loops.

    std::vector<std::string> colors = { "Red", "Blue" };
    std::vector<char> sizes = { 'S', 'M', 'L' };

    // generates all 2 * 3 = 6 combinations
    // (lexicographical order: the inner range changes first)
    for (auto&& [color, size] : std::views::cartesian_product(colors, sizes)) {
        std::println("{} - {}", color, size);
    }
}

// ==========================================================================

void ranges_10_enumerate_01()
{
    // combines each element of a range with its zero-based running index (0, 1, 2, ...)
    // into a std::tuple<difference_type, T&> – just like enumerate() in Python.

    std::vector<std::string> tasks = { "C++", "Ranges", "Are", "Awesome" };

    // yields tuples of (index, reference to element)
    for (auto&& [index, task] : tasks | std::views::enumerate) {
        std::println("{}: {}", index, task);
    }
}

void ranges_10_enumerate_02()
{
    std::vector<std::string> names = { "Anna", "Ben", "Clara", "David", "Eva" };

    // 1. Erst nummerieren, dann filtern -> behält ORIGINAL-Index (0, 2, 4)
    std::println("--- enumerate | filter ---");
    auto original_indexed = names
        | std::views::enumerate
        | std::views::filter([](auto&& pair) {
        auto&& [idx, name] = pair;
        return name.ends_with('a'); // kann hier auch nach idx filtern!
            }
        );

    for (auto&& [idx, name] : original_indexed) {
        std::println("[{}] {}", idx, name);
    }
    // Output:
    // [0] Anna
    // [2] Clara
    // [4] Eva

    // 2. Erst filtern, dann nummerieren -> NEUER laufender Index (0, 1, 2)
    std::println("--- filter | enumerate ---");
    auto result_indexed = names
        | std::views::filter([](const std::string& name) {
        return name.ends_with('a'); // sieht nur das Element selbst
            })
        | std::views::enumerate;

    for (auto&& [idx, name] : result_indexed) {
        std::println("[{}] {}", idx, name);
    }
    // Output:
    // [0] Anna
    // [1] Clara
    // [2] Eva
}

void ranges_10_enumerate()
{
    ranges_10_enumerate_01();
    ranges_10_enumerate_02();
}

// ==========================================================================

void ranges_10_repeat()
{
    // creates a range view that repeats a single value any number of times
    // either infinitely or exactly n times—without allocating memory for a container.

    // limited repetition: 4x "OK"
    for (const auto& s : std::views::repeat(std::string{ "OK" }, 4)) {
        std::print("{} ", s);
    }
    std::println(); // Output: OK OK OK OK

    auto range1 = std::views::repeat(std::string{ "OK" }, 4);
    for (const auto& s : range1) {
        std::print("{} ", s);
    }
    std::println(); // Output: OK OK OK OK

    // range1 is both a view and a range
    static_assert (std::ranges::range<decltype(range1)> == true);
    static_assert (std::ranges::view<decltype(range1)> == true);

    // infinite repetition, limited by 'take': 3x 123
    for (int x : std::views::repeat(123) | std::views::take(3)) {
        std::print("{} ", x);
    }
    std::println(); // Output: 123 123 123

    auto range2 = std::views::repeat(123) | std::views::take(3);
    for (int x : range2) {
        std::print("{} ", x);
    }
    std::println(); // Output: 123 123 123

}

// ==========================================================================

void ranges_10_as_rvalue()
{
    // converts all elements of a range into rvalue references (T&&) as they are traversed,
    // allowing them to be moved (via std::move) rather than copied;
    // perfect for when you are transferring elements from a temporary or no-longer-needed source into a new container.

    std::vector<std::string> source = { "Sehr langer String 1", "Sehr langer String 2" };

    // Moves the strings from 'source' to 'dest', instead of copying them
    auto dest = source
        | std::views::as_rvalue
        | std::ranges::to<std::vector>();

    std::println("dest[0]:   {}", dest[0]);
    std::println("source[0]: '{}'", source[0]); // leer (moved-from state)
}


// ==========================================================================

void ranges_10_as_const()
{
    // `std::views::as_const` (available since C++23) 
    // makes all elements of a range read-only (`const T&`),
    // even if the original container or the source view is not `const`.

    std::vector<std::string> names = { "Alice", "Bob", "Charlie" };

    // creates a read-only view of the mutable vector
    auto const_names = names | std::views::as_const;

    for (const auto& name : const_names) {
        std::println("{}", name);
        // name = "Eve"; // Compiler-Fehler: 'name' ist const std::string&
    }
}

// ==========================================================================

void ranges_10_elements_N()
{
    // std::views::elements<N> (available since C++20) extracts only the N-th element
    // from each item in a range of tuple-like elements
    // (such as std::tuple, std::pair, or std::array), without copying the rest.

    std::vector<std::tuple<int, std::string, double>> users = {
        { 1, "Alice", 95.5 },
        { 2, "Bob",   82.0 },
        { 3, "Clara", 91.2 }
    };

    // extracts only the 2nd tuple element (index 1 -> names)
    for (const auto& name : users | std::views::elements<1>) {
        std::print("{} ", name);
    }
    std::println(); // Output: Alice Bob Clara

    // convenient aliases for pairs / maps:
    // std::views::keys (<0>) and std::views::values ​​(<1>)
    std::map<std::string, int> scores = { { "Alice", 10 },{ "Bob", 20 } };
    for (int score : scores | std::views::values) {
        std::print("{} ", score);
    }
    std::println(); // Output: 10 20
}

// ==========================================================================

void ranges_10_drop_01()
{
    // std::views::drop (available since C++20) skips the first n elements
    // of a range and provides a lazy view of the remaining part
    // without performing any copies.

    std::vector<int> numbers = { 10, 20, 30, 40, 50 };

    // skips the first 2 elements -> 30, 40, 50
    for (int n : numbers | std::views::drop(2)) {
        std::print("{} ", n);
    }
    std::println(); // Output: 30 40 50

    // works too
    std::println("{}", numbers | std::views::drop(2));

    // more than just present: no crash, simply an empty view
    auto empty_rest = numbers | std::views::drop(99);
    std::println("Leer: {}", std::ranges::empty(empty_rest)); // Output: Leer: true
}

void ranges_10_drop_02()
{
    // `std::views::drop_while` (available since C++20) skips elements at the beginnin
    // of a range as long as a predicate returns `true`;
    // starting from the very first element for which the predicate returns `false`,
    // all remaining elements are passed through without further checks.

    std::vector<int> numbers = { 2, 4, 6, 7, 8, 10 };

    // skips leading even numbers, stops at 7 -> 7, 8, 10 (including 8 and 10!)
    auto rest = numbers
        | std::views::drop_while([](int n) { return n % 2 == 0; });

    std::println("{}", rest); // Output: [7, 8, 10]
}

void ranges_10_drop()
{
    ranges_10_drop_01();
    ranges_10_drop_02();
}

// ==========================================================================

void ranges_10_take_while()
{
    // `std::views::take_while` (available since C++20) yields elements from the beginning
    // of a range as long as a predicate returns `true` upon encountering the first element
    // for which the predicate returns `false`,
    // the view terminates immediately and ignores the entire remainder.

    std::vector<int> numbers = { 2, 4, 6, 7, 8, 10 };

    // takes elements as long as they are even; stops at 7 (8 and 10 are ignored)
    auto prefix = numbers | std::views::take_while([](int n) { return n % 2 == 0; });

    std::println("{}", prefix); // Output: [2, 4, 6]
}

// ==========================================================================

void ranges_10_reverse()
{
    // std::views::reverse (available since C++20) reverses the iteration order
    // of a bidirectional range, without copying or swapping elements in memory.

    std::vector<int> numbers = { 10, 20, 30, 40, 50 };

    // Iterate backwards over numbers -> [50, 40, 30, 20, 10]
    auto rev = numbers | std::views::reverse;
    std::println("{}", rev);

    // Useful for the last N elements in the correct order:
    // First take the last 3 in reverse (50, 40, 30), then reverse them back -> [30, 40, 50]
    auto last_three = numbers
        | std::views::reverse
        | std::views::take(3)
        | std::views::reverse;

    std::println("{}", last_three);
}

// ==========================================================================

void ranges_10_common()
{
    // `std::views::common` (introduced in C++20) converts a range—whose beginning iterator (`begin()`)
    // and ending sentinel (`end()`) are of different types—into a `common_range`,
    // where both share the same iterator type.
    // This allows the range to work with older STL algorithms or constructors that predate C++20.

    std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };

    // take_while does NOT provide a common_range (begin() is an iterator, end() is a sentinel type)
    auto view = numbers | std::views::take_while([](int n) { return n < 5; });

    // Classic STL algorithms such as std::accumulate require identical types for begin and end:
    // std::accumulate(view.begin(), view.end(), 0); // <-- Compiler error!

    // With std::views::common, begin() and end() obtain the same iterator type:
    auto common_view = view | std::views::common;
    int sum = std::accumulate(common_view.begin(), common_view.end(), 0);

    std::println("Summe: {}", sum); // Output: Summe: 10
}

// ==========================================================================

void ranges_10_all()
{
    // `std::views::all` (introduced in C++20) converts any given range
    // into a proper view—depending on what you pass in, it either returns the view as-is,
    // wraps an lvalue container in a `std::ranges::ref_view`,
    // or takes ownership of an rvalue container via a `std::ranges::owning_view`.

    std::vector<int> vec = { 10, 20, 30 };

    // 1. Lvalue-Container -> ref_view (referenziert vec, kopiert ihn nicht)
    auto view_ref = std::views::all(vec);
    static_assert(std::same_as<decltype(view_ref), std::ranges::ref_view<std::vector<int>>>);

    // 2. Bereits eine View -> wird unverändert (oder als Kopie der View) zurückgegeben
    auto view_again = std::views::all(vec | std::views::drop(1));
    std::println("{}", view_again); // [20, 30]

    // 3. Temporärer (Rvalue-)Container -> owning_view (übernimmt Besitz per Move)
    auto view_owned = std::views::all(std::vector<int>{1, 2, 3});
    static_assert(std::same_as<decltype(view_owned), std::ranges::owning_view<std::vector<int>>>);
    std::println("{}", view_owned); // [1, 2, 3]
}

// ==========================================================================

void ranges_10_subrange()
{
    // in C++20, std::ranges::subrange represents a view over a portion of an existing range.
    // It is essentially a pair of iterators (begin and end).

    std::vector<int> numbers{ 10, 20, 30, 40, 50 };

    // Create a subrange from the 2nd to the 4th element
    auto sub = std::ranges::subrange(
        numbers.begin() + 1,
        numbers.begin() + 4
    );

    // print the subrange
    std::println("{}", sub);
}

// ==========================================================================

void ranges_10_string_view()
{
    std::string_view sv = "ABC";

    auto view = std::views::all(sv);
    std::println("{}", view);

    auto view2 = sv | std::views::transform([](char c) { return c; });
    std::println("{}", view2);

    std::string_view sv1 = "ABC\n123\nxyz";

    auto view3 = sv1 | std::views::split('\n');
    std::println("{}", view3);

    for (auto part : view3) {
        std::println("  {}", part);

        std::string_view line{ part };   // C++23
        std::println("  {}", line);
    }
    std::println();
    std::println();


    // ===================

    std::string_view line = "101,Jack,95";

    auto parts = line | std::views::split(',');
    std::println("{}", parts);

    auto pos = std::ranges::next(parts.begin(), 1);

    auto value = *pos;
    std::string_view tmp(*pos);


    // ===================

    std::string_view csv =
        "id,name,score\n"
        "101,Jack,95\n"
        "102,Anton,82\n"
        "103,Clive,91";

    auto names = csv
        | std::views::split('\n')                          // 1. Split into lines
        | std::views::drop(1)                              // 2. Skip header row
        | std::views::transform([](auto line) {            // 3. Extract 2nd column ("name")
        auto cols = line | std::views::split(',');
        auto it = std::ranges::next(cols.begin(), 1);
        std::string_view tmp{ *it };
        return tmp;
            })
        | std::views::enumerate;                           // 4. Number the rows


    std::println("{}", names);

    for (auto&& [index, name] : names | std::views::enumerate) {
        std::println("{}: {}", index, name);
    }
}

// ==========================================================================

void ranges_views()
{
    //ranges_10_iota_view();
    //ranges_10_counted_view();
    //ranges_10_filter_and_take_view();
    //ranges_10_join();
    ranges_10_fold_left();
    //ranges_10_single();
    //ranges_10_empty();
    //ranges_10_split();
    //ranges_10_chunk();
    //ranges_10_slide();
    //ranges_10_stride();
    //ranges_10_zip();
    //ranges_10_adjacent();
    //ranges_10_adjacent_transform();
    //ranges_10_cartesian_product();
    //ranges_10_enumerate();
    //ranges_10_repeat();
    //ranges_10_as_rvalue();
    //ranges_10_as_rvalue();
    //ranges_10_as_const();
    //ranges_10_elements_N();
    //ranges_10_drop();
    //ranges_10_take_while();
    //ranges_10_reverse();
    //ranges_10_common();
    //ranges_10_all();
    //ranges_10_subrange();
    //ranges_10_string_view();
}

// ===========================================================================
// End-of-File
// ===========================================================================

//std::views::iota(10)
//
//std::views::counted
//std::views::filter
//std::views::take(3)
//
//std::views::join)
//
//std::views::join_with(0)
//
//std::views::join_with
//
//
//std::ranges::fold_left
//std::ranges::fold_left
//
//std::views::single(123)
//
//std::views::empty<int>
//
//std::views::split(0)
//
//std::views::chunk(3)
//
//std::views::chunk_by
//
//std::views::slide
//
//
//std::views::zip
//
//std::views::adjacent
//
//std::views::adjacent_transform
//
//std::views::pairwise_transform
//
//std::views::cartesian_product
//
//std::views::enumerate)
//
//std::views::enumerate
//
//std::views::enumerate
//
//std::views::repeat
//
//std::views::repeat
//
//std::ranges::range
//std::ranges::view
//
//std::views::as_rvalue
//
//std::views::elements<1>
//
//std::views::drop(2))
//
//std::views::drop_while
//
//std::views::take_while
//
//std::views::reverse
//
//std::views::all
//
//std::views::all
//std::views::all
//
//std::ranges::subrange
//
//
//std::views::all
//std::views::split
//
//
//std::views::split
//
//std::ranges::next

