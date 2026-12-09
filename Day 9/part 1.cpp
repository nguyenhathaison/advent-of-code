#include <iostream>
#include <vector>
#include <fstream>
#define int long long
std::ifstream file("input.txt");


std::vector<std::vector<char>> board{};
// dimensions of the board
int rows{};
int cols{};

// up, down, left, right
std::vector<std::pair<int, int>> directions{ {-1, 0}, {1, 0}, {0, -1}, {0, 1} };


struct Trace
{
	// check whether is trace or obstruction
	bool isTrace{ false };
	
	// 
	bool isSet{ false };
	
	int connections{ 0 };
	bool up{ false };
	bool down{ false };
	bool left{ false };
	bool right{ false };
};

char getTraceType(Trace& trace)
{
	// damaged trace
	if (trace.connections != 2)
		return '.';
	
	// vertical trace
	if (trace.up && trace.down)
		return '|';
		
	// horizontal trace
	if (trace.left && trace.right)
		return '-';
		
	// vertical trace
	if (trace.left && trace.right)
		return '|';
		
	// F trace
	if (trace.down && trace.right)
		return 'F';
		
	// 7 trace
	if (trace.down && trace.left)
		return '7';
		
	// L trace
	if (trace.up && trace.right)
		return 'L';
		
	// J trace
	if (trace.up && trace.left)
		return 'J';
		
	return '?';
}

// the board but with more details
std::vector<std::vector<Trace>> circuit{};

void handleInput()
{
	std::string line{};
	
	while (std::getline(file, line))
	{	
		board.push_back({});
		circuit.push_back({});
		
		for (const char c : line)
		{
			board.back().push_back(c);
			
			if (c == '#')
				circuit.back().push_back({ false });
			
			// damaged trace
			if (c == '.')
				circuit.back().push_back({ true });
			
			if (c == 'F')
				circuit.back().push_back({ true, true, 2, false, true, false, true });
				
			if (c == '7')
				circuit.back().push_back({ true, true, 2, false, true, true, false });
				
			if (c == 'L')
				circuit.back().push_back({ true, true, 2, true, false, false, true });
				
			if (c == 'J')
				circuit.back().push_back({ true, true, 2, true, false, true, false });
				
			if (c == '|')
				circuit.back().push_back({ true, true, 2, true, true, false, false });
				
			if (c == '-')
				circuit.back().push_back({ true, true, 2, false, false, true, true });
		}
	}
}


std::pair<int, int> getAdj(int i, int prevRow, int prevCol)
{
	return {prevRow + directions[i].first, prevCol + directions[i].second};
}

std::string checkValid(int i, int prevRow, int prevCol)
{
	int row{ getAdj(i, prevRow, prevCol).first  };
	int col{ getAdj(i, prevRow, prevCol).second };
	//~ std::cout << row << " " << col << "\n";
	//~ std::cout << rows << " " << cols << '\n';
		
	// invalid position
	if ((row >= rows) || (col >= cols) || (row < 0) || (col < 0))
		return "not-valid";
		
	char cell{ board[row][col] };
	
	//~ std::cout << "cell: " << cell << '\n';
		
	// obstruction
	if (cell == '#')
		return "not-valid";
		
	if (cell == '.')
		return "unk";
		
	if (i == 0)
	{				
		if ((cell == '7') || (cell == 'F') || (cell == '|'))
			return "valid";
		else
			return "not-valid";
	}
	
	if (i == 1)
	{		
		if ((cell == 'J') || (cell == 'L') || (cell == '|'))
			return "valid";
		else
			return "not-valid";
	}
	
	if (i == 2)
	{		
		if ((cell == 'F') || (cell == 'L') || (cell == '-'))
			return "valid";
		else
			return "not-valid";
	}
	
	if (i == 3)
	{	
		if ((cell == 'J') || (cell == '7') || (cell == '-'))
			return "valid";
		else
			return "not-valid";
	}
		
	return "???";
}

