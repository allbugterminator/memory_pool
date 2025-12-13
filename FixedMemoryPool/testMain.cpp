#include <chrono>
#include <iostream>
#include "FixedMemoryPool.h"

class TestObject {
    int data[10000]; // 一个稍微有点大的对象
};

void test_standard_new_delete(int iterations) {
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        TestObject* obj = new TestObject();
        delete obj;
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Standard new/delete took: " << duration.count() << " ms" << std::endl;
}

void test_memory_pool(int iterations) {
    FixedMemoryPool pool(sizeof(TestObject), iterations); // 预分配足够块
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; ++i) {
        TestObject* obj = static_cast<TestObject*>(pool.allocate());
        pool.deallocate(obj);
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Memory pool took: " << duration.count() << " ms" << std::endl;
}

int main() {
    const int iter_count = 1000;
    // test_standard_new_delete(iter_count);
    test_memory_pool(iter_count);
    return 0;
}