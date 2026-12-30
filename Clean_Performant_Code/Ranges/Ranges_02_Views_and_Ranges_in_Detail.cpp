// ===========================================================================
// Ranges_02_Views_and_Ranges_in_Detail.cpp // Views and Ranges
// ===========================================================================

#include <algorithm>
#include <cstdint>
#include <map>
#include <numeric>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// ==========================================================================

namespace {

    void ranges_views_adjacent()
    {
        // 'std::views::adjacent' is a range adaptor that creates a sliding window of N consecutive elements,
        // yielding each window as a 'std::tuple' of references to the underlying elements.
        // 'std::views::pairwise' is a built-in alias for 'std::views::adjacent<2>'.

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

    void ranges_views_adjacent_transform()
    {
        // 'std::views::adjacent_transform<N>' is a range adaptor
        // that takes a sliding window of N consecutive elements, 
        // passes them as separate arguments to a callable function,
        // and yields the returned results.
        // 'std::views::pairwise_transform' is a built-in alias for 'std::views::adjacent_transform<2>'

        std::vector<int> numbers = { 10, 25, 40, 35, 60 };

        // moving average over 3 adjacent elements each
        auto movingAverages = numbers | std::views::adjacent_transform<3>(
            [](auto a, auto b, auto c) {
                std::println("{} - {} - {}", a, b, c);
                return (a + b + c) / 3.0;
            }
        );

        for (double avg : movingAverages) {
            std::println("Average: {:.1f} ", avg);
        }
        std::println(); // Output: 25.0 33.3 45.0

        // moving difference over 2 adjacent elements each
        auto differences = numbers | std::views::pairwise_transform(
            [] (auto prev, auto next) {
                std::println("{} - {}", prev, next);
                return next - prev;
            }
        );

        for (auto d : differences) {
            std::println("Difference: {} ", d);
        }
        std::println(); // Output: 15 15 -5 25
    }

    // ==========================================================================

    void ranges_views_all()
    {
        // 'std::views::all' is a range adaptor that takes any 'viewable_range'
        // and converts it into a 'std::ranges::view' containing all of its elements
        // without copying the underlying data.
        // It returns either the view as-is,
        // wraps an lvalue container in a 'std::ranges::ref_view',
        // or takes ownership of an rvalue container via a 'std::ranges::owning_view'.

        std::vector<int> vec = { 10, 20, 30 };

        // 1. lvalue container -> 'std::ranges::ref_view' (references 'vec', does not copy it)
        auto view_ref = std::views::all(vec);
        static_assert(std::same_as<
            decltype(view_ref),
            std::ranges::ref_view<std::vector<int>>
        >);
        std::println("{}", view_ref);                      // [10, 20, 30]

        // 2. if it is already a view, it is returned unchanged (or as a copy of the view)
        auto view_again = std::views::all(vec | std::views::drop(1));
        static_assert(std::same_as<
            decltype(view_again),
            std::ranges::drop_view<std::ranges::ref_view<std::vector<int>>>
        >);
        std::println("{}", view_again);                    // [20, 30]

        // 3. temporary (rvalue) container -> 'std::ranges::owning_view' (takes ownership via move)
        auto view_owned = std::views::all(std::vector<int>{1, 2, 3});
        static_assert(std::same_as<
            decltype(view_owned),
            std::ranges::owning_view<std::vector<int>>
        >);
        std::println("{}", view_owned);                    // [1, 2, 3]
    }

    // ==========================================================================

    void ranges_views_as_const()
    {
        // std::views::as_const is a range adaptor 
        // that turns a viewable range into a read-only view (std::ranges::constant_range)
        // without copying the underlying elements.
        // Even if the original container or the source view is not 'const'.

        std::vector<std::string> names = { "Helen", "Bob", "Charlie" };

        std::vector<int> numbers{ 1, 2, 3, 4, 5 };

        // creates a read-only view of the mutable vector
        auto constNames = names | std::views::as_const;

        for (auto& name : constNames) {
            std::println("{}", name);
            // name = "Eve";              // Compiler error: 'name' is const std::string&
        }
        std::println();

        for (auto&& elem : numbers | std::views::as_const) {
            // elem = 2 * elem;           // Error: elements are read-only
            std::print("{} ", elem);      // Output: 1 2 3 4 5
        }
        std::println();
    }

    // ==========================================================================

    void ranges_views_as_rvalue()
    {
        // 'std::views::as_rvalue' is a range adaptor 
        // that casts every element yielded by a range into an rvalue reference (T&&),
        // allowing downstream operations to move elements instead of copying them;
        // perfect for when you are transferring elements from a temporary
        // or no-longer-needed source into a new container.

        std::vector<std::string> source = { "Very long string 1", "Very long string 2" };

        // moves the strings from 'source' to 'dest', instead of copying them
        auto dest = source
            | std::views::as_rvalue
            | std::ranges::to<std::vector>();

        std::println("dest[0]:   '{}'", dest[0]);
        std::println("source[0]: '{}'", source[0]); // empty (moved-from state)
    }

    // ==========================================================================

    void ranges_views_cartesian_product()
    {
        // 'std::views::cartesian_product' is a range adaptor 
        // that takes one or more viewable ranges and lazily yields every combination
        // (the n-ary Cartesian product, every possible combination consisting
        // of one element from each input range) as a 'std::tuple' of references to the underlying elements.
        // 'std::views::cartesian_product' is a possibility to avoid nested for-loops.

        std::vector<std::string> colors = { "Red", "Blue" };
        std::vector<char> sizes = { 'S', 'M', 'L' };

        // generates all 2 * 3 = 6 combinations (lexicographical order: the inner range changes first)
        for (auto&& [color, size] : std::views::cartesian_product(colors, sizes)) {
            std::println("{} - {}", color, size);
        }
    }

    // ==========================================================================

    void ranges_views_chunk_01()
    {
        // 'std::views::chunk(n)' is a range adaptor that splits a range
        // into non-overlapping subranges (chunks) of size n, with the final chunk
        // containing the remaining elements if the total size isn't evenly divisible by n.

        std::vector<int> numbers = { 1, 2, 3, 4, 5, 6, 7 };

        // divide the container 'numbers' into blocks of 3 elements each:
        // [1, 2, 3][4, 5, 6][7]

        for (auto chunk : numbers | std::views::chunk(3)) {
            std::print("{}", chunk);
        }
        std::println();
    }

    void ranges_views_chunk_02()
    {
        std::vector<int> numbers = { 1, 2, 3, 4, 5, 6, 7 };

        // converts the outer view and the inner subranges into std::vector
        auto container = numbers
            | std::views::chunk(3)
            | std::ranges::to<std::vector<std::vector<int>>>();

        for (const auto& chunk : container) {
            std::print("{}", chunk);
        }
        std::println();
    }

    void ranges_views_chunk_03()
    {
        std::vector<int> numbers = { 1, 2, 2, 3, 1, 4, 5, 2 };

        // Groups sequences that are sorted in ascending or non-decreasing order (prev <= next).
        // Splits whenever the next value is smaller than the previous one.
        auto groups = numbers | std::views::chunk_by([](auto prev, auto next) {
                return prev <= next;
            }
        );

        for (const auto& group : groups) {
            std::print("{}", group);
        }
    }

    void ranges_views_chunk()
    {
        ranges_views_chunk_01();
        ranges_views_chunk_02();
        ranges_views_chunk_03();
    }

    // ==========================================================================

    void ranges_views_common()
    {
        // std::views::common is a range adaptor that converts a view
        // into a std::ranges::common_range; a range whose begin() and end()
        // functions return the exact same type.
        // This allows the range to work with older STL algorithms or constructors
        // that predate C++20.

        std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };

        // 'take_while' does NOT provide a common_range ('begin()' is an iterator, 'end()' is a sentinel type)
        auto view = numbers | std::views::take_while([](auto n) { return n < 5; });

        // Classic STL algorithms such as std::accumulate require identical types for begin and end:
        // 
        // std::accumulate(
        //     view.begin(),
        //     view.end(),
        //     0
        // );      <-- Compiler error!

        // With std::views::common, begin() and end() obtain the same iterator type:
        auto common_view = view | std::views::common;

        auto sum = std::accumulate(
            common_view.begin(), 
            common_view.end(),
            0
        );

        std::println("Summe: {}", sum); // Output: Summe: 10
    }

