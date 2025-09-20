#get input from the user
pack_count = int(input("Quantos packs você tem?"))
while pack_count <= 3:
    print("digite pelo menos 3 packs")
    pack_count = int(input("Quantos packs você tem? (mínimo = 3)"))

#operations
village_packs = int(pack_count / 3)
lost_packs = int(pack_count % 3)

#output 1 = amount of iron per village
print(f"Você dará {village_packs} packs para cada vila")
#output 2 = amount of iron that will be lost
if lost_packs != 0:
    print(f"Você irá descartar {lost_packs} packs")

