humor = input()
senta = int(input())
patinha = int(input())
fica = int(input())
pega = int(input())
comando = input()

if humor == "Brincalhão":
    if comando == "Senta":
        print("Ele parece estar muito animado para isso!")
    if comando == "Fica":
        print("Ele não consegue ficar parado")
if humor == "Preguiçoso":
    if comando == "Pega":
        print("Quem não tem seu momento de preguiça?")

if comando == "Senta":
    senta += 1
    if senta >= 3 and not humor == "Brincalhão":
        print("Byte é o melhor")
    elif not humor == "Brincalhão":
        print("Parece que ele não aprendeu esse truque ainda")

elif comando == "Dá a patinha":
    patinha += 1
    if patinha >= 3:
        print("Ele é um bom garoto!")
    else:
        print("Parece que ele não aprendeu esse truque ainda")
elif comando == "Fica":
    fica += 1
    if fica >= 3 and not humor == "Brincalhão":
        print("Ele está aprendendo")
    elif not humor == "Brincalhão":
        print("Parece que ele não aprendeu esse truque ainda")
elif comando == "Pega":
    pega += 1
    if pega >= 3 and not humor == "Preguiçoso":
        print("Ele é muito ágil!")
    elif not humor == "Preguiçoso":
        print("Parece que ele não aprendeu esse truque ainda")






print(f"O nosso novo mascote estava {humor} e aprendeu o(s) seguinte(s) truque(s):")
if senta >= 3:
    print("Senta")
if patinha >= 3:
    print("Dá a patinha")
if fica >= 3:
    print("Fica")
if pega >= 3:
    print("Pega")


