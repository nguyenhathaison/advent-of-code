#include <iostream>
#include <fstream>
#include <vector>
#include <queue>



using Number = long long;

std::ifstream file("input.txt");

std::vector<std::vector<char>> region{};
Number rows{};
Number cols{};
std::vector<std::pair<Number, Number>> robots{};


// define directions
std::vector<std::pair<Number, Number>> dirs{
	{-1, 0  }, // up
	{ 1, 0  }, // down
	{ 0, -1 }, // left
	{ 0, 1  }, // right
};

void handleRegionInput()
{
	std::string line{};
	while(std::getline(file, line))
	{		
		// if at the end of a region
		if (line.length() == 0)
			return;
		
		// make new row and push character into said row
		region.push_back({});
		for (const char c : line)
			region.back().push_back(c);
	}
}

void findRobots()
{
	for (Number row{ 0 }; row < rows; ++row)
	{
		for (Number col{ 0 }; col < cols; ++col)
		{
			if (region[row][col] == '@')
				robots.push_back({row, col});
		}
	}
}

bool valid(Number nextRow, Number nextCol)
{
	if ((nextRow < 0) || (nextCol < 0) || (nextRow >= rows) || (nextCol >= cols))
		return false;
	
	if (region[nextRow][nextCol] == '#')
		return false;
		
	return true;
}

Number bfsRegion()
{
	std::queue<std::pair<Number, Number>> q{};
	bool visited[rows][cols] {};
	Number dist[rows][cols] {};
	
	int totalInstructions{ 0 };
	
	for (const auto& robot : robots)
	{
		visited[robot.first][robot.second] = true;
		dist[robot.first][robot.second] = 0;
		q.push(robot);
	}
	
	while (!q.empty())
	{
		const auto cur{ q.front() };
		q.pop();
		
		// go up, down, left or right
		for (const auto& dir : dirs)
		{
			Number nextRow{ cur.first + dir.first };
			Number nextCol{ cur.second + dir.second };
			
			
			if (valid(nextRow, nextCol))
			{
				if (!visited[nextRow][nextCol])
				{
					q.push({nextRow, nextCol});
					dist[nextRow][nextCol] = dist[cur.first][cur.second] + 1;
					visited[nextRow][nextCol] = true;
					
					if (region[nextRow][nextCol] == 'S')
						totalInstructions += dist[nextRow][nextCol];
				}
			}
		}
	}
		
	return totalInstructions;
}

int main()
{
	Number ans{ 1 };
	
	while (file)
	{
		region.clear();
		robots.clear();
		
		handleRegionInput();
		
		// get region dimensions
		rows = region.size();
		cols = region.back().size();
		
		findRobots();
		
		// multiply by the length of the fewest instruction 
		std::cout << bfsRegion() << '\n';
		ans *= bfsRegion();
		
		//~ std::cout << region.size() << ' ' << region.back().size() << '\n';
		
		//~ for (const auto line : region)
		//~ {
			//~ for (const auto c: line)
				//~ std::cout << c;
				
			//~ std::cout << '\n';
		//~ }
	}
		
	std::cout << "Ans: " << ans;
}
