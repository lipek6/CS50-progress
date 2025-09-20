# The amount of spaces for each line
def spaces(spaces):
        print(" " * spaces, end="")

# The amount of bricks for each line


def bricks(bricks):
        print("#" * bricks, end="")


# Get a valid input from the user (a height between 1 and 8 included)
while True:
    try:
        height = int(input("Height: "))
    except ValueError:
        continue
    else:
        if height < 1 or height > 8:
            continue
        break

# Print the half-pyramid
i = 0
while i < height:
    spaces(height - i - 1)
    bricks(i + 1)
    print("")
    i += 1
