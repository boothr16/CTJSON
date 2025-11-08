#include <iostream>
#include <span>

int main()
{
    static constexpr unsigned char d[]
    {
#embed "../test/test.txt"
    };
    constexpr std::span data{ d, sizeof(d) };
    for (const auto c : data)
    {
        std::cout << c;
    }

    return 0;
}