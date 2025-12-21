#include "FixedMemoryPool.h"

FixedMemoryPool::FixedMemoryPool(size_t blockSize, size_t blockCount)
    : m_blockSize(blockSize)
    , m_blockCount(blockCount)
{
    // 一次性申请大块内存
    m_rawMemory = static_cast<char*>(new char[m_blockSize * m_blockCount]);

    // 初始化空闲链表
    char *p = m_rawMemory;
    for (size_t i = 0; i < m_blockCount - 1; i ++) {
        // 将当前块的前sizeof(char*)字节，设置为下一块的地址
        *reinterpret_cast<char**>(p) = p + m_blockSize;
        p += m_blockSize;
    }

    *reinterpret_cast<char**>(p) = nullptr;

    m_freeList = m_rawMemory;
    std::cout << "MemoryPool constructed. Pre-allocated " << m_blockCount << " blocks.\n";
}

FixedMemoryPool::~FixedMemoryPool() {
    delete[](m_rawMemory);
    m_rawMemory = nullptr;
    m_freeList = nullptr;
    std::cout << "MemoryPool destroyed. All memory released.\n";
}

void* FixedMemoryPool::allocate() {
    if (m_freeList == nullptr) {
        return nullptr;
    }

    std::lock_guard<std::mutex> lock(poolMutex); // 加锁

    // 从空闲链表头部取出一块
    void* result = m_freeList;
    // 将头指针指向下一个空闲块
    m_freeList = *reinterpret_cast<char**>(m_freeList);
    return result;
}

void FixedMemoryPool::deallocate(void* ptr) {
    if (ptr == nullptr) {
        return;
    }

    std::lock_guard<std::mutex> lock(poolMutex); // 加锁

    // std::cout << "ptr: " << ptr << ", deallocate." << std::endl;

    *reinterpret_cast<char**>(ptr) = m_freeList;
    m_freeList = static_cast<char*>(ptr);
}