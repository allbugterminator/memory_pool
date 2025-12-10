#include "FixedMemoryPool.h"

// 使用示例：一个简单的结构体
struct MyObject {
    int data[4];
    double value;
};

int main() {
    // 创建一个用于分配MyObject对象的内存池
    FixedMemoryPool pool(sizeof(MyObject), 10);
    
    // 1、从池中分配对象内存
    MyObject* obj1 = static_cast<MyObject*>(pool.allocate());
    MyObject* obj2 = static_cast<MyObject*>(pool.allocate());
    // 2、用自定义删除器的unique_ptr来管理，删除时会自动调用析构函数并归还内存到池中
    PoolUniquePtr<MyObject> objPtr(obj2, PoolDeleter(pool));

    // 3、使用辅助函数创建对象
    auto objPtr2 = make_unique_from_pool<MyObject>(pool);
    
    if (obj1 && objPtr) {
        obj1->value = 3.14;
        obj1->data[0] = 0;
        obj1->data[1] = 1;
        obj1->data[2] = 2;
        obj1->data[3] = 3;
        objPtr->value = 2.71;
        objPtr2->value = 1.23;
        for (int i = 0; i < 4; i ++) {
            objPtr->data[i] = obj1->data[i] << 1;
            objPtr2->data[i] = objPtr->data[i] << 1;
        }

        std::cout << "obj1 ptr: " << obj1 << std::endl;
        std::cout << "obj1->value: " << obj1->value << std::endl;
        for (int i = 0; i < 4; i ++) {
            std::cout << "obj1->data[" << i << "]: " << obj1->data[i] << std::endl;
        }

        std::cout << "objPtr ptr: " << objPtr.get() << std::endl;
        std::cout << "objPtr->value: " << objPtr->value << std::endl;
        for (int i = 0; i < 4; i ++) {
            std::cout << "objPtr->data[" << i << "]: " << objPtr->data[i] << std::endl;
        }

        std::cout << "objPtr2 ptr: " << objPtr2.get() << std::endl;
        std::cout << "objPtr2->value: " << objPtr2->value << std::endl;
        for (int i = 0; i < 4; i ++) {
            std::cout << "objPtr2->data[" << i << "]: " << objPtr2->data[i] << std::endl;
        }
    }
    
    // 将内存归还给池
    pool.deallocate(obj1);
    // pool.deallocate(obj2);
    
    // main函数结束时，pool的析构函数会自动调用，释放所有内存。
    return 0;
}