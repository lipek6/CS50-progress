#About Byte:
vel = 2 #velocidade de Byte em m/s
pausa = 15 #minutos em que Byte ficará parada

#Locations:
cin_x = 500 #cordenada x do cin
cin_y = 100 #cordenada y do cin

concha_name = "Concha Acústica da UFPE"
concha_x = 400
concha_y = 500

lago_name = "Laguinho da UFPE"
lago_x = 300
lago_y = 1000

hospital_name = "Hospital das Clínicas"
hospital_x = 1000
hospital_y = 1000

gin_name = "Ginásio e Pista de Atletismo da UFPE"
gin_x = 800
gin_y = 100

#Operations:
destination = input()

if destination == concha_name:
    distance = (pow(pow(cin_x - concha_x, 2) + pow(cin_y - concha_y, 2), 0.5)) * 2
    time = ((distance / vel) / 60) + pausa
elif destination == lago_name:
    distance = (pow(pow(cin_x - lago_x, 2) + pow(cin_y - lago_y, 2), 0.5)) * 2
    time = ((distance / vel) / 60) + pausa
elif destination == hospital_name:
    distance = (pow(pow(cin_x - hospital_x, 2) + pow(cin_y - hospital_y, 2), 0.5)) * 2
    time = ((distance / vel) / 60) + pausa
else:
    distance = (pow(pow(cin_x - gin_x, 2) + pow(cin_y - gin_y, 2), 0.5)) * 2
    time = ((distance / vel) / 60) + pausa

print(f"Byte visitou {destination}, caminhou {distance:.0f} metros e gastou {time:.0f} minutos passeando")

if destination == concha_name:
    print("Aqui é muito grande mesmo! Muitos eventos ocorrem por aqui!")
elif destination == lago_name:
    print("Nossa, mas esse lago é longe hein?!")
elif destination == hospital_name:
    print("Um dos hospitais mais importantes do estado também fica na área do Campus da UFPE!")
else:
    print("Que legal! O Ginásio é bem perto do CIn!")
