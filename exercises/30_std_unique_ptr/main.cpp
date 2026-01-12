#include "../exercise.h"
#include <cstring>
#include <memory>
#include <string>
#include <vector>

// READ: `std::unique_ptr` <https://zh.cppreference.com/w/cpp/memory/unique_ptr>

std::vector<std::string> RECORDS; // 收集已析构资源的记录序列

class Resource {
    std::string _records;

public:
    void record(char record) {
        _records.push_back(record);
    }

    ~Resource() {
        RECORDS.push_back(_records);
    }
};

using Unique = std::unique_ptr<Resource>;
Unique reset(Unique ptr) {
    if (ptr) ptr->record('r');
    return std::make_unique<Resource>();
}
Unique drop(Unique ptr) {
    if (ptr) ptr->record('d');
    return nullptr;
}
Unique forward(Unique ptr) {
    if (ptr) ptr->record('f');
    return ptr;
}

int main(int argc, char **argv) {
    std::vector<std::string> problems[3]; // 每组实验的析构记录

    drop(forward(reset(nullptr)));          // R1：reset 创建；forward 记 f；drop 记 d 并析构 => "fd"
    problems[0] = std::move(RECORDS);       // problems[0] = {"fd"}

    forward(drop(reset(forward(forward(reset(nullptr)))))); // R2：drop 先析构；R3：ffr 序列后析构
    problems[1] = std::move(RECORDS);                      // problems[1] = {"d", "ffr"}

    drop(drop(reset(drop(reset(reset(nullptr)))))); // R4：drop 先析构；R5：drop；R6：reset 延后析构
    problems[2] = std::move(RECORDS);              // problems[2] = {"d", "d", "r"}

    // ---- 不要修改以上代码 ----

    std::vector<const char *> answers[]{
        {"fd"},                   // R1: f -> forward, d -> drop
        {"d", "ffr"},           // R2: drop destroys; R3: forward-forward-reset sequence
        {"d", "d", "r"},       // R4: drop destroys; R5: drop; R6: reset cleans up last resource
    };

    // ---- 不要修改以下代码 ----

    for (auto i = 0; i < 3; ++i) {
        ASSERT(problems[i].size() == answers[i].size(), "wrong size");
        for (auto j = 0; j < problems[i].size(); ++j) {
            ASSERT(std::strcmp(problems[i][j].c_str(), answers[i][j]) == 0, "wrong location");
        }
    }

    return 0;
}
