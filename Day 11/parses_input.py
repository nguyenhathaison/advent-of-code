file = "input.txt"

raw_input = open(f"Day 11\\{file}", "r")
parsed_output = open(f"Day 11\\parsed_{file}", "w")

for line in raw_input:
    line = line.removeprefix("acc =").strip('\n')
    if ("if" in line):
        line = "i " + line.strip()

    else:
        line = "n " + line.strip()

    if (line[2] == 'a'):
        line = "plus " + line
    else:
        line = "minus " + line

    line += '\n';
    parsed_output.write(line)

