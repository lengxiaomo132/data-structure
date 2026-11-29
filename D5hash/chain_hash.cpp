#include "chain_hash.h"
#include <iostream>
#include <string>

int main()
{
    ChainHash ht;
    ht.put(3, 300);
    ht.put(11, 1100);
    ht.put(19, 1900);

    std::cout << "size=" << ht.size() << "  buckets=" << ht.bucket_count() << '\n';

    std::cout << "\n--- 删除前 ---\n";
    std::cout << "get(3)  = " << (ht.get(3)  ? std::to_string(*ht.get(3))  : "nullptr") << '\n';
    std::cout << "get(11) = " << (ht.get(11) ? std::to_string(*ht.get(11)) : "nullptr") << '\n';
    std::cout << "get(19) = " << (ht.get(19) ? std::to_string(*ht.get(19)) : "nullptr") << '\n';

    std::cout << "\n--- 删除 11 之后 ---\n";
    std::cout << "remove(11) = " << (ht.remove(11) ? "true" : "false") << '\n';
    std::cout << "size=" << ht.size() << '\n';
    std::cout << "get(3)  = " << (ht.get(3)  ? std::to_string(*ht.get(3))  : "nullptr") << '\n';
    std::cout << "get(19) = " << (ht.get(19) ? std::to_string(*ht.get(19)) : "nullptr")
              << "   ← 开放寻址版这里是 nullptr\n";

    std::cout << "\n--- 边界 ---\n";
    std::cout << "remove(11) 再删 = " << (ht.remove(11) ? "true" : "false") << '\n';
    std::cout << "remove(99)      = " << (ht.remove(99) ? "true" : "false") << '\n';
    std::cout << "size=" << ht.size() << '\n';

    std::cout << "\n--- 删链头 ---\n";
    ChainHash h2;
    h2.put(5, 50);
    h2.put(13, 130);      // 13 % 8 = 5，和 5 同桶
    std::cout << "before: get(5)=" << (h2.get(5) ? std::to_string(*h2.get(5)) : "nullptr")
              << "  get(13)=" << (h2.get(13) ? std::to_string(*h2.get(13)) : "nullptr") << '\n';
    h2.remove(13);        // 13 是后插的，在链头
    std::cout << "remove(13) 后: get(5)=" << (h2.get(5) ? std::to_string(*h2.get(5)) : "nullptr")
              << "  get(13)=" << (h2.get(13) ? std::to_string(*h2.get(13)) : "nullptr") << '\n';

    return 0;
}