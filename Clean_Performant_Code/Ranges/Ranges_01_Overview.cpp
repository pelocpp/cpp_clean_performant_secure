// ===========================================================================
// Ranges_Overview.cpp
// ===========================================================================

#include "..\\LoggerUtility\\ScopedTimer.h"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <list>
#include <map>
#include <numeric>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_map>
#include <variant>
#include <vector>

namespace Ranges_Overview {

    // =======================================================================
    // Comparison Ranges vs. Traditional Iterators

    static void comparison_iterators() {

        std::vector<int> numbers{ 1, 4, 2, 7, 9, 3, 5 };

        std::sort(
            numbers.begin(),
            numbers.end()
        );
    }

    static void comparison_ranges() {

        std::vector<int> numbers{ 1, 4, 2, 7, 9, 3, 5 };

        std::ranges::sort(numbers);
    }

    void comparison_iterators_vs_ranges()
    {
        comparison_iterators();
        comparison_ranges();
    }

    // =======================================================================
    // Use of Range Concepts
    // Example:
    // std::list is a bidirectional range
    // The algorithm std::sort expects a random-access range
    // Compilation error "random_access_range not satisfied"

    static void stl_example_without_use_of_concepts()
    {
        std::list<int> numbers{ 5, 6, 1, 3, 7 };

        //std::sort(
        //    numbers.begin(),
        //    numbers.end()
        //);
    }

    static void ranges_example_with_use_of_concepts()
    {
        std::list<int> numbers{ 5, 6, 1, 3, 7 };
        //std::ranges::sort(numbers);
    }

    void ranges_example_concepts()
    {
        stl_example_without_use_of_concepts();
        ranges_example_with_use_of_concepts();
    }

    // =======================================================================
    // Views and range adaptors

    void ranges_views_and_range_adaptors()
    {
        std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };

        // a) short notation
        for (auto n : std::views::take(numbers, 3)) {      // Range Adaptor Closure Object 
            std::print("{} ", n);
        }
        std::println();

        // b) longer notation
        auto view = std::ranges::take_view{ numbers, 3 };  // Class std::ranges::take_view: constructor call

        for (auto n : view) {
            std::print("{} ", n);
        }
        std::println();

