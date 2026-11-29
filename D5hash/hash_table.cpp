#include "hash_table.h"
#include <iostream>
#include <string>

int main()
{
    HashTable ht;
    ht.put(3, 300);
    ht.put(11, 1100);
    ht.put(19, 1900);

    std::cout << "size=" << ht.size() << "  capacity=" << ht.capacity() << '\n';

    std::cout << "\n--- 删除前 ---\n";
    std::cout << "get(3)  = " << (ht.get(3) ? std::to_string(*ht.get(3)) : "nullptr") << '\n';
    std::cout << "get(11) = " << (ht.get(11) ? std::to_string(*ht.get(11)) : "nullptr") << '\n';
    std::cout << "get(19) = " << (ht.get(19) ? std::to_string(*ht.get(19)) : "nullptr") << '\n';

    std::cout << "\n--- 删除 11 之后 ---\n";
    std::cout << "remove(11) = " << (ht.remove(11) ? "true" : "false") << '\n';
    std::cout << "get(3)  = " << (ht.get(3) ? std::to_string(*ht.get(3)) : "nullptr")
              << "   （墓碑前面，还能找到）\n";
    std::cout << "get(19) = " << (ht.get(19) ? std::to_string(*ht.get(19)) : "nullptr")
              << "   ← 墓碑后面，被挡住\n";

    return 0;
}