// ===========================================================================
// Ranges_03_Examples_Real_World.cpp
// ===========================================================================

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <list>
#include <numeric>
#include <print>
#include <ranges>
#include <sstream>
#include <string>
#include <variant>
#include <vector>

namespace
{
    // =======================================================================

    struct Book
    {
        std::string m_title;
        std::string m_author;
        int m_year;
        double m_price;
    };

    std::list<Book> books
    {
        Book{ "C", "Dennis Ritchie", 1972, 11.99 } ,
        Book{ "Java", "James Gosling", 1995, 19.99 },
        Book{ "C++", "Bjarne Stroustrup", 1985, 20.00 },
        Book{ "C#", "Anders Hejlsberg", 2000, 29.99 }
    };

    void ranges_example_01_filterMapReduce_01()
    {
        // demonstrating 'Filter-Map-Reduce' Pattern
        auto titles = books
            | std::ranges::views::filter([](auto&& b) { return b.m_year >= 1990; })  // filter books which appeared 1990 or later
            | std::ranges::views::transform([](auto&& b) -> const std::string& { return b.m_title; });     // extract book title

        // reduce to result string, e.g. comma separated list
        auto result = std::accumulate(
            std::begin(titles),
            std::end(titles),
            std::string{},
            [](const std::string& a, auto&& b) {
                std::stringstream oss;
                if (a.empty()) {
                    oss << b;
                }
                else {
                    oss << a << ", " << b;
                }
                return oss.str();
            }
        );

        std::println("Result: {}", result);
    }

    // =======================================================================

    void ranges_example_01_filterMapReduce_02()
    {
        // demonstrating 'Filter-Map-Reduce' Pattern
        auto titles = books
            | std::ranges::views::filter([](auto&& b) { return b.m_year >= 1990; })  // filter books which appeared 1990 or later
            | std::ranges::views::transform(&Book::m_title);                         // map to book title

        // reduce to result string using std::ranges::fold_left
        auto result = std::ranges::fold_left(
            titles,
            std::string{},
            [](std::string s, const std::string& title) {
                if (!s.empty()) {
                    s += ", ";
                }
                s += title;
                return s;
            }
        );

        std::println("Result: {}", result);
    }

    void ranges_example_01_filterMapReduce_03()
    {
        // demonstrating 'Filter-Map-Reduce' Pattern in one step
        auto titles = books
            | std::ranges::views::filter([](auto&& b) { return b.m_year >= 1990; })  // filter books which appeared 1990 or later
            | std::ranges::views::transform(&Book::m_title)                          // map to book title
            | std::views::join_with(std::string_view{ ", " })
            | std::ranges::to<std::string>();

        std::println("Result: {}", titles);
    }
    
    void ranges_example_01_filterMapReduce()
    {
        ranges_example_01_filterMapReduce_01();
        ranges_example_01_filterMapReduce_02();
        ranges_example_01_filterMapReduce_03();
    }

    // =======================================================================

    int binaryToDecimal(const std::vector<std::uint8_t>& digits) {

        std::println("> Input:          {}", digits);

        // reverse the digits, so that the first one belongs to 2^0
        auto reversed = digits | std::views::reverse;
        std::println("> Input reversed: {}", reversed);

        // generate the exponents 0, 1, 2, 3, 4, 5, 6, 7, ...
        auto exponents = std::views::iota(0, static_cast<int>(digits.size()));
        std::println("> Exponents :     {}", exponents);

        // turn the exponents into powers of two: 1, 2, 4, 8, 16, 32, 64, 128, ...
        auto powers = exponents
            | std::views::transform([](int e) { return 1 << e; });
        std::println("> Powers of 2:    {}", powers);

        // multiply element by element ...
        auto products = std::views::zip_transform(std::multiplies{}, reversed, powers);
        std::println("> Multiplies:     {}", products);

        //    ... and add up the products
        return std::ranges::fold_left(products, 0, std::plus{});
    }

    void ranges_example_02_binaryToDecimalConversion()
    {
        const std::vector<std::uint8_t> binary{ 1, 1, 1, 0 };
        std::println("Binary values:    {}", binary);

        auto decimal{ binaryToDecimal(binary) };
        std::println("Decimal: {}", decimal);
    }

    // =======================================================================

    std::string_view csv =
        "id,name,score\n"
        "101,Jack,95\n"
        "102,Anton,82\n"
        "103,Clive,91\n"
        "104,Anna,98\n"
        "105,Tom,87";

    auto getName = [](auto line) -> std::string_view {
        auto cols = std::string_view{ line } | std::views::split(',') | std::views::drop(1);
        return std::string_view{ *cols.begin() };
        };

