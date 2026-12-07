#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <set>

bool verbose{ 1 };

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
	
	// between special case
	std::string mid{};
	std::string fellow{};
	
	
};

struct Position
{
	// otherwise, "found" 
	std::string status{ "unk" };
	
	int x{};
	int y{};
};

// store the prereq and postreq of each node (if have)
std::unordered_map<std::string, Instruction> prereq{};
std::unordered_map<std::string, Instruction> postreq{};

// store position of each node 
std::unordered_map<std::string, Position> pos{};

std::set<std::string> unique{};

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
			
			unique.insert(node);
		}
		
		if (operation == "from:")
		{
			std::string node{}; 
			ss >> node;
			
			int dx; int dy;
			ss >> dx >> dy;
			
			std::string otherNode{};
			ss >> otherNode;
			
			// pre
			prereq[node].operation = "from";
			prereq[node].otherNode = otherNode;
			prereq[node].dx = dx;
			prereq[node].dy = dy;
			
			// post
			postreq[otherNode].operation =  "reverse-from";
			postreq[otherNode].otherNode = node;
			postreq[otherNode].dx = -dx;
			postreq[otherNode].dy = -dy;
			
			
			
			//~ if (prereq[otherNode].operation == "empty" &&  otherNode == "X")
			//~ {
				//~ prereq[otherNode].operation = "from";
				//~ prereq[otherNode].otherNode = node;
				//~ prereq[otherNode].dx = -dx;
				//~ prereq[otherNode].dy = -dy;
			//~ }
		
			
			unique.insert(node);
			unique.insert(otherNode);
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
			
	
			postreq[otherNode].operation = "reverse-between";
			postreq[otherNode].mid = node;
			postreq[otherNode].fellow = secondOtherNode;

		
			postreq[secondOtherNode].operation = "reverse-between";
			postreq[secondOtherNode].mid = node;
			postreq[secondOtherNode].fellow = otherNode;
		
			
			unique.insert(node);
			unique.insert(otherNode);
			unique.insert(secondOtherNode);
		}
	}	
}




void craft(std::string object, std::string prev)
{
	// if object position is found
	if (pos[object].status == "found")
		return;

	if (verbose)
		std::cout << "\ncurrent node: " << object << '\n';
		
	if (prereq[object].operation == "from")
	{
		std::string otherNode{ prereq[object].otherNode };
		
		if (verbose)
			std::cout << "from: otherNode:  " << otherNode << '\n';
		
		if (otherNode != prev)
		{
			craft(otherNode, object);
		
			if (pos[otherNode].status == "found" )
			{
				pos[object].x = prereq[object].dx + pos[otherNode].x;
				pos[object].y = prereq[object].dy + pos[otherNode].y;
				pos[object].status = "found";
			}		
		}
	}
	
	
	if (postreq[object].operation == "reverse-from")
	{
		std::string otherNode{ postreq[object].otherNode };
		
		if (verbose)
			std::cout << "reverse-from: otherNode:  " << otherNode << '\n';
		
		if (otherNode != prev)
		{
			craft(otherNode, prev);
		
			if (pos[otherNode].status == "found" )
			{
				pos[object].x = postreq[object].dx + pos[otherNode].x;
				pos[object].y = postreq[object].dy + pos[otherNode].y;
				pos[object].status = "found";
			}
		}
		
	}
	
	if (prereq[object].operation == "between")
	{
		std::string otherNode{ prereq[object].otherNode };
		std::string secondOtherNode { prereq[object].secondOtherNode };
		
		if (verbose)
		{
			std::cout << "between: otherNode:  " << otherNode << '\n';
			std::cout << "between: secondOtherNode:  " << secondOtherNode << '\n';
		}
		

		craft(otherNode, object);
		craft(secondOtherNode, object);
		
		if (pos[otherNode].status == "found" && pos[secondOtherNode].status == "found")
		{
			pos[object].x = (pos[otherNode].x + pos[secondOtherNode].x) / 2;
			pos[object].y = (pos[otherNode].y + pos[secondOtherNode].y) / 2;
			pos[object].status = "found";
		}
	}
	
	
	if (prereq[object].operation == "reverse-between")
	{
		std::string mid{ prereq[object].mid };
		std::string fellow{ prereq[object].mid };
		
		craft(mid, object);
		craft(fellow, object);
		
		if (pos[mid].status == "found" && pos[fellow].status == "found")
		{
			pos[object].x = pos[mid].x * 2 - pos[fellow].x;
			pos[object].y = pos[mid].y * 2 - pos[fellow].y;
			
			pos[object].status = "found";
		}
	}
}

int main()
{
	handleInput();
	
	for (const auto& s : unique)
	{
		craft(s, "");
	}
	
	int total{ static_cast<int>(unique.size()) };
	int countFound{ 0 };
	
	int cap{ 0 };
	
	//~ while (pos["X"].status == "unk" && (cap < 100))
	//~ {
		//~ for (const auto& s : unique)
		//~ {	
			//~ // propagate found - from
			//~ if (pos[s].status == "found")
			//~ {
				//~ if (prereq[s].operation == "from")
				//~ {
					//~ std::string otherNode{ prereq[s].otherNode };
					//~ pos[otherNode].status = "found";
					//~ pos[otherNode].x =  pos[s].x - prereq[s].dx;
					//~ pos[otherNode].y =  pos[s].y - prereq[s].dy;
				//~ }
				
				//~ if (prereq[s].operation == "between")
				//~ {
					//~ std::string otherNode{ prereq[s].otherNode };
					//~ std::string secondOtherNode { prereq[s].secondOtherNode };
					
					//~ if (pos[otherNode].status == "unk" && pos[secondOtherNode].status == "found")
					//~ {
						//~ pos[otherNode].status = "found";
						//~ pos[otherNode].x = 2 * pos[s].x - pos[secondOtherNode].x;
						//~ pos[otherNode].y = 2 * pos[s].y - pos[secondOtherNode].y;
					//~ }
					
					//~ if (pos[secondOtherNode].status == "unk" && pos[otherNode].status == "found")
					//~ {
						//~ pos[secondOtherNode].status = "found";
						//~ pos[secondOtherNode].x = 2 * pos[s].x - pos[otherNode].x;
						//~ pos[secondOtherNode].y = 2 * pos[s].y - pos[otherNode].y;
					//~ }
				//~ }
				
				
			//~ }
			
			//~ if (pos[s].status == "unk")
			//~ {	
				//~ craft(s, "");
			//~ }
		//~ }
		
		//~ ++cap;
	//~ }
	
	//~ for (const auto& s : unique)
	//~ {
		//~ if (pos[s].status == "found")
		//~ {
			//~ ++countFound;
		//~ }
		//~ else 
			//~ std::cout << "id: " << s << " operation: " << prereq[s].operation << ", reverse operation: " << postreq[s].operation << '\n';
		
	//~ }
	
	
	//~ std::cout << "\033[2J\033[1;1H";
	
	std::cout << "Total: " << total << ", found: " << countFound << ", unk: " << total-countFound << '\n';

	craft("X", "");
	
	std::cout << pos["X"].status;
	return 0;
}
