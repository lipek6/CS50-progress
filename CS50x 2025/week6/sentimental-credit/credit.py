def main():
    # Get valid input
    while True:
        card = input("Number: ")
        if card.isnumeric():
            break

    # Declare the length of the card
    length = len(card)

# Check if the credit card is valid
# The [::-1] inverts the credit card
    if is_valid(card[::-1], length) == False:
        print("INVALID")
        return 1
# Check if the credit card is AMEX
    elif is_amex(card, length) == True:
        print("AMEX")
        return 0
# Check if the credit card is Master Card
    elif is_mastercard(card, length) == True:
        print("MASTERCARD")
        return 0

# Check if the credit card is Visa
    elif is_visa(card, length) == True:
        print("VISA")
        return 0
# Invalid because isn't AMEX, Master card nor Visa
    else:
        print("INVALID")


# Function to check if the credit card is valid
def is_valid(card, length):
    if length < 13 or length > 16:
        return False

    total_sum = 0

# Multiply every other digit by 2, starting with the number’s second-to-last digit, and then add those products’ digits together.
    for i in range(1, length, 2):
        iteration_result = (int(card[i]) * 2)
        iteration_result = iteration_result // 10 + iteration_result % 10
        total_sum += iteration_result

# Add the sum to the sum of the digits that weren’t multiplied by 2.
    for i in range(0, length, 2):
        total_sum += (int(card[i]))

# If the total’s last digit is 0 the number is valid!
    if total_sum % 10 != 0:
        return False
    return True


# Function to check if the credit card is AMEX
def is_amex(card, length):
    # Check if the credit card has the length of an AMEX card
    if length != 15:
        return False
    if card[0] == "3" and (card[1] == "4" or card[1] == "7"):
        return True
    return False

# Function to check if the credit card is Master Card


def is_mastercard(card, length):
    if length != 16:
        return False
    if card[0] == "5" and card[1] in ["1", "2", "3", "4", "5"]:
        return True
    return False

# Function to check if the credit card is Visa


def is_visa(card, length):
    if length > 16 or length < 13:
        return False
    if card[0] == "4":
        return True
    return False


main()
