text = input("Text: ")

length = len(text)
# L is the average number of letters per 100 words in the text, and S is the average number of sentences per 100 words in the text.
L = 0
S = 0
W = 1

for i in range(length):
    # Find L (average number of letters per 100 words in the text)
    if text[i].isalpha():
        L += 1
    # Find S (number of phrases in the text)
    elif text[i] in [".", "!", "?"]:
        S += 1
    # Find W (number of words in the text)
    elif text[i].isspace():
        W += 1
# L is the average number of letters per 100 words in the text
L = (L / W) * 100
S = (S / W) * 100
result = (0.0588 * L) - (0.296 * S) - 15.8

if result < 1:
    print("Before Grade 1")
elif result < 16:
    print(f"Grade: {round(result)}")
else:
    print("Grade 16+")
