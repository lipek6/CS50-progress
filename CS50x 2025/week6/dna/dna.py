import csv
import sys

# argv[1] = name of a CSV file
# argv[2] = a text file containing the DNA sequence to identify.


def main():

    # TODO: Check for command-line usage
    if len(sys.argv) != 3:
        print("Provide two command line arguments")
        return

    # TODO: Read database file into a variable
    database = []
    with open(sys.argv[1]) as file:
        reader = csv.DictReader(file)
        for row in reader:
            database.append(row)

    # TODO: Read DNA sequence file into a variable
    with open(sys.argv[2]) as file:
        sequence = file.read()

    # TODO: Find longest match of each STR in DNA sequence
    keys = list(database[0].keys())
    keys.remove("name")

    result = []
    for STR in keys:
        result.append(longest_match(sequence, STR))

    # TODO: Check database for matching profiles
    for person in database:
        match = 0
        for STR in keys:
            if int(person[STR]) == result[keys.index(STR)]:
                match += 1
                if match == len(keys):
                    print(f"{person["name"]}")
                    return

    print("No match")

    return


def longest_match(sequence, subsequence):
    """Returns length of longest run of subsequence in sequence."""

    # Initialize variables
    longest_run = 0
    subsequence_length = len(subsequence)
    sequence_length = len(sequence)

    # Check each character in sequence for most consecutive runs of subsequence
    for i in range(sequence_length):

        # Initialize count of consecutive runs
        count = 0

        # Check for a subsequence match in a "substring" (a subset of characters) within sequence
        # If a match, move substring to next potential match in sequence
        # Continue moving substring and checking for matches until out of consecutive matches
        while True:

            # Adjust substring start and end
            start = i + count * subsequence_length
            end = start + subsequence_length

            # If there is a match in the substring
            if sequence[start:end] == subsequence:
                count += 1

            # If there is no match in the substring
            else:
                break

        # Update most consecutive matches found
        longest_run = max(longest_run, count)

    # After checking for runs at each character in seqeuence, return longest run found
    return longest_run


main()


# Doesn't work properly, but can be useful if my new idea goes wrong:
# New note: That is a register of the suffereing that this problem set was, loved it.

# NEWER note: the code always worked, the only problem is that "if match == len(database)" "should be if match == len(keys)". So I writed a new code
# for nothing, but at least the newer looks better I think

# for i in range(len(database)):
#    match = 0
#    numerical_STR = 0
#    for STR in keys:
#        if int(database[i][STR]) == result[numerical_STR]:
#            match += 1
#            if match == len(database):
#                print(f"{database[i]["name"]}")
#                return
#        numerical_STR += 1
