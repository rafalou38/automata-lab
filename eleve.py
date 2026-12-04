from random import random

vitesse = 0.005

def initialiser_grille(rows, cols, grille):
    for i in range(rows):
        for j in range(cols):
            # 60-70
            if(i == rows/2 and j > 60 and j < cols - 60):
                grille[j * rows + i] = 1
            else:
                grille[j * rows + i] = 0
            # grille[j * rows + i] = random() < 0.2


def gol(voisins, etat):
    if etat == 1:
        if voisins < 2 or voisins > 3:
            return 0
        else:
            return 1
    else:
        if voisins == 3:
            return 1
        else:
            return 0