    void ranges_example_03_csv_files_01()
    {
        auto second_column = csv
            | std::views::split('\n')             // split into lines
            | std::views::drop(1)                 // skip header row  
            | std::views::transform(getName)      // extract 2nd column ("name")
            | std::views::enumerate;              // number the rows

        for (auto&& [row, name] : second_column) {
            std::println("Row {}: {}", row, name);
        }
    }

    void ranges_example_03_csv_files_02()
    {
        auto second_column = csv
            | std::views::split('\n')                                             // split into lines
            | std::views::drop(1)                                                 // skip header row
            | std::views::transform([](auto line) -> std::string_view {           // extract 2nd column ("name")
            auto cols = line | std::views::split(',') | std::views::drop(1);
            return std::string_view(*cols.begin());
                })
            | std::views::enumerate;                                              // number the rows

        for (auto&& [row, name] : second_column) {
            std::println("Row {}: {}", row, name);
        }
    }

    // =======================================================================

    struct Student
    {
        std::string_view name;   // points into the original text
        int score{};
    };

    Student parse(std::string_view line) {

        auto parts = line | std::views::split(',') | std::views::drop(1);   // skip the id
        auto it = parts.begin();

        // first sub range
        auto part = *it;
        std::string_view name{ part.begin(), part.end() };

        // second sub range
        ++it;
        part = *it;
        std::string_view number{ part.begin(), part.end() };

        Student s{ name };
        std::from_chars(number.data(), number.data() + number.size(), s.score);
        return s;
    }

    void ranges_example_03_csv_files_03()
    {
        auto students = csv
            | std::views::split('\n')
            | std::views::transform([](auto parts) { return std::string_view(parts); })
            | std::views::filter([](std::string_view line) { return !line.empty(); })
            | std::views::transform(parse)
            | std::ranges::to<std::vector>();

        auto best = std::ranges::max(students, {}, &Student::score);

        std::println("Best: {} ({})", best.name, best.score);   // Best: Anna (98)
    }


    void ranges_example_03_csv_files()
    {
        ranges_example_03_csv_files_01();
        ranges_example_03_csv_files_02();
        ranges_example_03_csv_files_03();
    }

    // =======================================================================
    // example with std::variant: filtering of elements of a specific type

    void ranges_example_04_variant_01()
    {
        std::vector<std::variant<int, std::string>> mixedData = {
            1, 2, "three", 4, "five", "six"
        };

        auto someVariants = mixedData
            | std::views::filter([](const auto& var) { return std::holds_alternative<std::string>(var); });

        // someVariants is a (limited) range of std::variant<int, std::string> elements, 
        // so std::println doesn't work
        for (const auto& str : someVariants) {
            std::print("{} ", std::get<std::string>(str));
        }
        std::println();
    }

    void ranges_example_04_variant_02()
    {
        std::vector<std::variant<int, std::string>> mixedData = {
            1, 2, "three", 4, "five", "six"
        };

        auto stringValues = mixedData
            | std::views::filter([](const auto& var) { return std::holds_alternative<std::string>(var); })
            | std::views::transform([](const auto& var) -> const std::string& { return std::get<std::string>(var); });

        std::println("{} ", stringValues);
    }

    void ranges_example_04_variant()
    {
        ranges_example_04_variant_01();
        ranges_example_04_variant_02();
    }

    // =======================================================================
    // example with std::map: mapping elements to another type