    // ==========================================================================

    void ranges_views_counted_view()
    {
        // 'std::views::counted(it, count)' is a range factory (like 'iota') 
        // that constructs a view representing 'count' consecutive elements starting from the iterator 'it'.
        // It creates an entirely new view from a single starting iterator (e.g. 'vec.begin() + 1') and a length(e.g. '3').
        // Since it does not take an input range as an argument, it does not support the '|' (pipe) syntax.
        // The same applies to 'iota'.

        std::vector<int> numbers = { 1, 2, 3, 4, 5 };

        // create a view of 3 elements starting from the second element (index 1) of 'numbers'
        auto countedView = std::views::counted(numbers.begin() + 1, 3);

        std::println("countedView: {}", countedView);      // Output: [2, 3, 4]
    }

    // ==========================================================================

    void ranges_views_drop_01()
    {
        // 'std::views::drop(count)' is a range adaptor 
        // that creates a view skipping the first 'count' elements of a range,
        // or returning an empty view if the range has fewer than 'count' elements.
        // The lazy view provides the remaining part of the range without performing any copies.

        std::vector<int> numbers = { 10, 20, 30, 40, 50 };

        // skips the first 2 elements
        for (auto n : numbers | std::views::drop(2)) {         // Output: 30 40 50
            std::print("{} ", n);
        }
        std::println();

        // works too
        std::println("{}", numbers | std::views::drop(2));    // Output: [30, 40, 50]

        // more than just present: no crash, simply an empty view
        auto emptyRest = numbers | std::views::drop(99);

        std::println("Empty: {}", emptyRest);                 // Output:  []
        auto isEmpty = std::ranges::empty(emptyRest);
        std::println("Empty: {}", isEmpty);                   // Output: Empty: true
    }