        // c) instead of range-based for loop: using algorithm std::ranges::for_each
        std::ranges::for_each(
            view,
            [](auto n) { std::print("{} ", n); }
        );
        std::println();
    }

    void ranges_views_and_range_adaptors_two_similar_notations()
    {
        std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };

        // Range Adaptor Closure Object
        for (auto n : std::views::take(numbers, 3)) {
            std::print("{} ", n);
        }
        std::println();

        // creating 'std::ranges::take_view' explicitely
        for (auto n : std::ranges::take_view{ numbers, 3 }) {
            std::print("{} ", n);
        }
        std::println();
    }

    // =======================================================================
    //  Pipelines of ranges and views
    // Function Composition, Pipelines

    void ranges_views_and_pipelines_conceptual_example_classic_style()
    {
        std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };
    
        auto view = std::ranges::take_view{ numbers, 3 };
    
        for (auto n : view) {
            std::print("{} ", n);
        }
    }

    void ranges_views_and_pipelines_conceptual_example()
    {
        std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };

        // pipeline notation
        for (auto n : numbers | std::views::take(3)) {
            std::print("{} ", n);
        }
    }

    void ranges_views_and_pipelines_real_world_example()
    {
        std::vector<int> numbers = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };

        // calculate a view with the first three squared values
        // of the elements in numbers that are multiples of 3 in reversed order

        // because a view is a range, we can use a view as an argument of another view
        auto view1 =
            std::views::reverse(
                std::views::take(
                    std::views::transform(
                        std::views::filter(numbers, [](auto n) { return n % 3 == 0; }),
                        [](auto n) { return n * n; }
                    ),
                    3
                )
            );

        for (auto n : view1) {
            std::print("{} ", n);
        }
        std::println();

        // by using the operator |, we can create pipelines of views
        auto view2 = numbers
            | std::views::filter([](auto n) { return n % 3 == 0; })
            | std::views::transform([](auto n) { return n * n; })
            | std::views::take(3)
            | std::views::reverse;

        for (auto n : view2) {
            std::print("{} ", n);
        }

        // 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15
        // 3, 6, 9, 12, 15
        // 9, 36, 81, 144, 225
        // 9, 36, 81
        // 81, 36, 9
    }

    void ranges_views_and_pipelines_another_real_world_example()
    {
        std::map<std::string, int> composers{
            { "Bach", 1685 },
            { "Mozart", 1756 },
            { "Beethoven", 1770 },
            { "Tchaikovsky", 1840 },
            { "Chopin", 1810 },
            { "Vivaldi ", 1678 },
        };

        for (const auto& elem : composers
            | std::views::filter([](const auto& y) { return y.second >= 1700; }) // since 1700
            | std::views::take(3)      // first three
            | std::views::keys         // keys/names only
            ) 
        {   
            std::println("- {} ", elem);
        }
    }

    // =======================================================================
    // Range Adaptors

    void ranges_range_adaptors()
    {
        std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };

        auto result = numbers
            | std::views::filter([](auto n) { return n % 2 == 0; })
            | std::views::transform([](auto n) { return n * 2; });

        for (auto n : result) {
            std::print("{} ", n);
        }
    }

    void ranges_range_adaptors_classic()
    {
        std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };

        std::vector<int> filteringResults;

        std::copy_if(
            numbers.begin(),
            numbers.end(),
            std::back_inserter(filteringResults),
            [](auto n) {
                return n % 2 == 0;
            }
        );

        std::vector<int> result;

        std::transform(
            filteringResults.begin(),
            filteringResults.end(),
            std::back_inserter(result),
            [](auto n) { return n * 2; }
        );

        for (auto n : result) {
            std::print("{} ", n);
        }
    }

    // =======================================================================
    // Views for Writing

    void ranges_writing_view_01 ()
    {
        std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };

        auto view = numbers
            | std::views::transform([](auto& n) { n *= 2; return n; });

        // simple traversal to trigger execution of the view
        std::ranges::for_each(
            view,
            [](auto) {}     // second parameter needed - no-op Lambda
        );

        for (auto n : numbers) {
            std::print("{} ", n);
        }
    }

    void ranges_writing_view_02()
    {
        std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };

        // better implementation - but no view used
        std::ranges::for_each(
            numbers,
            [](auto& n) { n *= 2; return n; }
        );

        for (auto n : numbers) {
            std::print("{} ", n);
        }
    }

    void ranges_writing_view_03()
    {
        std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };

        auto view = numbers
            | std::views::transform([](auto n) { return n * 2; });

        std::ranges::copy(
            view,
            numbers.begin()        // overwrites numbers directly
        );

        for (auto n : numbers) {
            std::print("{} ", n);
        }
    }

    void ranges_writing_view()
    {
        ranges_writing_view_01();
        ranges_writing_view_02();
        ranges_writing_view_03();
    }

    // =======================================================================
    // Lazy Evaluation

    void ranges_lazy_evaluation_01()
    {
        auto lazySquares = std::views::iota(1, 10)
            | std::views::transform([](auto i) { return i * i; });

        for (auto n : lazySquares) {
            std::print("{} ", n); // squares are calculated here
        }
    }

    // predicate returns true if num is prime
    static bool isPrime(int num)
    {
        if (num < 2) return false;
        if (num == 2) return true;
        if (num % 2 == 0) return false;

        for (int i = 3; i <= num / i; i += 2) {
            if (num % i == 0) {
                return false;
            }
        }

        return true;
    }

    void ranges_lazy_evaluation_02()
    {
        // filter the numbers to keep only prime numbers and take the first 20
        auto primeView = std::views::iota(1'000'001)
            | std::views::filter(isPrime)
            | std::views::take(5);

        for (auto prime : primeView) {
            std::print("{} ", prime);
        }
    }

    void ranges_lazy_evaluation()
    {
        ranges_lazy_evaluation_01();
        ranges_lazy_evaluation_02();
    }

    // =======================================================================
    // Eager Evaluation (std::ranges::to)

    static void ranges_eager_evaluation_01()
    {
        auto squares = std::views::iota(1, 10)
            | std::views::transform([](auto i) { return i * i; })
            | std::ranges::to<std::vector>();

        // squares were already calculated by std::ranges::to above;
        // the loop only reads a std::vector<int>
        for (auto n : squares) {
            std::print("{} ", n);
        }
    }

    static void ranges_eager_evaluation_02()
    {
        std::string str{ "hello world" };

        auto upper = str
            | std::views::transform([](char c) { return std::toupper(c); })
            | std::ranges::to<std::string>();

        std::print("Result: {} ", upper);
    }

    void ranges_eager_evaluation()
    {
        ranges_eager_evaluation_01();
        ranges_eager_evaluation_02();
    }


    // =======================================================================
    // Bounded vs. Unbounded (Infinite) Range

    void ranges_bounded_vs_unbounded_range()
    {
        // use bounded std::views::iota with begin and end value
        for (int n : std::views::iota(0, 10)) {
            std::print("{} ", n);
        }
        std::println();

        // use infinite std::views::iota in combination with std::views::take
        for (int n : std::views::iota(0) | std::views::take(10)) {
            std::print("{} ", n);
        }
        std::println();

        // use infinite std::views::iota in combination with std::views::take_while
        for (int n : std::views::iota(0) | std::views::take_while([](int y) { return y < 10; })) {
            std::print("{} ", n);
        }
        std::println();

        // use infinite std::views::iota without take or take_while - this is an infinite loop
        //for (int n : std::views::iota(0)) {
        //    std::print("{} ", n);
        //}
    }

    // =======================================================================
    // Projections

    static void ranges_projections_01()
    {
        std::vector<int> numbers = { -8, 4, -6, -3, 2, -5, 10, 7, 1, -9 };

        // classic implementation: sort std::vector of integers by absolut value
        std::ranges::sort(
            numbers,
            [](auto lhs, auto rhs) {
                return std::abs(lhs) < std::abs(rhs);
            }
        );

        for (auto elem : numbers) {
            std::print("{} ", elem);
        }
    }

    static void ranges_projections_02()
    {
        std::vector<int> numbers = { -8, 4, -6, -3, 2, -5, 10, 7, 1, -9 };

        // using projection
        std::ranges::sort(
            numbers,
            std::ranges::less{},                  // comparison
            [](auto n) { return std::abs(n); }    // projection
        );

        for (auto elem : numbers) {
            std::print("{} ", elem);
        }
        std::println();
    }

    static void ranges_projections_03()
    {
        std::vector<int> numbers = { -8, 4, -6, -3, 2, -5, 10, 7, 1, -9 };

        // using defaulted projection with original value
        std::ranges::sort(
            numbers,
            {},   // default: std::ranges::less comparison
            {}    // default: identity
        );

        for (auto elem : numbers) {
            std::print("{} ", elem);
        }
        std::println();
    }
}

