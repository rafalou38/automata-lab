# Délai entre les mises a jour de l'automate (en secondes)
vitesse = 0.1

def initialiser_grille(rows, cols):
    # Crée une grille initiale avec des cellules mortes (0)
    pass
    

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