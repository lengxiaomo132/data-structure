// chain_hash.h
#pragma once
#include <cstddef>

class ChainHash
{
private:
    struct Node
    {
        int key;
        int value;
        Node *next;
    };

    Node **buckets_ = nullptr; // 桶数组，每格是一条链的头，类型是指向Node指针的指针
    std::size_t bucket_count_ = 0;
    std::size_t size_ = 0;

    std::size_t hash(int key) const
    {
        return static_cast<std::size_t>(key) % bucket_count_;
    }

public:
    ChainHash() = default;
    ~ChainHash() // 要遍历每条链 delete
    {
        for (std::size_t i = 0; i < bucket_count_; ++i) // 外层走桶，内层走链
        {
            Node *cur = buckets_[i];
            while (cur != nullptr)
            {
                Node *next = cur->next;
                delete cur;
                cur = next;
            }
        }
        delete[] buckets_; // 只释放数组本身，不释放节点。
    }

    ChainHash(const ChainHash &) = delete;
    ChainHash &operator=(const ChainHash &) = delete;

    std::size_t size() const { return size_; }
    std::size_t bucket_count() const { return bucket_count_; }

    void put(int key, int value)
    {
        if (needs_grow())
            grow();
        std::size_t idx = hash(key);
        // 第一步：在链上找有没有相同 key
        for (Node *cur = buckets_[idx]; cur != nullptr; cur = cur->next)
        {
            if (cur->key == key)
            {
                cur->value = value; // 找到 → 更新
                return;
            }
        }
        // 第二步：没有 → 头插新节点，变成新的头
        Node *node = new Node{key, value, buckets_[idx]};
        buckets_[idx] = node;
        ++size_;
    }
    int *get(int key)
    {
        if (bucket_count_ == 0)
            return nullptr;

        std::size_t idx = hash(key);

        for (Node *cur = buckets_[idx]; cur != nullptr; cur = cur->next)
        {
            if (cur->key == key)
                return &cur->value;
        }
        return nullptr;
    }
    bool remove(int key)
    {
        if (bucket_count_ == 0)
            return false;

        std::size_t idx = hash(key);
        Node *prev = nullptr;
        Node *cur = buckets_[idx];

        while (cur != nullptr)
        {
            if (cur->key == key)
            {
                if (prev == nullptr)
                    buckets_[idx] = cur->next; // 删链头
                else
                    prev->next = cur->next; // 删中间

                delete cur;
                --size_;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

private:
    bool needs_grow() const
    {
        return bucket_count_ == 0 || (size_ + 1) * 4 > bucket_count_ * 3;
    }
    void grow()
    {
        std::size_t new_count = (bucket_count_ == 0) ? 8 : bucket_count_ * 2;

        Node **old_buckets = buckets_;
        std::size_t old_count = bucket_count_;

        buckets_ = new Node *[new_count](); // ← 注意这个 ()  8 个 nullptr，这里创建数组，内容是指向Node的指针
        bucket_count_ = new_count;
        size_ = 0;

        // 把旧链上的节点重新挂到新桶
        for (std::size_t i = 0; i < old_count; ++i)
        {
            Node *cur = old_buckets[i];
            while (cur != nullptr)
            {
                Node *next = cur->next; // 先存后面

                std::size_t idx = hash(cur->key); // 用新容量重算哈希
                cur->next = buckets_[idx];        // 头插
                buckets_[idx] = cur;
                ++size_;

                cur = next;
            }
        }

        delete[] old_buckets;
    }
};