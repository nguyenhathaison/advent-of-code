#include <iostream>
#include <fstream>
#include <sstream>

using Number = long long;

std::ifstream file("parsed_input.txt");

Number solve()
{
	Number acc{ 2026 };
	
	
	// handle input
	std::string line{};
	while (std::getline(file, line))
	{
		std::stringstream ss{ line };
		
		char condition{};
		
		std::string operation{};
		
		std::string s{};
		char c{};
		
		char comparator{};
		
		Number operationNumber{};
		Number conditionNumber{};
		
		ss >> operation >> condition;
		
		
		if (operation == "plus")
		{
			
			// there is condition
			if (condition == 'i')
			{
				ss >> s >> c;
				ss >> operationNumber;
				ss >> s >> s;
				ss >> comparator >> conditionNumber;
				
				if (comparator == '>') 
				{
					if (acc > conditionNumber)
						acc += operationNumber;
				}
				else
				{
					if (acc < conditionNumber)
						acc += operationNumber;
				}
					
			}
			// there is no condition
			else
			{
				ss >> s >> c;
				ss >> operationNumber;
				
				acc +=  operationNumber;
			}
			
		}
		
		if (operation == "minus")
		{
			// there is condition
			if (condition == 'i')
			{
				ss >> operationNumber;
				ss >> s >> c;

				ss >> s >> s >> s;
				ss >> comparator >> conditionNumber;
				
				//~ std::cout << "acc: " << acc << ", condition number: " << conditionNumber << '\n';
				if (comparator == '>') 
				{
					if (acc > conditionNumber)
					{
						acc = operationNumber - acc;
						//~ std::cout << "check\n";
					}
				}
				else
				{
					if (acc < conditionNumber)
					{
						acc = operationNumber - acc;
						//~ std::cout << "check\n";
					}
				}
					
			}
			// there is no condition
			else
			{
				ss >> operationNumber;
				ss >> s >> c;
				
				acc = operationNumber - acc;
			}
		}
		
		//~ std::cout << operation << ' ' << condition << '\n';
		//~ std::cout << acc << '\n';
		//~ std::cout << '\n';
	}
	
	return acc;
}


int main()
{
	std::cout << "Ans: " << solve();
	
}
