# Membres du groupe
- Camilla SCHOESER
- Emma JIMENEZ-PIQUEMAL
- Anne-Cécile POISOT
- Yassine BENDALI

# Organisation du projet
### main.c
contient la boucle du mini-shell  
fait la récupération du Ctrl+C et s'arrète sur Ctrl+D

* `main.c` : Boucle principale du shell et gestion des signaux.
* `commands/` : Contient un fichier propre à chaque commande spécifique
* `commands/g_command.c` : Contient le parsing et l 'exécution des commandes permises par fork-exec


# Fonctionnalités

### Commandes Standard & Navigation

* Exécution de n'importe quelle commande système (`ls`, `pwd`, `top`...).
* **Navigation :** Utilisation des flèches **Haut/Bas** pour l'historique et **Gauche/Droite** pour éditer la ligne.
* **Interruption :** `Ctrl+C` interrompt le processus en cours sans quitter le shell.

### Redirections et Pipes

* **Pipes :** `ls | grep .c`
* **Redirections :** `ls > out.txt`, `cat < in.txt`
* **Redirections doubles (Both) :** `command > out.txt < in.txt`

### Commandes Internes Spéciales

* `myinfo` : Affiche des informations sur le système (OS, uptime, load average).
* `myenv` : Affiche les variables d'environnement.
* `mymaps -p <PID>` : Affiche les régions mémoire d'un processus.
* `mydump -p <PID> --start <0xADDR> --end <0xADDR> -o <file>` : Extrait le contenu de la mémoire d'un processus vers un fichier binaire.

# Lancement du projet
### Prérequis

Pour compiler et utiliser ce shell avec les fonctionnalités de navigation (flèches directionnelles), vous devez installer la bibliothèque **GNU Readline**.

Sur **Ubuntu / Debian** :

```bash
sudo apt-get update
sudo apt-get install libreadline-dev

```

### Compilation
**Pour nettoyer les fichiers objets et l'exécutable :**
```bash
make clean

```

**Pour compiler le projet :**
```bash
make

```

### Lancement

Une fois compilé, lancez le shell avec la commande suivante :

```bash
./main

```