namespace Ranges_Overview
{
    struct Person
    {
        std::string m_name{};
        std::size_t m_age{};
    };
}

namespace std
{
    template <>
    struct formatter<Ranges_Overview::Person>
    {
        constexpr auto parse(std::format_parse_context& ctx) {
            return ctx.begin();
        }

        auto format(const Ranges_Overview::Person& person, std::format_context& ctx) const {
            return std::format_to(ctx.out(), "Name: {}, Age: {}", person.m_name, person.m_age);
        }
    };
}

namespace Ranges_Overview {

    // =======================================================================
    // Projections - Part II

    static void ranges_projections_04()
    {
        // sort struct by different fields
        std::vector<Person> persons{
            { "Sepp",  35 },
            { "Hans",  45 },
            { "Anton", 40 },
            { "Joe",   20 },
        };

       // ascending by name
       std::ranges::sort(
           persons,
           {}, 
           &Person::m_name
       );                     

       for (const auto& person : persons) {
           std::println("{} ", person);
       }
       std::println();

       // descending by name
       std::ranges::sort(
           persons,
           std::ranges::greater(),
           &Person::m_name
       );

       for (const auto& person : persons) {
           std::println("{} ", person);
       }
       std::println();

       // ascending by age
       std::ranges::sort(
           persons,
           {},
           &Person::m_age
       );
       
       for (const auto& person : persons) {
           std::println("{} ", person);
       }
       std::println();

       // descending by age
       std::ranges::sort(
           persons, 
           std::ranges::greater(),
           &Person::m_age
       );

       for (const auto& person : persons) {
           std::println("{} ", person);
       }
       std::println();
    }

    void ranges_projections()
    {
        ranges_projections_01();
        ranges_projections_02();
        ranges_projections_03();
        ranges_projections_04();
    }

