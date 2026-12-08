#include <iostream>
#include <cmath>

using Number = long long;

std::string seed{};
Number seedLength{};


Number findGroup(Number index)
{   
    Number group{ 
        
        static_cast<Number>(
            std::ceil(

             (std::sqrt(static_cast<double>( 8 * (index - seedLength) )) - 1) / 2
            
            )  
        )
    };
    return group;
}


char find(Number index)
{
    if (index <= seedLength)
        return seed[static_cast<std::size_t>(index - 1)];

    Number group{ findGroup(index) };
    Number startIndex{ group };

    Number leaderIndex{ (group * (group + 1) / 2) + seedLength };

    Number forward{ leaderIndex - index };

    return find(startIndex + forward);
}

int main()
{   
    std::string s{};
    Number start{};
    Number length{};
    

    std::cin >> s >> seed;
    std::cin >> s >> s >> start;
    std::cin >> s >> s >> length;

    start += 100000000000000;

    // get length of seed
    seedLength = static_cast<Number>(seed.length()) ;

    // calc end index
    Number end{ start + length - 1 };

    for (Number i{ start }; i <= end; ++i)
        std::cout << find(i);
    
    return 0;
}
