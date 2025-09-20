from cs50 import SQL

db = SQL("sqlite:///songs.db")

row = db.execute("SELECT AVG(energy), AVG(valence), AVG(danceability) FROM songs;")
energy = row[0]["AVG(energy)"]
valence = row[0]["AVG(valence)"]
danceability = row[0]["AVG(danceability)"]

result = (energy + valence + danceability) / 3

print(result)
