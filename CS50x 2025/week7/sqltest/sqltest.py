import csv

with open("favorites.csv", "r") as file:
    reader = csv.DictReader(file)

    c, python, scratch = 0, 0, 0
    for row in reader:
        if row["language"] == "Python":
            python += 1
        elif row["language"] == "C":
            c += 1
        elif row["language"] == "Scratch":
            scratch += 1

    print(f"Scratch: {scratch}")
    print(f"C: {c}")
    print(f"Python: {python}")
