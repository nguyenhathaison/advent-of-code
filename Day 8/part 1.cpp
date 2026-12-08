#include <iostream>
#include <algorithm>
#define int long long

signed main()
{
    std::string seed{};
    int start{};
    int length{};

	// placeholder
    std::string s{};

    std::cin >> s >> seed;
    std::cin >> s >> s >>  start;
    std::cin >> s >> s >> length;

    std::cout << start << '\n';

    int minLength{ start + length - 1 };
    std::cout << minLength;

    int N{ 1 };
    while (static_cast<int>(seed.length()) < minLength)
    {
        std::string extension{ seed.substr(static_cast<std::size_t>(N - 1), static_cast<std::size_t>(N)) };
        std::reverse(extension.begin(), extension.end());

        seed += extension;

        ++N;
    }

    std::cout << "Password is: " << seed.substr(static_cast<std::size_t>(start - 1), static_cast<std::size_t>(length));
}