    void ranges_example_05_unordered_map()
    {
        std::vector<int> numbers{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

        std::unordered_map<int, std::string> map{
            { 1, "one" },
            { 2, "two" },
            { 3, "three" },
            { 4, "four" },
            { 5, "five" }
        };

        auto result = numbers
            | std::views::filter([](auto n) { return n <= 5; })
            | std::views::transform([&](auto n) { return map[n]; });

        std::println("{} ", result);
    }

    // =======================================================================
    // example: trimming a string to alpha characters and converting
    //          the remainder to lower case letters

    void ranges_example_06_trim_alpha_tolower()
    {
        auto trimToWord = [](const auto& word) {

            auto notIsAlpha = [](unsigned char ch) {
                return !std::isalpha(ch);
                };

            auto toLower = [](unsigned char ch) {
                return static_cast<char>(std::tolower(ch));
                };

            auto view = std::views::all(word)
                | std::views::drop_while(notIsAlpha)
                | std::views::reverse
                | std::views::drop_while(notIsAlpha)
                | std::views::reverse
                | std::views::transform(toLower);

            return std::string{ view.begin(), view.end() };
            };

        std::string word{ "123HELLO456" };
        std::println("Word: {}", word);

        word = trimToWord(word);
        std::println("Word: {}", word);
    }

    // =======================================================================
    // example: Determine the number of substrings (words) in a string
    
    void ranges_example_07_number_of_substrings_in_a_string()
    {
        std::string_view text{ "The quick brown fox jumps over the lazy dog" };

        auto words = text
            | std::views::split(' ')
            | std::views::filter([](auto&& part) { return !std::ranges::empty(part); });

        auto count = static_cast<std::size_t>(std::ranges::distance(words));

        std::println("{}", count);
    }
        
    // =======================================================================
    // print all Roman numerals from 1 to 50

    std::string toRoman(int value)
    {
        static constexpr std::array<std::pair<int, std::string_view>, 13> romans
        {{
            { 1000, "M" },
            { 900, "CM" },
            { 500, "D" },
            { 400, "CD" },
            { 100, "C" },
            { 90, "XC" },
            { 50, "L" },
            { 40, "XL" },
            { 10, "X" },
            { 9, "IX" },
            { 5, "V" },
            { 4, "IV" },
            { 1, "I" }
        }};

        std::string result{};

        for (auto const& [decimal, roman] : romans)
        {
            while (value >= decimal)
            {
                result += roman;
                value -= decimal;
            }
        }

        return result;
    }

    // =======================================================================
    // print all Roman numerals from 1 to 50


    constexpr bool isLeap(const int year)
    {
        return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
    }

    // 0 = Sunday, ..., 6 = Saturday (Gauss's formula for January 1st)
    constexpr int firstWeekdayOf(const int year)
    {
        return (1 + 5 * ((year - 1) % 4) + 4 * ((year - 1) % 100) + 6 * ((year - 1) % 400)) % 7;
    }


    void ranges_example_08_roman_numbers()
    {
        using namespace std::string_view_literals;

        auto view = std::views::iota(1, 51)
            | std::views::transform([](auto i) { return toRoman(i); });

       std::println("{}", view);

       auto formatted = view
           | std::views::transform([](std::string_view s) { return std::format("{:?}", s); })
           | std::views::join_with(",\n"sv)
           | std::ranges::to<std::string>();

       std::println("[\n{}\n]", formatted);
    }

    void ranges_example_09_calendar()
    {
        const auto namesOfMonths = {
            "January", "February", "March", "April", "May", "June", "July",
            "August", "September", "October", "November", "December"
        };

        std::print("Enter year: ");
        int year = 0;
        std::cin >> year;
        std::println();

        const auto firstWeekday = firstWeekdayOf(year);

        auto daysPerMonth = std::views::repeat(std::views::iota(1, 8))
            | std::views::join
            | std::views::take(12)
            | std::views::transform([](int n) { return n % 2 + 30; })
            | std::ranges::to<std::vector>();

        daysPerMonth[1] -= isLeap(year) ? 1 : 2;

        std::println("daysPerMonth: {}", daysPerMonth);
        std::println();

        std::vector<int> firstWeekdaysPerMonth(daysPerMonth.size());

        std::exclusive_scan(
            daysPerMonth.begin(),
            daysPerMonth.end(),
            firstWeekdaysPerMonth.begin(),
            firstWeekday
        );

        std::println("firstWeekdaysPerMonth: {}", firstWeekdaysPerMonth);
        std::println();

        for (int& weekday : firstWeekdaysPerMonth) weekday %= 7;

        std::println("firstWeekdaysPerMonth: {}", firstWeekdaysPerMonth);
        std::println();

        auto zippedView = std::views::zip(namesOfMonths, daysPerMonth, firstWeekdaysPerMonth);
        std::println("View: [\n{}\n]", zippedView);
        std::println();

        for (const auto [month_name, days, start] : zippedView) {
            std::println("\n{}\n Sun Mon Tue Wed Thu Fri Sat", month_name);
            std::print("{:{}}", "", 4 * start);

            // pairs of (day, weekday), split into weeks
            auto weeks = std::views::zip(
                std::views::iota(1, days + 1),
                std::views::iota(start, start + days)
                | std::views::transform([](int n) { return n % 7; }))
                | std::views::chunk_by([](auto lhs, auto rhs) {
                    return std::get<1>(lhs) < std::get<1>(rhs);
                }
            );

            for (auto week : weeks) {
                for (const auto [day, weekday] : week) {
                    std::print("{:4}", day);
                }
                std::println();
            }
        }
    }
}

void ranges_04_examples_real_world()
{
     ranges_example_01_filterMapReduce();
     ranges_example_02_binaryToDecimalConversion();
     ranges_example_03_csv_files();
     ranges_example_04_variant();
     ranges_example_05_unordered_map();
     ranges_example_06_trim_alpha_tolower();
     ranges_example_07_number_of_substrings_in_a_string();
     ranges_example_08_roman_numbers();
     ranges_example_09_calendar();
}

// ===========================================================================
// End-of-File
// ===========================================================================
