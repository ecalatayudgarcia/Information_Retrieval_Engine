import sys
import os

comando = "./tiempo"
it = 10


if(len(sys.argv) == 2):
    print(f"n iters = {sys.argv[1]}")
    it = int(sys.argv[1])

os.system("rm tiempos.txt")
for i in range(it):
    os.system(comando)

with open("tiempos.txt","r") as t:
    lineas = 0
    tiempos = 0
    for linea in t:
        tiempo = linea.strip()
        tiempos+=float(tiempo)
        lineas+=1

print(f"Media de tiempos: {tiempos/lineas}")