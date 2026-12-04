from math import prod

with open("d1_inputs.txt") as file:
    mappy = {}

    line = file.readline()
    while line:
        identifier = int(line)
        mappy[identifier] = 1 + mappy.get(identifier, 0)
        line = file.readline()

    top3 = sorted(mappy.items(), key=lambda pair: pair[1], reverse=True)[:3]
    print(prod( (identifier for identifier, ct in top3) ))
    print(top3)