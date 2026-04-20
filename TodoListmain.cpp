#include <iostream>
#include <string>
#include <limits>
#include <sstream>
#include "src/TodoList.hpp"

int main() {
    TodoList myList;
    int choice;

    while (true) {
        std::cout << "\n--- TODO MANAGER ---\n";
        std::cout << "1. Add Task\n2. Complete Task\n3. View All\n4. Filter by Tag\n5. Clear All\n6. Exit\n";
        std::cout << "Selection: ";

        if (!(std::cin >> choice)) {
            std::cout << ">> [INVALID]: Please enter a number between 1 and 6.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 6) break;

        std::string input, tagPart;
        if (choice == 1) {
            std::cout << "Task Name: ";
            std::getline(std::cin, input);
            std::cout << "Tags (comma separated): ";
            std::getline(std::cin, tagPart);

            std::vector<std::string> tags;
            std::stringstream ss(tagPart);
            std::string item;
            while (std::getline(ss, item, ',')) {
                // Trim potential spaces from tags
                size_t first = item.find_first_not_of(' ');
                if (first != std::string::npos) {
                    size_t last = item.find_last_not_of(' ');
                    tags.push_back(item.substr(first, (last - first + 1)));
                }
            }
            myList.add(input, tags);
        }
        else if (choice == 2) {
            std::cout << "Name of task to complete: ";
            std::getline(std::cin, input);
            myList.complete(input);
        }
        else if (choice == 3) {
            myList.all();
        }
        else if (choice == 4) {
            std::cout << "Enter tag: ";
            std::getline(std::cin, input);
            myList.filterByTag(input);
        }
        else if (choice == 5) {
            myList.clear();
        }
        else {
            std::cout << ">> [INVALID]: Choice must be 1-6.\n";
        }
    }

    std::cout << "Exiting program...\n";
    return 0;
}