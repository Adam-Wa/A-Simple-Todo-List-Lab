#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>

#include "../src/TodoList.hpp"

TEST_CASE("Portfolio Requirements") {
    TodoList list;

    SECTION("Blank Task Rejection") {
        list.add("");
        list.add("   ");
        REQUIRE(list.size() == 0);
    }

    SECTION("Duplicate Task Logic") {
        list.add("Milk");
        list.add("Milk"); // Should reject (incomplete)
        REQUIRE(list.size() == 1);

        list.complete("Milk");
        list.add("Milk"); // Should allow (previous is complete)
        REQUIRE(list.size() == 2);
    }

    SECTION("Tag Filtering") {
        list.add("Homework", {"school", "cs"});
        list.add("Gym", {"health"});
        // Verification is done via console output in driver,
        // but here we ensure size and storage work.
        REQUIRE(list.size() == 2);
    }
}