#ifndef _FIXED_MEMORY_POOL_
#define _FIXED_MEMORY_POOL_

#include <memory>
#include <iostream>
#include <mutex>

class FixedMemoryPool {
public:
    FixedMemoryPool(size_t blockSize, size_t blockCount);

    ~FixedMemoryPool();

    // 禁用拷贝，防止多个对象管理同一份资源
    FixedMemoryPool(const FixedMemoryPool&) = delete;
    FixedMemoryPool& operator=(const FixedMemoryPool&) = delete;

    // 分配接口
    void* allocate();

    // 释放接口
    void deallocate(void* ptr);

private:
    size_t m_blockSize;
    size_t m_blockCount;
    char* m_rawMemory = nullptr;  // 指向申请的大块内存的起始位置
    char* m_freeList = nullptr;   // 空闲链表的头指针
    std::mutex poolMutex; // 保护整个内存池的互斥锁

};

// 为从FixedMemoryPool分配的对象定义自定义删除器
struct PoolDeleter {
    PoolDeleter(FixedMemoryPool& pool) : m_pool(pool) {}
    
    void operator()(void* ptr) const {
        m_pool.deallocate(ptr);
    }
private:
    FixedMemoryPool& m_pool;
};

// 使用这个删除器的unique_ptr别名模板
template <typename T>
using PoolUniquePtr = std::unique_ptr<T, PoolDeleter>;

template <typename T, typename... Args>
std::unique_ptr<T, PoolDeleter> make_unique_from_pool(FixedMemoryPool& pool, Args&&... args) {
    // 1. 从内存池分配原始内存
    void* mem = pool.allocate();
    if (mem == nullptr) {
        throw std::bad_alloc();
    }
    // 2. 在分配的内存上构造对象
    T* obj = new (mem) T(std::forward<Args>(args)...);
    // 3. 返回unique_ptr，并绑定自定义删除器
    return std::unique_ptr<T, PoolDeleter>(obj, PoolDeleter(pool));
}

#endif
