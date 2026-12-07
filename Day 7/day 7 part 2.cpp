
#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <set>
#include <vector>

bool verbose{ 1 };

// input file
std::ifstream file("parsed_test.txt");

std::set<std::string> unique{};

struct Instruction
{
	std::string operation{ "empty" };
	
	// from
	std::string fromOtherNode{};
	
	// reverse-from
	std::string revFromOtherNode{};
	
	// from and rev from share
	int dx{};
	int dy{};
	
	// between
	std::string left{};
	std::string right{};
	
	// reverse-between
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

// store the prereq of each node (if have)
std::unordered_map<std::string, std::vector<Instruction>> nodes{};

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
			
			//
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
			
			// track
			unique.insert(node);
			unique.insert(otherNode);
			
			
			// from
			nodes[node].push_back({});
			nodes[node].back().operation = "from";
			nodes[node].back().fromOtherNode = otherNode;
			nodes[node].back().dx = dx;
			nodes[node].back().dy = dy;
			
			// reverse-from
			nodes[otherNode].push_back({});
			nodes[otherNode].back().operation = "reverse-from";
			nodes[otherNode].back().revFromOtherNode = node;
			nodes[otherNode].back().dx = -dx;
			nodes[otherNode].back().dy = -dy;
		}
		
		if (operation == "between:")
		{
			std::string mid{}; 
			ss >> mid;
			
			std::string left{};
			ss >> left;
			
			std::string right{};
			ss >> right;
			
			// track
			unique.insert(mid);
			unique.insert(left);
			unique.insert(right);
			
			// mid
			nodes[mid].push_back({});
			nodes[mid].back().operation = "between";
			nodes[mid].back().left = left;
			nodes[mid].back().right = right;
			
			// left
			nodes[left].push_back({});
			nodes[left].back().operation = "reverse-between";
			nodes[left].back().mid = mid;
			nodes[left].back().fellow = right;
			
			// right
			nodes[right].push_back({});
			nodes[right].back().operation = "reverse-between";
			nodes[right].back().mid = mid;
			nodes[right].back().fellow = left;
		}
	}	
}


std::unordered_map<std::string, bool> visited{};

void craft(std::string curNode)
{
	if (verbose)
	{
		std::cout << "Current node: " << curNode << '\n';
		std::cout << "Status: " << (visited[curNode] ? "visited, " : "not visited, ") << pos[curNode].status << '\n'; 
		std::cout << '\n';
	}
		
		
	if (visited[curNode] || ((pos[curNode].status == "found")))
		return;
	
	visited[curNode] = true;
	
	for (const auto& instruction : nodes[curNode])
	{
		if (pos[curNode].status == "found")
			return;
		
		// from
		if (instruction.operation == "from")
		{
			std::string fromOtherNode{ instruction.fromOtherNode };
			
			craft(fromOtherNode);
			
			if (pos[fromOtherNode].status == "found")
			{
				pos[curNode].x = instruction.dx + pos[fromOtherNode].x;
				pos[curNode].y = instruction.dy + pos[fromOtherNode].y;
				pos[curNode].status = "found";
			}
		}
		
		// reverse-from
		if (instruction.operation == "reverse-from")
		{
			std::string revFromOtherNode{ instruction.revFromOtherNode };
			
			craft(revFromOtherNode);
			
			if (pos[revFromOtherNode].status == "found")
			{
				pos[curNode].x = instruction.dx + pos[revFromOtherNode].x;
				pos[curNode].y = instruction.dy + pos[revFromOtherNode].y;
				pos[curNode].status = "found";
			}
		}
		
		// between
		if (instruction.operation == "between")
		{

			
			std::string left{ instruction.left };
			std::string right{ instruction.right };
			
			craft(left);
			craft(right);
			
			if ((pos[left].status == "found") && (pos[right].status == "found"))
			{
				pos[curNode].x = (pos[left].x + pos[right].x) / 2;
				pos[curNode].y = (pos[left].y + pos[right].y) / 2;
				pos[curNode].status = "found";
			}
		}
		
		// reverse-between
		if (instruction.operation == "reverse-between")
		{			
			std::string mid{ instruction.mid };
			std::string fellow{ instruction.fellow };
			
			craft(mid);
			craft(fellow);
			
			if ((pos[mid].status == "found") && (pos[fellow].status == "found"))
			{
				pos[curNode].x = 2 * pos[mid].x - pos[fellow].x;
				pos[curNode].y = 2 * pos[mid].y - pos[fellow].y;
				pos[curNode].status = "found";
			}
		}
	}
}

int main()
{
	handleInput();	
	
	verbose = 0;
	int cap{ 0 };
	while (pos["X"].status == "unk" && cap < 10000)
	{
		for (const auto& s : unique)
		{
			if (pos[s].status == "unk")
			{
				visited.clear();
				craft(s);
			}
				
		}
		++cap;
	}
	
	//~ int total{ static_cast<int>(unique.size()) };
	//~ int countFound{ 0 };
	//~ for (const auto& s : unique)
	//~ {
		//~ if (pos[s].status == "found")
			//~ ++countFound;
	//~ }
	
	std::cout << "\033[2J\033[1;1H";
	
	//~ std::cout << "Total: " << total << ", found: " << countFound << ", unk: " << total-countFound << '\n';
	
	verbose = 1;
	std::string find{ "X" };
	visited.clear();
	craft(find);
	
	std::cout << find << " is: " << pos[find].status << '\n';
	std::cout << find << " has coordinates: " << pos[find].x << ',' << pos[find].y;
	return 0;
}
