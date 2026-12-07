file = "input.txt"

raw_input = open(f"Day 7\\{file}", "r")
parsed_output = open(f"Day 7\\parsed_{file}", "w")

for line in raw_input:
    line = line.replace("is ", "")

    if ("at" in line):
        line = line.replace("at ", "")
        line = "at: " + line
        line = line.replace(",", " ")

    if ("from" in line):
        line = line.replace("from ", "")
        line = line.replace(",", " ")
        line = line.replace("+", "")
        line = "from: " + line

    if ("between" in line):
        line = line.replace("between ", "")
        line = line.replace("and ", "")
        line = "between: " + line

    parsed_output.write(line)