    // =======================================================================
    // Sentinels

    struct NegativeNumber
    {
        bool operator== (std::input_iterator auto iter) const {
            return *iter < 0;
        }
    };

    static void ranges_sentinels_01()
    {
        std::vector<int> numbers{ 1, 2, 3, -4, 5, 6 };

        std::ranges::transform(
            numbers.begin(),
            NegativeNumber{},   // <== sentinel
            numbers.begin(),
            [](auto n) { return n * n; }
        );

        for (auto elem : numbers) {
            std::print("{} ", elem);
        }
        std::println();
    }

    static void ranges_sentinels_02()
    {
        std::vector<int> numbers{ 1, 2, 3, -4, 5, 6 };

        std::ranges::for_each(
            numbers.begin(),
            NegativeNumber{},     // <== sentinel
            [] (auto n) { std::print("{} ", n); }
        );
        std::println();
    }

    static void ranges_sentinels_03()
    {
        std::vector<int> numbers{ 1, 2, 3, -4, 5, 6 };

        auto range{ 
            std::ranges::subrange{
                numbers.begin(),
                NegativeNumber{}   // <== sentinel
            }
        };

        for (auto elem : range) {
            std::print("{} ", elem);
        }
        std::println();
    }

    struct TerminatingZero
    {
        bool operator== (std::input_iterator auto iter) const {
            return *iter == '\0';
        }
    };

    static void ranges_sentinels_04()
    {
        const char* str = "Hello, World!";

        std::ranges::for_each(
            str,
            TerminatingZero{},
            [] (char c) { std::print("{} ", c); }
        );
    }

    void ranges_sentinels()
    {
        ranges_sentinels_01();
        ranges_sentinels_02();
        ranges_sentinels_03();
        ranges_sentinels_04();
    }

    // =======================================================================
    // Dangling Iterators

    static std::vector<int> getData()
    {
        return std::vector<int> { 1, 2, 3, 4, 5 };
    }

    static void ranges_dangling_iterators_01()
    {
        auto pos = std::ranges::find( getData(), 123); 
        
        // Error: You cannot dereference an operand of type 'std::ranges::dangling'
        // std::println("{} ", *pos);  
    }

    static void ranges_dangling_iterators_02()
    {
        const auto& values = getData();         // declare const lvalue reference

        auto value{ 3 };

        auto pos = std::ranges::find(values, value);

        if (pos == values.end()) {
            std::println("Value {} not found!", value);
        }
        else {
            std::println("Value {} found!", *pos);
        }
    }

    void ranges_dangling_iterators()
    {
        ranges_dangling_iterators_01();
        ranges_dangling_iterators_02();
    }

    // =======================================================================
    // Keys View and Values View

    static void ranges_keys_view_and_values_view_01()
    {
        std::map<std::string, int> map{ 
            { "one",   1 }, 
            { "two",   2 },
            { "three", 3 }, 
            { "four",  4 }, 
            { "five",  5 } 
        };

        std::vector<std::string> keys{};

        std::transform(
            map.begin(),
            map.end(),
            std::back_inserter(keys),
            [] (const auto& elem) { return elem.first; }
        );

        for (const auto& key : keys) {
            std::print("{} ", key);
        }
        std::println();
    }

    static void ranges_keys_view_and_values_view_02()
    {
        std::map<std::string, int> map{
            { "one",   1 },
            { "two",   2 },
            { "three", 3 },
            { "four",  4 },
            { "five",  5 }
        };

        auto strings{ std::views::keys(map) };

        for (const auto& s : strings) { std::print("{} ", s); }
        std::println();
        
        for (const auto& s : std::views::keys(map)) { std::print("{} ", s); }
        std::println();

        auto keysView = map | std::views::keys;

        for (const auto& s : keysView) { 
            std::print("{} ", s);
        }
    }

    static void ranges_keys_view_and_values_view_03()
    {
        std::map<std::string, int> map{
            { "one",   1 },
            { "two",   2 },
            { "three", 3 },
            { "four",  4 },
            { "five",  5 }
        };

        std::vector<int> values{};

        std::transform(
            map.begin(),
            map.end(),
            std::back_inserter(values),
            [](const auto& elem) { return elem.second; }
        );

        for (const auto& value : values) {
            std::print("{} ", value);
        }
        std::println();
    }

