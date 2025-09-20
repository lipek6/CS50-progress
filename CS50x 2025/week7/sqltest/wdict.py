from cs50 import SQL
import csv

with open("favorites.csv", "r") as file:
    reader = csv.DictReader(file)

    counter = {}
    for row in reader:
        favorite = row["language"]
        if favorite in counter:
            counter[favorite] += 1
        else:
            counter[favorite] = 1

    for favorite in sorted(counter, key=counter.get, reverse=True):
        print(f"{favorite}: {counter[favorite]}")
