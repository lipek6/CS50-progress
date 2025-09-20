def change_calculator(change):
    # Start the coins counter
    coins = 0

    # Calculate quarters
    while change >= 25:
        change = change - 25
        coins += 1

    # Calculate dimes
    while change >= 10:
        change = change - 10
        coins += 1

    # Calculate nickels
    while change >= 5:
        change = change - 5
        coins += 1

    # Calculate pennies
    while change >= 1:
        change = change - 1
        coins += 1

    # Return the total amount of coins
    return coins


while True:
    try:
        change = float(input("Change: "))
    except ValueError:
        continue
    else:
        if change > 0:
            break
        continue

change = change * 100
result = change_calculator(change)

print(f"{result}")
