with open("4a.txt", 'r') as file:
    lines = file.readlines()
    print(f"max = {max( [len(line) for line in lines] )}")
    print(f"lines = {len(lines)}")