    void ranges_views_drop_02()
    {
        // 'std::views::drop_while(pred)' is a range adaptor 
        // that skips leading elements of a range while 'pred' returns true;
        // starting from the very first element for which the predicate returns 'false',
        // all remaining elements are passed through without further checks.
        // (unlike 'std::views::filter', it never drops later elements).

        std::vector<int> numbers = { 2, 4, 6, 7, 8, 10 };

        // skips leading even numbers, stops at 7 -> 7, 8, 10 (including 8 and 10!)
        auto rest = numbers 
            | std::views::drop_while([](auto n) { return n % 2 == 0; });

        std::println("{}", rest);                             // Output: [7, 8, 10]
    }

    void ranges_views_drop()
    {
        ranges_views_drop_01();
        ranges_views_drop_02();
    }

    // ==========================================================================

    void ranges_views_elements_N()
    {
        // 'std::views::elements<N>' is a range adaptor that takes a range
        // of tuple-like elements and lazily yields the N-th element of tuple-like elements
        // (such as std::tuple, std::pair, or std::array), without copying the rest.

        std::vector<std::tuple<int, std::string_view, double>> users = {
            { 1, "Helen", 95.5 },
            { 2, "Bob",   82.0 },
            { 3, "Clara", 91.2 }
        };

        // extracts only the 2nd tuple element (index 1 -> name)
        for (auto name : users | std::views::elements<1>) {
            std::print("{} ", name);
        }
        std::println(); // Output: Helen Bob Clara

        std::println("{}", users | std::views::elements<1>);  // Short form: Output: ["Helen", "Bob", "Clara"]

        // convenient aliases for pairs / maps:
        // std::views::keys (<0>) and std::views::values ​​(<1>)
        std::map<std::string, int> scores = { 
            { "Helen", 10 },
            { "Bob", 20 }
        };
        
        for (auto score : scores | std::views::values) {
            std::print("{} ", score);
        }
        std::println();                                       // Output: 20 10

        std::println("{}", scores | std::views::values);      // short form: Output: [20, 10]
    }

    // ==========================================================================

    void ranges_views_empty()
    {
        // 'std::views::empty<T>' is a range factory that produces a typed,
        // zero-element view ('std::ranges::empty_view<T>') with no backing storage.

        auto emptyIntsView = std::views::empty<int>;

        for (auto n : emptyIntsView) {
            std::print("{} ", n);    // not reached
        }

        std::vector<int> numbers = { 1, 2, 3 };

        // std::ranges::empty: Customization Point Object (CPO)
        // checks whether a range is empty (requires a range as a parameter)
        bool isVecEmpty = std::ranges::empty(numbers);              // false
        bool isViewEmpty = std::ranges::empty(emptyIntsView);       // true

        std::println("isVecEmpty:  {} ", isVecEmpty);
        std::println("isViewEmpty: {} ", isViewEmpty);
        std::println();
    }

    // ==========================================================================

