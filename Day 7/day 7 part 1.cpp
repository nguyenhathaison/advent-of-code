#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <set>

// input file
std::ifstream file("parsed_input.txt");

// for from & between
struct Instruction
{
	std::string operation{ "empty" };
	
	// from, between
	std::string otherNode{};
	
	// between
	std::string secondOtherNode{};
	
	// from
	int dx{};
	int dy{};
};

struct Position
{
	// otherwise, "found" 
	std::string status{ "unk" };
	
	int x{};
	int y{};
};

// store the prereq of each node (if have)
std::unordered_map<std::string, Instruction> prereq{};

// store position of each node 
std::unordered_map<std::string, Position> pos{};

void handleInput()
{	
	std::string line{};
	while (std::getline(file, line))
	{
		std::stringstream ss{ line };
		
		std::string operation{};
		ss >> operation;
		
		if (operation == "at:")
		{
			std::string node{}; 
			ss >> node;
			
			int x; int y;
			ss >> x >> y;
			
			pos[node] = { "found", x, y };
		}
		
		if (operation == "from:")
		{
			std::string node{}; 
			ss >> node;
			
			int dx; int dy;
			ss >> dx >> dy;
			
			std::string otherNode{};
			ss >> otherNode;
			

			prereq[node].operation = "from";
			prereq[node].otherNode = otherNode;
			prereq[node].dx = dx;
			prereq[node].dy = dy;
		}
		
		if (operation == "between:")
		{
			std::string node{}; 
			ss >> node;
			
			std::string otherNode{};
			ss >> otherNode;
			
			std::string secondOtherNode{};
			ss >> secondOtherNode;
			
			prereq[node].operation = "between";
			prereq[node].otherNode = otherNode;
			prereq[node].secondOtherNode = secondOtherNode;
		}
	}	
}




void craft(std::string object)
{
	// if object position is found
	if (pos[object].status == "found")
		return;
		
	if (prereq[object].operation == "from")
	{
		std::string otherNode{ prereq[object].otherNode };
		
		craft(otherNode);
		
		if (pos[otherNode].status == "unk")
			return;
		
		pos[object].x = prereq[object].dx + pos[otherNode].x;
		pos[object].y = prereq[object].dy + pos[otherNode].y;
		pos[object].status = "found";
	}
	
	if (prereq[object].operation == "between")
	{
		std::string otherNode{ prereq[object].otherNode };
		std::string secondOtherNode { prereq[object].secondOtherNode };
		
		craft(otherNode);
		craft(secondOtherNode);
		
		if (pos[otherNode].status == "unk")
			return;
			
		if (pos[secondOtherNode].status == "unk")
			return;
		
		pos[object].x = (pos[otherNode].x + pos[secondOtherNode].x) / 2;
		pos[object].y = (pos[otherNode].y + pos[secondOtherNode].y) / 2;
		pos[object].status = "found";
	}
}

int main()
{
	handleInput();
	
	craft("SHOVEL");
	std::cout << "SHOVEL has coordinates: " << pos["SHOVEL"].x << ',' << pos["SHOVEL"].y;
	return 0;
}