char findTrace(Trace& trace, 
				std::string up, 
				std::string down, 
				std::string left, 
				std::string right)
{
	//~ int countNotValid{ 0 };
	//~ if (up == "not-valid") count++;
	//~ if (down == "not-valid") count++;
	//~ if (left == "not-valid") count++;
	//~ if (right == "not-valid") count++;
	
	//~ if (count != 2) 
		//~ return 'X';
		
	if ((up == "not-valid") && (down == "not-valid"))
		return '-';
	
	if ((left == "valid") && (right == "valid"))
		return '-';
	
	if ((left == "not-valid") && (right == "not-valid"))
		return '|';
		
	if ((up == "valid") && (down == "valid"))
		return '|';
	
	if ((up == "not-valid") && (left == "not-valid"))
		return 'F';
		
	if ((down == "valid") && (right == "valid"))
		return 'F';
	
	if ((up == "not-valid") && (right == "not-valid"))
		return '7';
		
	if ((down == "valid") && (left == "valid"))
		return '7';
	
	if ((down == "not-valid") && (left == "not-valid"))
		return 'L';
	
	if ((up == "valid") && (right == "valid"))
		return 'L';
	
	if ((down == "not-valid") && (right == "not-valid"))
		return 'J';
		
	if ((up == "valid") && (left == "valid"))
		return 'J';
		
	return 'X';
} 

signed main()
{
	handleInput();
	rows = static_cast<int>(board.size());
	cols = static_cast<int>(board.back().size());
	
	std::cout << "The board has " << rows << " rows and " << cols << " columns\n";
	
	// dimensions of the circuit
	int circuitRows{ static_cast<int>(circuit.size()) };
	int circuitCols{ static_cast<int>(circuit.back().size()) };
	std::cout << "The circuit has " << circuitRows << " rows and " << circuitCols << " columns\n";
	
	bool update{ 1 };
	while (update)
	{
		update = false;
		for (int row{ 0 }; row < rows; ++row)
		{
			for (int col{ 0 }; col < cols; ++ col)
			{
				char type{ board[row][col] };
				if (type == '#') continue;
				
				Trace& trace{ circuit[row][col] };
				if (trace.isSet) continue;
				
				// reset trace
				trace.up = false;
				trace.down = false;
				trace.left = false;
				trace.right = false;
				
				// check valid
				std::string up   { checkValid(0, row, col) };
				std::string down { checkValid(1, row, col) };
				std::string left { checkValid(2, row, col) };
				std::string right{ checkValid(3, row, col) };
				
				char result{ findTrace(trace, up, down, left, right) };
				
				if (result != 'X')
				{	
					update = true;
					board[row][col] = result;
					trace.isSet = true;
				}
				
				//~ std::cout << "Checking: " << row << ' ' << col << '\n';
				//~ std::cout << up << ' ' << down << ' ' << left << ' ' << right << '\n';
				//~ for (const auto& line : board)
				//~ {
					//~ for (const char c : line)
						//~ std::cout << c;
						
					//~ std::cout << '\n';
				//~ } std::cout << '\n';
			}
		}
	}
	
	
	//~ int row{ 9 }; int col{ 1 };
	//~ // reset trace
	//~ Trace& trace{ circuit[row][col] };
	//~ trace.up = false;
	//~ trace.down = false;
	//~ trace.left = false;
	//~ trace.right = false;
	
	//~ // check valid
	//~ std::string up   { checkValid(0, row, col) };
	//~ std::string down { checkValid(1, row, col) };
	//~ std::string left { checkValid(2, row, col) };
	//~ std::string right{ checkValid(3, row, col) };
	
	//~ char result{ findTrace(trace, up, down, left, right) };
	//~ std::cout << up << ' ' << down << ' ' << left << ' ' << right << '\n';
	//~ std::cout <<result;
	
	
	
	//~ for (const auto& line : board)
	//~ {
		//~ for (const char c : line)
			//~ std::cout << c;
			
		//~ std::cout << '\n';
	//~ }
	
	int ans { 0 };
	for (int row{ 0 }; row < rows; ++row)
	{
		for (int col{ 0 }; col < cols; ++ col)
		{
			if (board[row][col] == '|')
				ans += 2 * ( 1 + row + col*1000);
				
			if (board[row][col] == '-')
				ans += 3 * ( 1 + row + col*1000);
				
			if (board[row][col] == 'F')
				ans += 5 * ( 1 + row + col*1000);
				
			if (board[row][col] == '7')
				ans += 7 * ( 1 + row + col*1000);
				
			if (board[row][col] == 'L')
				ans += 11 * ( 1 + row + col*1000);
				
			if (board[row][col] == 'J')
				ans += 13 * ( 1 + row + col*1000);
		}
	}
	
	std::cout << "\nAns is: " << ans;
	return 0;
}