    void ranges_views_enumerate_01()
    {
        // 'std::views::enumerate' is a range adaptor that pairs each element
        // of a range with its zero-based index (0, 1, 2, ...),
        // yielding 'std::tuple<difference_type, element_ref>' values.

        std::vector<std::string> tasks = { "C++", "Ranges", "Are", "Awesome" };

        // yields tuples of (index, reference to element)
        for (auto&& [index, task] : tasks | std::views::enumerate) {
            std::println("{}: {}", index, task);
        }

        // Output:
        // 0: C++
        // 1 : Ranges
        // 2 : Are
        // 3 : Awesome

        // works too:
        std::println("{}", tasks | std::views::enumerate);

        // Output:
        // [(0, "C++"), (1, "Ranges"), (2, "Are"), (3, "Awesome")]
    }

    void ranges_views_enumerate_02()
    {
        std::vector<std::string> names = { "Anna", "Ben", "Clara", "David", "Eva" };

        // 1. number first, then filter -> retains ORIGINAL index (0, 2, 4)
        std::println("--- enumerate | filter ---");

        auto original_indexed = names
            | std::views::enumerate
            | std::views::filter([](auto&& pair) {
                auto&& [idx, name] = pair;
                return name.ends_with('a');           // you could also filter by idx here!
            });

        for (auto&& [idx, name] : original_indexed) {
            std::println("[{}] {}", idx, name);
        }

        // Output:
        // [0] Anna
        // [2] Clara
        // [4] Eva

        // 2. first filter, then number -> NEW sequential index (0, 1, 2)
        std::println("--- filter | enumerate ---");

        auto result_indexed = names
            | std::views::filter([](const std::string& name) {
                return name.ends_with('a');           // only sees the element itself
              }
            )
            | std::views::enumerate;

        for (auto&& [idx, name] : result_indexed) {
            std::println("[{}] {}", idx, name);
        }

        // Output:
        // [0] Anna
        // [1] Clara
        // [2] Eva
    }

    void ranges_views_enumerate()
    {
        ranges_views_enumerate_01();
        ranges_views_enumerate_02();
    }

    // ==========================================================================

    void ranges_views_filter_and_take_view()
    {
        // 'std::views::take(count)' is a range adaptor that creates a view
        // of the first 'count' elements of a range or all elements
        // if the range has fewer than 'count' eements

        std::vector<int> numbers = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

        auto view = numbers
            | std::views::filter([](auto x) { return x % 2 == 0; })
            | std::views::take(3);

        std::println("{}", view);    // Output: [2, 4, 6]
    }

    // ==========================================================================

    void ranges_views_fold_left_01()
    {
        // std::ranges::fold_left is a C++23 range algorithm in <algorithm>
        // that reduces a range from left to right using an initial value init
        // and a binary callable f, evaluating f(f(...f(init, x1), x2), ..., xn) 
        // (or returning init if the range is empty).

        std::vector<int> vec{ 1, 2, 3, 4, 5 };

        // sum (explicit operator, no default like std::accumulate)
        auto sum = std::ranges::fold_left(vec, 0, std::plus<>{});   // 15 (0 + 1 + 2 + 3 + 4 + 5 = 15)

        // slice with iterators
        auto mid_sum = std::ranges::fold_left(                      // 9: 0 + 2 + 3 + 4 = 
            vec.begin() + 1,
            vec.end() - 1,
            0, 
            std::plus<>{}
        );

        // piped view as the input range
        // 'pairs | std::views::values' yields 2.f, 3.f, and 3.5f on the fly
        std::vector<std::pair<char, float>> pairs{
            { 'A', 2.f },
            { 'B', 3.f },
            { 'C', 4.f } 
        };

        float prod = std::ranges::fold_left(                        // 3.0f * 2.0f * 3.0f * 4.0f = 72.0
            pairs | std::views::values, 3.0f, std::multiplies<>{}
        );   

        // fold to a different type with a lambda
        auto joined = std::ranges::fold_left(                       // "start:1:2:3:4:5"
            vec, 
            std::string{ "start" },
            [](std::string acc, auto x) {
                return acc + ":" + std::to_string(x);
            }
        );
    }

    void ranges_views_fold_left_02()
    {
        std::vector<int> vec{ 1, 2, 3 };

        auto result1 = std::ranges::fold_left_first(vec, std::minus<>{});   // (1 - 2) - 3 = -4
        std::println("{}", result1.value());    // Output: -4
    
        auto result2 = std::ranges::fold_right_last(vec, std::minus<>{});   // 1 - (2 - 3) = 1 - (-2) = 2
        std::println("{}", result2.value());    // Output: 2
    }