    static void ranges_keys_view_and_values_view_04()
    {
        std::map<std::string, int> map{
            { "one",   1 },
            { "two",   2 },
            { "three", 3 },
            { "four",  4 },
            { "five",  5 }
        };

        auto numbers{ std::views::values(map) };

        for (const auto& s : numbers) { std::print("{} ", s); }
        std::println();

        for (const auto& s : std::views::values(map)) { std::print("{} ", s); }
        std::println();

        auto valuesView = map | std::views::values;

        for (const auto& v : valuesView) {
            std::print("{} ", v);
        }
    }

    void ranges_keys_view_and_values_view()
    {
        ranges_keys_view_and_values_view_01();
        ranges_keys_view_and_values_view_02();
        ranges_keys_view_and_values_view_03();
        ranges_keys_view_and_values_view_04();
    }

    // =======================================================================
    // std::ranges::common_view

    void ranges_common_view()
    {
        // std::vector<int> numbers = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
        // or
        auto numbers = std::views::iota(1) | std::views::take(10);
        
        auto evenNumbers = numbers
            | std::views::filter([](int n) { return n % 2 == 0; })
            | std::views::common;
        
        int sum{ std::accumulate(evenNumbers.begin(), evenNumbers.end(), 0) };
        
        std::print("Sum: {} ", sum);
    }

    // =======================================================================
    // all_of, any_of, none_of

    void ranges_all_of_any_of_none_of()
    {
        std::vector<int> numbers = { 2, 4, 6, 8, 10 };

        bool anyNegative = std::ranges::any_of(numbers, [](int x) { return x < 0; });    // false
        std::println("any_of:  {} ", anyNegative);
        
        bool noneNegative = std::ranges::none_of(numbers, [](int x) { return x < 0; });  // true
        std::println("none_of: {} ", noneNegative);
        
        bool allEven = std::ranges::all_of(numbers, [](int x) { return x % 2 == 0; });   //true
        std::println("all_of:  {} ", allEven);
    }

    // =======================================================================
    // example with std::variant: filtering of elements of a specific type

    void ranges_example_variant()
    {
        std::vector<std::variant<int, std::string>> mixedData = { 1, 2, "three", 4, "five", "six" };

        auto stringValues = mixedData 
            | std::views::filter([](const auto& var) { return std::holds_alternative<std::string>(var); }
        );
        
        for (const auto& str : stringValues) {
            std::print("{} ", std::get<std::string>(str));
        }
    }

    // =======================================================================
    // example with std::map: mapping elements to another type

