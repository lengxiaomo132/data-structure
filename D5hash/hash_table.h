// hash_table.h
#pragma once
#include <cstddef>
#include <iostream>

//该版本缺少used_ 计数、put 优先复用墓碑、探测上界
//有已知缺陷：删掉链中间的元素后，后面的元素会找不到。
class HashTable
{
private:
    struct Entry
    {
        int key = 0;
        int value = 0;
        bool occupied = false; // 这个槽有没有数据
        bool deleted = false;  // 墓碑标记（删除时用）
    };

    Entry *entries_ = nullptr;
    std::size_t capacity_ = 0;
    std::size_t size_ = 0; // 存了多少

    // 哈希函数：把 key 映射到 [0, capacity_) 范围内
    std::size_t hash(int key) const
    {
        return static_cast<std::size_t>(key) % capacity_;
        // static_cast<std::size_t>(key)类型转换函数，
        // 负数转换成size_t溢出成（2^64 + int），
        // 把int转换成size_t，明确意图使得编译器不报错。
    }

public:
    HashTable() = default;
    ~HashTable() { delete[] entries_; }

    // 拷贝依旧先ban
    HashTable(const HashTable &) = delete;
    HashTable &operator=(const HashTable &) = delete;

    // getter
    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }

    // 基本操作
    void put(int key, int value) // 找key相同的槽或新建，插入数据
    {
        // 需要就扩容（负载 > 0.7）
        if (needs_grow())
            grow();
        // key哈希映射到数组下标idx
        std::size_t idx = hash(key);
        // 从对应idx往后找可用槽
        while (entries_[idx].occupied && // 被占用
               !entries_[idx].deleted && // 不是墓碑
               entries_[idx].key != key) // key不对
            idx = (idx + 1) % capacity_; // 跳到下一个槽，绕圈
        // 三种情况
        if (entries_[idx].occupied && // 被占用
            !entries_[idx].deleted)   // 不是墓碑
        {
            entries_[idx].value = value; // 说明是key对应的活槽，直接更新值
        }
        else // 否则说明新槽或死槽，可以覆写
        {
            entries_[idx].key = key;       // 插入key
            entries_[idx].value = value;   // 赋值
            entries_[idx].occupied = true; // 占用
            entries_[idx].deleted = false; // 不是墓碑
            ++size_;
        }
    }
    int *get(int key) // 找到返回指针，找不到返回 nullptr
    {
        if (capacity_ == 0)
            return nullptr;

        std::size_t idx = hash(key);

        // 找对应槽
        while (entries_[idx].occupied &&
               !entries_[idx].deleted &&
               entries_[idx].key != key)
            idx = (idx + 1) % capacity_;

        // 没有就返回nullptr
        if (!entries_[idx].occupied || entries_[idx].deleted)
            return nullptr;
        // 有就引用
        return &entries_[idx].value;
    }
    bool remove(int key)
    {
        if (capacity_ == 0)
            return false;

        std::size_t idx = hash(key);

        // 依旧 线性遍历 找对应槽
        while (entries_[idx].occupied &&
               !entries_[idx].deleted &&
               entries_[idx].key != key)
            idx = (idx + 1) % capacity_;

        // 空的 或者 是墓碑的 出现就说明没有这个key对应的槽
        if (!entries_[idx].occupied || entries_[idx].deleted)
            return false;

        entries_[idx].deleted = true; // 标记墓碑
        --size_;
        return true;
    }

private:
    // 在负载>0.7时需要扩容
    bool needs_grow() const { return capacity_ == 0 || (size_ + 1) * 10 > capacity_ * 7; }
    void grow()
    {
        // 扩容，把老数据备份
        std::size_t new_cap = (capacity_ == 0) ? 8 : capacity_ * 2;
        Entry *old_entries = entries_;
        std::size_t old_cap = capacity_;
        // 创建新数组Entry
        entries_ = new Entry[new_cap];
        capacity_ = new_cap;
        size_ = 0;
        // 把老数据填入，删掉临时备份
        for (std::size_t i = 0; i < old_cap; ++i)
        {
            if (old_entries[i].occupied &&
                !old_entries[i].deleted)
                put(old_entries[i].key, old_entries[i].value);
        }
        delete[] old_entries;
    }
};