// ===========================================================================
// Ranges_04_Examples_Real_World.cpp
// ===========================================================================

#include <algorithm>
#include <cstddef>
#include <functional>
#include <list>
#include <numeric>
#include <print>
#include <ranges>
#include <sstream>
#include <string>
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

    void example_01_filterMapReduce_01()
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

    void example_01_filterMapReduce_02()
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

    void example_01_filterMapReduce_03()
    {
        // demonstrating 'Filter-Map-Reduce' Pattern in one step
        auto titles = books
            | std::ranges::views::filter([](auto&& b) { return b.m_year >= 1990; })  // filter books which appeared 1990 or later
            | std::ranges::views::transform(&Book::m_title)                          // map to book title
            | std::views::join_with(std::string_view{ ", " })
            | std::ranges::to<std::string>();

        std::println("Result: {}", titles);
    }
    
    void example_01_filterMapReduce()
    {
        example_01_filterMapReduce_01();
        example_01_filterMapReduce_02();
        example_01_filterMapReduce_03();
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

    void example_02_binaryToDecimalConversion()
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

    void example_03_csv_files_01()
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

    void example_03_csv_files_02()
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

    void example_03_csv_files_03()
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


    void example_03_csv_files()
    {
        example_03_csv_files_01();
        example_03_csv_files_02();
        example_03_csv_files_03();
    }

    // =======================================================================
}

void ranges_examples_real_world()
{
    //example_01_filterMapReduce();
    //example_02_binaryToDecimalConversion();
    example_03_csv_files();
}

// ===========================================================================
// End-of-File
// ===========================================================================