    void ranges_views_fold_left_03()
    {
        std::vector<std::string> vec{ "111", "222", "333" };

        std::string s{ "Start:" };

        auto result1 = std::ranges::fold_left(vec, s, std::plus<>{});
        std::println("{}", result1);    // Output: "Start:111222333"

        auto result2 = std::ranges::fold_right(vec, s, std::plus<>{});
        std::println("{}", result2);    // Output: "111222333Start:"
    }

    void ranges_views_fold_left()
    {
        ranges_views_fold_left_01();
        ranges_views_fold_left_02();
        ranges_views_fold_left_03();
    }

    // ==========================================================================

    void ranges_views_iota_view()
    {
        // std::views::iota is a range factory that lazily generates a sequence
        // of values by repeatedly incrementing a starting value;
        // it produces a 'std::ranges::iota_view' which can be either
        // bounded (half-open [start, bound)) or unbounded(infinite)
        // without allocating a container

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
        std::println("{::04d}", infiniteSequence); // passes a format specifier (with a double colon)
                                                   // on to each individual element
                                                   // (in this case, 4 digits with leading zeros)
    }

    // ==========================================================================

    void ranges_views_join_01()
    {
        // 'std::views::join' is a range adaptor that flattens a range of ranges
        // into a single lazy view without copying or allocating

        std::vector<std::vector<int>> nestedRange = {
            { 1, 2 },
            { 3 },
            { 4, 5, 6 }
        };

        auto view = nestedRange | std::views::join;

        std::println("{}", view);      // Output: [1, 2, 3, 4, 5, 6]
    }

    void ranges_views_join_02()
    {
        // 'std::views::join_with' is a range adaptor that 
        // flattens a range of ranges while inserting a delimiter,
        // either a single element or a range, between each sub-range

        using namespace std::string_view_literals;

        // join numbers with a single-element delimiter (0)
        std::vector<std::vector<int>> rows{ { 1, 2 }, { 3, 4 }, { 5, 6 } };
        auto flat = rows | std::views::join_with(0);
        std::println("{}", flat);                               // [1, 2, 0, 3, 4, 0, 5, 6]

        // join strings with a multi-character range delimiter (", ")
        std::vector<std::string_view> words{ "AAA", "BBB", "CCC" };
        auto joined = words | std::views::join_with(", "sv);
        std::println("{}", joined);                             // ['A', 'A', 'A', ',', ' ', 'B', 'B', 'B', ',', ' ', 'C', 'C', 'C']

        // materialize into a std::string ('std::ranges::to')
        auto text = joined | std::ranges::to<std::string>();
        std::println("{}", text);                               // AAA, BBB, CCC
    }

    void ranges_views_join()
    {
        ranges_views_join_01();
        ranges_views_join_02();
    }

    // ==========================================================================

    void ranges_views_repeat()
    {
        // 'std::views::repeat' ('also std::ranges::views::repeat') is a range factory
        // that generates a sequence of elements by repeatedly producing the exact same value,
        // supporting both finite (bounded) and infinite (unbounded) ranges.
        // Note: Zero-copy generation: The repeat view stores only a single copy
        // of the value internally rather than allocating memory for every repeated element.

        // limited repetition: 4x "OK" -> ["Ok", "Ok", "Ok", "Ok"]
        auto boundedView = std::views::repeat(std::string{ "Ok" }, 4);
        std::println("{}", boundedView);

        // view is both a view and a range
        static_assert (std::ranges::range<decltype(boundedView)> == true);
        static_assert (std::ranges::view<decltype(boundedView)> == true);

        // infinite repetition, limited by 'std::views::take': 3x 123 -> [123, 123, 123]
        auto infiniteView = std::views::repeat(123) | std::views::take(3);
        std::println("{}", infiniteView);
    }

    // ==========================================================================

    void ranges_views_reverse()
    {
        // 'std::views::reverse' (also 'std::ranges::views::reverse') is a range adaptor
        // that reverses the iteration order of a bidirectional range,
        // without copying or swapping elements in memory.

        std::vector<int> numbers = { 10, 20, 30, 40, 50 };

        // iterate backwards over numbers -> [50, 40, 30, 20, 10]
        auto reverseView = numbers | std::views::reverse;
        std::println("{}", reverseView);

        // useful for the last N elements in the correct order:
        // first take the last 3 in reverse (50, 40, 30), then reverse them back -> [30, 40, 50]
        auto lastThreeElements = numbers
            | std::views::reverse
            | std::views::take(3)
            | std::views::reverse;

        std::println("{}", lastThreeElements);
    }

