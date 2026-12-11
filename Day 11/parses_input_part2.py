file = "test"

raw_input = open(f"Day 11\\{file}.txt", "r")
parsed_output = open(f"Day 11\\parsed_{file}_part2.txt", "w")

lines = []
for line in raw_input:
    lines.append(line)

for line in reversed(lines):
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
