#include <memory>
#include <tuple> // for std::ignore
#include <cassert> // for ASSERT macro usually

// 假设 ASSERT 是一个宏，类似 assert
#ifndef ASSERT
#include <cassert>
#define ASSERT(cond, msg) assert(cond && msg)
#endif

int main(int argc, char **argv) {
    auto shared = std::make_shared<int>(10);
    std::shared_ptr<int> ptrs[]{shared, shared, shared};

    std::weak_ptr<int> observer = shared;
    ASSERT(observer.use_count() == 3, ""); // 注意：这段原题自带的断言在标准C++中其实有点问题（详见下方解释）

    ptrs[0].reset();
    ASSERT(observer.use_count() == 2, "");

    ptrs[1] = nullptr;
    ASSERT(observer.use_count() == 1, "");

    // --- 下面是需要填空的部分 ---

    // 1. ptrs[2] 指向新对象，原对象引用计数 -1
    ptrs[2] = std::make_shared<int>(*shared);
    ASSERT(observer.use_count() == 1, "");

    // 2. 重新分发 shared，并发生一次移动
    ptrs[0] = shared;
    ptrs[1] = shared;
    ptrs[2] = std::move(shared);
    ASSERT(observer.use_count() == 3, "");

    // 3. std::ignore 陷阱与自我移动
    std::ignore = std::move(ptrs[0]);
    ptrs[1] = std::move(ptrs[1]);
    ptrs[1] = std::move(ptrs[2]);
    ASSERT(observer.use_count() == 2, "");

    // 4. lock 获取所有权
    shared = observer.lock();
    ASSERT(observer.use_count() == 3, "");

    // 5. 全部清空
    shared = nullptr;
    for (auto &ptr : ptrs) ptr = nullptr;
    ASSERT(observer.use_count() == 0, "");

    // 6. 对象已销毁，lock 失败
    shared = observer.lock();
    ASSERT(observer.use_count() == 0, "");

    return 0;
}