    // ==========================================================================

    void ranges_views_single()
    {
        // 'std::views::single' (also 'std::ranges::views::single') is a range factory 
        // that creates a view containing exactly one element of a given value, 
        // wrapping it as a 'std::ranges::single_view'.

        auto singleView = std::views::single(123);
        std::println("{}", singleView);

        std::println("Size: {} - Front: {}", singleView.size(), singleView.front());
    }

    // ==========================================================================

    void ranges_views_slide()
    {
        // 'std::views::slide' (also 'std::ranges::views::slide') is a range adaptor 
        // that splits a forward range into overlapping, consecutive windows of
        // a runtime-specified, fixed size 'n', advancing by 1 element per step.
        // As a result, the generated sub-ranges overlap.

        std::vector<int> numbers = { 1, 2, 2, 3, 1, 4, 5, 2 };

        // short notation
        auto slideView = numbers | std::views::slide(3);
        std::println("{}", slideView);                      // [[1, 2, 2], [2, 2, 3], [2, 3, 1], [3, 1, 4], [1, 4, 5], [4, 5, 2]]

        // detailed notation
        for (auto window : numbers | std::views::slide(3)) {
            std::print("{{ ");
            for (auto n : window) {
                std::print("{} ", n);
            }
            std::println("}}");
        }
    }

    // ==========================================================================

    void ranges_views_split_01()
    {
        // 'std::views::split' ('also std::ranges::views::split') is a range adaptor 
        // that lazily splits a forward range into subranges wherever a delimiter element
        // or a pattern matches, excluding the delimiter itself.

        std::vector<int> numbers = { 1, 2, 0, 3, 4, 5, 0, 6 };

        // short notation: split range at each 0 value
        auto slideView = numbers | std::views::split(0);
        std::println("{}", slideView);                       // [[1, 2], [3, 4, 5], [6]]

        // detailed notation: split range at each 0 value    // { 1 2 } { 3 4 5 } { 6 }
        for (auto group : numbers | std::views::split(0)) {
            std::print("{{ ");
            for (auto n : group) {
                std::print("{} ", n);
            }
            std::print("}} ");
        }
        std::println();
    }

    void ranges_views_split_02()
    {
        // Example: I would like to store the sub-groups, which are separated by 0,
        // in a new container of type std::vector<std::vector<int>>.

        // Note: Recursive std::ranges::to (C++23):
        // std::ranges::to<std::vector<std::vector<int>>>()
        // automatically detects nested ranges and materializes
        // both the inner subrange views and the outer 'std::views::split' view.

        std::vector<int> numbers = { 1, 2, 0, 3, 4, 5, 0, 6 };

        // converts the outer view and the inner subranges into 'std::vector'
        auto container = numbers
            | std::views::split(0)
            | std::ranges::to<std::vector<std::vector<int>>>();

        // detailed notation
        for (const auto& inner : container) {
            std::print("{{ ");
            for (auto n : inner) {
                std::print("{} ", n);
            }
            std::println("}}");
        }

        // { 1 2 }
        // { 3 4 5 }
        // { 6 }

        // short notation
        std::println("{}", container);   // [[1, 2], [3, 4, 5], [6]]
    }

    void ranges_views_split()
    {
        ranges_views_split_01();
        ranges_views_split_02();
    }

    // ==========================================================================

