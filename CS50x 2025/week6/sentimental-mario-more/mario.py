def spaces(spaces):
    print(" " * spaces, end="")


def bricks(bricks):
    print("#" * bricks, end="")


while True:
    try:
        height = int(input("Height: "))
    except ValueError:
        continue
    else:
        if height >= 1 and height <= 8:
            break
        continue

i = 0
while (i < height):
    spaces(height - i - 1)
    bricks(i + 1)
    spaces(2)
    bricks(i + 1)
    print("")

    i += 1
