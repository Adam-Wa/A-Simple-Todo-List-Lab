#include <string>
#include <vector>

struct Task {
    std::string description;
    bool isDone;
    std::vector<std::string> tags;
};

class TodoList {
public:
    void add(std::string desc, std::vector<std::string> tags = {});
    void complete(std::string desc);
    void all() const;
    void complete() const;
    void incomplete() const;
    void filterByTag(std::string tag) const;
    void clear();
    size_t size() const { return tasks.size(); }

private:
    std::vector<Task> tasks;
};