    void ranges_views_string_view()
    {
        // std::string_view is already a first-class C++20 range, specifically a
        // contiguous, sized, borrowed view. So it plugs straight into <ranges> algorithms
        // and std::views pipelines without extra wrapping.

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

    void ranges_views_stride()
    {
        // 'std::views::stride' is a range adaptor that creates a view
        // containing every n-th element of an underlying range,
        // starting with the very first element (index 0, n, 2*n, ...).

        std::vector<int> numbers = { 10, 20, 30, 40, 50, 60, 70 };

        std::println("{}", numbers | std::views::stride(3));   // [10, 40, 70]
    }

    // ==========================================================================

    void ranges_views_subrange()
    {
        // 'std::ranges::subrange' is a non-owning view that wraps an iterator
        // and a sentinel into a single 'ranges::view'.
        // So a 'std::ranges::subrange' is essentially a pair of iterators (begin and end).

        std::vector<int> numbers{ 10, 20, 30, 40, 50 };

        // create a subrange from the 2nd to the 4th element
        auto sub = std::ranges::subrange(
            numbers.begin() + 1,
            numbers.begin() + 4
        );

        // print the subrange
        std::println("{}", sub);   // [20, 30, 40]
    }

    // ==========================================================================

    void ranges_views_take_while()
    {
        // 'std::views::take_while' yields elements from the beginning
        // of a range as long as a predicate returns 'true' upon encountering
        // the first element for which the predicate returns 'false';
        // the view terminates immediately and ignores the entire remainder.

        std::vector<int> numbers = { 2, 4, 6, 7, 8, 10 };

        // takes elements as long as they are even; stops at 7 (8 and 10 are ignored)
        auto prefix = numbers | std::views::take_while([](auto n) { return n % 2 == 0; });

        std::println("{}", prefix); // Output: [2, 4, 6]
    }

    // ==========================================================================

    void ranges_views_zip_01()
    {
        // 'std::views::zip' is a range adaptor that combines multiple ranges
        // element-by-element into a single view of 'std::tuple' references,
        // stopping as soon as the shortest range ends.

        std::vector<int> ids = { 101, 102, 103, 104 };

        std::vector<std::string> names = { "Sepp", "Anton", "Sepp" };

        // pairs up ids and names(stops after 3 elements, since names is shorter)
        for (auto&& [id, name] : std::views::zip(ids, names)) {
            std::println("{}: {}", id, name);
        }
        std::println();

        // 101: Sepp
        // 102 : Anton
        // 103 : Sepp

        // shorter
        std::println("{}", std::views::zip(ids, names));      // [(101, "Sepp"), (102, "Anton"), (103, "Sepp")]
    }

    void ranges_views_zip_02()
    {
        std::vector<int> ids = { 101, 102, 103, 104 };

        std::vector<std::string> names = { "Sepp", "Anton", "Sepp" };

        // materialized as std::vector<std::tuple<int, std::string>>
        // (actual copies of the values)
        auto vec = std::views::zip(ids, names)
            | std::ranges::to<std::vector<std::tuple<int, std::string>>>();

        for (const auto& [id, name] : vec) {
            std::println("{}: {}", id, name);
        }
        std::println();
    
        // shorter
        std::println("{}", vec);        // [(101, "Sepp"), (102, "Anton"), (103, "Sepp")]
    
    }

    void ranges_views_zip_03()
    {
        std::vector<int> ids = { 101, 102, 103, 104 };

        std::vector<std::string> names = { "Sepp", "Anton", "Sepp" };

        // trying to avoid copies
        auto vec = std::views::zip(ids, names)
            | std::ranges::to<std::vector<std::tuple<int&, std::string&>>>();

        for (const auto& [id, name] : vec) {
            std::println("{}: {}", id, name);
        }

        // Note: A change in 'vec' directly modifies the original vector.
        std::get<1>(vec[0]) = "Hans";

        std::println("Original names[0]: {}", names[0]); // Output: Original names[0]: Hans

        std::println();
    }

    void ranges_views_zip()
    {
        ranges_views_zip_01();
        ranges_views_zip_02();
        ranges_views_zip_03();
    }
}

// ==========================================================================

void ranges_02_views_and_ranges()
{
    ranges_views_adjacent();
    ranges_views_adjacent_transform();
    ranges_views_all();
    ranges_views_as_const();
    ranges_views_as_rvalue();
    ranges_views_cartesian_product();
    ranges_views_chunk();
    ranges_views_common();
    ranges_views_counted_view();
    ranges_views_drop();
    ranges_views_elements_N();
    ranges_views_empty();
    ranges_views_enumerate();
    ranges_views_filter_and_take_view();
    ranges_views_fold_left();
    ranges_views_iota_view();
    ranges_views_join();
    ranges_views_repeat();
    ranges_views_reverse();
    ranges_views_single();
    ranges_views_slide();
    ranges_views_split();
    ranges_views_string_view();
    ranges_views_stride();
    ranges_views_subrange();
    ranges_views_take_while();
    ranges_views_zip();
}

// ===========================================================================
// End-of-File
// ===========================================================================
