# Membres du groupe
- Camilla SCHOESER
- Emma JIMENEZ-PIQUEMAL
- Anne-Cécile POISOT
- Yassine BENDALI

# Organisation du projet
### main.c
contient la boucle du mini-shell  
fait la récupération du Ctrl+C et s'arrète sur Ctrl+D

### Commande/generic_command
Contient le parsing et l 'exécution des commandes permises par fork-exec

### Commande/\<nom de la commande\>
Contient un fichier propre à chaque commande à implémenter