    void ranges_example_unordered_map()
    {
        std::vector<int> numbers{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

        std::unordered_map<int, std::string> map{
            { 1, "one"   },
            { 2, "two"   },
            { 3, "three" },
            { 4, "four"  },
            { 5, "five"  }
        };

        auto result = numbers
            | std::views::filter([](auto n) { return n <= 5; })
            | std::views::transform([&](auto n) { return map[n]; });

        for (const auto& str : result) {
            std::print("{} ", str);
        }
    }
    
    // =======================================================================
    // example: trimming a string to alpha characters and converting
    //          the remainder to lower case letters

    void ranges_example_trim_alpha_tolower()
    {
        auto trimToWord = [](const auto& word) {

            auto not_is_alpha = [](char ch) {
                return !std::isalpha(ch);
                };

            auto to_lower = [](char ch) {
                return std::tolower(ch);
                };

            auto view = std::views::all(word)
                | std::views::drop_while(not_is_alpha)
                | std::views::reverse
                | std::views::drop_while(not_is_alpha)
                | std::views::reverse
                | std::views::transform(to_lower)
                | std::ranges::to<std::string>();

            std::string result{ view.begin(), view.end() };

            return result;
        };

        std::string word{ "123HELLO456" };
        std::println("Word: {}", word);

        word = trimToWord(word);
        std::println("Word: {}", word);
    }

    // =======================================================================
    // measuring run times:
    // cheap operations on a lot of data, all results are needed;
    // the cost is no longer the predicate, but moving data through memory;
    // "Sum of the doubled values of all numbers divisible by 3"
    // (use Release-Mode)

    static bool isDivisibleBy3(int n) { return n % 3 == 0; }
    
    static std::int64_t twice(int n) { return 2LL * n; }

    static void report(std::string_view name, std::int64_t checksum)
    {
        std::println("{}: checksum: {}", name, checksum);
    }

    static std::int64_t memoryBoundClassic(const std::vector<int>& numbers)
    {
        // intermediate container 1: ~1/3 of the data is written ...
        std::vector<int> divisible;
        std::copy_if(
            numbers.begin(), 
            numbers.end(), 
            std::back_inserter(divisible), 
            isDivisibleBy3
        );

        // intermediate container 2: ... and again, now with 8 byte elements
        std::vector<std::int64_t> doubled;
        std::transform(
            divisible.begin(), 
            divisible.end(), 
            std::back_inserter(doubled), 
            twice
        );

        // ... and everything is read a third time
        auto result = std::accumulate(
            doubled.begin(), 
            doubled.end(),
            std::int64_t{ 0 }
        );
        
        return result;
    }

    static std::int64_t memoryBoundRanges(const std::vector<int>& numbers)
    {
        auto pipeline = numbers
            | std::views::filter(isDivisibleBy3)
            | std::views::transform(twice);

        // one pass over the data, no allocations
        // needed: implicit conversion from int to std::int64_t
        std::int64_t sum = 0;
        for (auto n : pipeline) {
            sum += n;
        }

        return sum;
    }

    // For reference:
    // the hand-written fused loop, which is what the compiler
    // tries to turn the ranges pipeline into
    static std::int64_t memoryBoundHandwritten(const std::vector<int>& numbers)
    {
        std::int64_t sum = 0;
        for (int n : numbers) {
            if (n % 3 == 0) {
                sum += 2LL * n;
            }
        }
        return sum;
    }

    void ranges_example_measuring_runtimes()
    {
        constexpr int start = 1'000'000;
        constexpr int size = 5'000'000;

        // source data, creation is not part of the measurement
        std::vector<int> numbers(size);
        std::iota(
            numbers.begin(),
            numbers.end(),
            start
        );

        // ---------------------------------------------------------------
        // scenario uses much more data, so the vectors do not fit into the CPU cache
        std::println("Scenario: memory-bound, cheap operations, all results needed");
        std::println();

        std::vector<int> bigNumbers(100'000'000);
        std::iota(
            bigNumbers.begin(), 
            bigNumbers.end(), 
            0
        );
        std::println("Source: {} numbers", bigNumbers.size());

        {
            ScopedTimer guard;
            std::int64_t checksum = 0;
            checksum = memoryBoundClassic(bigNumbers);
            report("STL           ", checksum);
        }

        std::println();

        {
            ScopedTimer guard;
            std::int64_t checksum = 0;
            checksum = memoryBoundRanges(bigNumbers);
            report("std::ranges   ", checksum);
        }

        std::println();

        {
            ScopedTimer guard;
            std::int64_t checksum = 0;
            checksum = memoryBoundHandwritten(bigNumbers);
            report("hand-written ", checksum);
        }
    }
}

int main_overview()
{
    using namespace Ranges_Overview;

   // comparison_iterators_vs_ranges();
   // ranges_example_concepts();
   // ranges_views_and_range_adaptors();
   // ranges_views();

   // ranges_views_and_range_adaptors();
   // ranges_views_and_range_adaptors_two_similar_notations();
   // ranges_views_and_pipelines_conceptual_example();
   // ranges_views_and_pipelines_real_world_example();
   // ranges_views_and_pipelines_another_real_world_example();

   // ranges_range_adaptors_objects();
   // ranges_range_adaptors();
   // ranges_range_adaptors_classic();
   // ranges_composition_of_views();
   // ranges_writing_view ();
   // ranges_lazy_evaluation();
   // ranges_eager_evaluation();
   // ranges_bounded_vs_unbounded_range();
   // ranges_lazy_primes();
   // ranges_projections();
   // ranges_sentinels();
   // ranges_dangling_iterators();
   // ranges_keys_view_and_values_view();
   // ranges_common_view();
   // ranges_all_of_any_of_none_of();
   // ranges_example_variant();
   // ranges_example_unordered_map();
   // ranges_example_trim_alpha_tolower();
   // ranges_example_measuring_runtimes();

    return 0;
}

// ===========================================================================
// End-of-File
// ===========================================================================

