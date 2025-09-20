from cs50 import get_int
import csv

def main():
    min_tempo = get_int("Minimum Tempo: ")
    max_tempo = get_int("Maximum tempo: ")

    playlist = []
    filename = "2018_top100.csv"

    with open(filename) as file:
        file_reader = csv.DictReader(file)
        for song in file_reader:
            if float(song["tempo"]) > min_tempo and float(song["tempo"]) < max_tempo:
                playlist.append(song["name"])

    for song in playlist:
        print(song)



main()
