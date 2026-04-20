#include "TodoList.hpp"
#include <iostream>
#include <algorithm>

void TodoList::add(std::string desc, std::vector<std::string> tags) {
    // 1 Credit: Reject Blank Tasks
    if (desc.empty() || desc.find_first_not_of(" \t\n\r") == std::string::npos) {
        std::cout << ">> [REJECTED]: Task description cannot be empty or just whitespace.\n";
        return;
    }

    // 2 Credits: Reject Duplicate Tasks (if incomplete)
    for (const auto& t : tasks) {
        if (t.description == desc && !t.isDone) {
            std::cout << ">> [REJECTED]: An incomplete task with this name already exists.\n";
            return;
        }
    }

    tasks.push_back({desc, false, tags});
    std::cout << ">> [SUCCESS]: Task added.\n";
}

void TodoList::complete(std::string desc) {
    bool found = false;
    for (auto& t : tasks) {
        if (t.description == desc) {
            t.isDone = true;
            found = true;
        }
    }

    if (found) {
        std::cout << ">> [SUCCESS]: Task(s) marked complete.\n";
    } else {
        std::cout << ">> [ERROR]: No task found with description: " << desc << "\n";
    }
}

void TodoList::all() const {
    if (tasks.empty()) {
        std::cout << "The list is empty.\n";
        return;
    }
    for (const auto& t : tasks) {
        std::cout << "[" << (t.isDone ? "X" : " ") << "] " << t.description;
        if (!t.tags.empty()) {
            std::cout << " (Tags: ";
            for (size_t i = 0; i < t.tags.size(); ++i) {
                std::cout << t.tags[i] << (i == t.tags.size() - 1 ? "" : ", ");
            }
            std::cout << ")";
        }
        std::cout << "\n";
    }
}

void TodoList::complete() const {
    bool found = false;
    for (const auto& t : tasks) {
        if (t.isDone) {
            std::cout << "[X] " << t.description << "\n";
            found = true;
        }
    }
    if (!found) std::cout << "No completed tasks.\n";
}

void TodoList::incomplete() const {
    bool found = false;
    for (const auto& t : tasks) {
        if (!t.isDone) {
            std::cout << "[ ] " << t.description << "\n";
            found = true;
        }
    }
    if (!found) std::cout << "No incomplete tasks.\n";
}

void TodoList::filterByTag(std::string tag) const {
    bool found = false;
    for (const auto& t : tasks) {
        if (std::find(t.tags.begin(), t.tags.end(), tag) != t.tags.end()) {
            std::cout << "[" << (t.isDone ? "X" : " ") << "] " << t.description << "\n";
            found = true;
        }
    }
    if (!found) std::cout << "No tasks found with tag '" << tag << "'.\n";
}

void TodoList::clear() {
    tasks.clear();
    std::cout << ">> [SUCCESS]: List cleared.\n";
}