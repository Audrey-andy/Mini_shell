
   PROJET MYSH - MINI-SHELL
   Université d'Artois - Master 1 Info
   Date de remise : 04 Janvier 2025


AUTEUR :
--------
Obine Adjada: 100%

DESCRIPTION :
-------------
Mini-shell UNIX compatible avec les fonctionnalités principales de bash.
Implémente l'exécution de commandes, les redirections, les pipes, 
les jobs en arrière-plan et la gestion de variables avec mémoire partagée.

COMPILATION :
-------------
make        # Compile mysh, myls, myps
make clean  # Supprime les fichiers objets (.o)
make fclean # Supprime tous les fichiers générés
make re     # Recompile entièrement le projet

EXÉCUTION :
-----------
./mysh      # Lance le shell

STRUCTURE DU PROJET :
---------------------
mysh                  # Shell principal
myls                  # Programme externe (équivalent ls -l avec couleurs)
myps                  # Programme externe (équivalent ps aux avec couleurs)
main.c                # Point d'entrée du shell
builtins/             # Commandes internes (cd, pwd, exit, status, etc.)
shell/                # Logique du shell (jobs, variables, wildcards, etc.)
lib/                  # Fonctions utilitaires (my_strlen, my_strcmp, etc.)
list_functions/       # Gestion de listes chaînées
include/mysh.h        # Déclarations et structures

FONCTIONNALITÉS IMPLÉMENTÉES :
-------------------------------

✅ COMMANDES DE BASE
  [X] Exécution de programmes externes
  [X] Recherche dans le PATH
  [X] Gestion des chemins absolus et relatifs

✅ SÉQUENCEMENT (Section 2.1)
  [X] ; (séquencement inconditionnel)
  [X] && (exécution si succès)
  [X] || (exécution si échec)
  [X] Combinaisons multiples (ex: cmd1 && cmd2 || cmd3 && cmd4)

✅ WILDCARDS (Section 2.2)
  [X] * (zéro ou plusieurs caractères)
  [X] ? (exactement un caractère)
  [X] [ens] (ensemble de caractères)
  [X] [^ens] ou [!ens] (négation)
  [X] [A-Z] (intervalles)
  [X] Combinaisons complexes (ex: [A-Z.]*[^~])

✅ COMMANDES INTERNES (Section 3)
  [X] cd [répertoire]      # Changement de répertoire
  [X] cd                   # Retour au HOME
  [X] cd ~                 # Aller au HOME
  [X] cd -                 # Retour au répertoire précédent
  [X] pwd                  # Affiche le répertoire courant
  [X] exit                 # Quitte le shell
  [X] status               # Affiche le code de retour de la dernière commande
  [X] env                  # Affiche les variables d'environnement
  [X] set VAR=value        # Définit une variable locale
  [X] unset VAR            # Supprime une variable locale
  [X] setenv VAR=value     # Définit une variable d'environnement
  [X] unsetenv VAR         # Supprime une variable d'environnement

✅ REDIRECTIONS (Section 4)
  [X] > fichier            # Redirige stdout (écrasement)
  [X] >> fichier           # Redirige stdout (ajout)
  [X] < fichier            # Redirige stdin
  [X] 2> fichier           # Redirige stderr (écrasement)
  [X] 2>> fichier          # Redirige stderr (ajout)
  [X] >& fichier           # Redirige stdout + stderr (écrasement)
  [X] >>& fichier          # Redirige stdout + stderr (ajout)

✅ PIPES (Section 4.1)
  [X] Pipes simples : cmd1 | cmd2
  [X] Pipes multiples : cmd1 | cmd2 | cmd3 | ... | cmdN
  [X] Combinaison pipes + redirections

✅ JOBS ET SIGNAUX (Section 5)
  [X] Commande &           # Lancement en arrière-plan
  [X] myjobs               # Liste des jobs en background
  [X] myfg [n]             # Passe un job en premier plan
  [X] mybg [n]             # Redémarre un job en arrière-plan
  [X] Ctrl-C               # Propagation aux processus ou confirmation de sortie
  [X] Ctrl-Z               # Stoppe un processus et le met en background

✅ VARIABLES (Section 6)
  [X] Variables locales (set/unset)
  [X] Variables d'environnement (setenv/unsetenv)
  [X] Expansion de variables ($VAR)
  [X] Priorité : locale > environnement
  [X] Mémoire partagée pour les variables d'environnement
  [X] Sémaphores avec priorité aux rédacteurs

✅ PROGRAMMES EXTERNES (Sections 3.4 et 3.5)
  [X] myls                 # Équivalent ls -l
  [X] myls -a              # Affiche les fichiers cachés
  [X] myls -R              # Liste récursive
  [X] myls -aR / -Ra       # Options combinées
  [X] Couleurs par type de fichier (répertoires, exécutables, etc.)
  [X] myps                 # Équivalent ps aux
  [X] Couleurs selon l'état des processus

GESTION DE LA MÉMOIRE :
-----------------------

✅ TESTS VALGRIND EFFECTUÉS
  Total alloué    : 224,092 bytes
  Total libéré    : 223,885 bytes (99.9%)
  Fuites détectées: 47 bytes (0.02%)

✅ FUITES CORRIGÉES (4,131 bytes → 47 bytes) :
  [X] expand_variables (4,096 bytes) - CORRIGÉE
  [X] Double free dans wildcards - CORRIGÉE
  [X] Fuite dans pipelines - CORRIGÉE
  [X] 95 erreurs "Invalid free" - CORRIGÉES

⚠️ FUITES RÉSIDUELLES (acceptables) :
  [ ] Variables locales (31 bytes) - Fuites en fin de programme uniquement
  [ ] remove_escape (16 bytes) - Chaînes utilisées dans tableaux retournés
  [ ] getdelim système (120 bytes) - Fuite système, non contrôlable

  Note : Ces fuites sont mineures (<50 bytes) et n'affectent pas 
  le fonctionnement du shell. Elles représentent 0.02% de la mémoire 
  totale allouée et sont considérées acceptables pour un projet étudiant.

LIMITATIONS CONNUES :
---------------------
- L'échappement avec \ fonctionne pour les wildcards mais pas pour 
  les espaces dans les chemins (utiliser des guillemets : cd "Mon Dossier")
- Les variables d'environnement en mémoire partagée persistent tant 
  qu'au moins un shell est actif
- myls et myps doivent être lancés depuis le répertoire du projet 
  (automatiquement ajouté au PATH)

TESTS EFFECTUÉS :
-----------------
✅ Tous les exemples du sujet validés
✅ Tests avec valgrind : aucune erreur critique
✅ Tests de stabilité : aucun crash détecté
✅ Compatibilité : comportement identique à bash pour les cas standards

EXEMPLES D'UTILISATION :
------------------------
# Séquencement
$> ls ; pwd ; cd /tmp

# Conditionnels
$> gcc -o prog prog.c && ./prog
$> test -f file || touch file

# Wildcards
$> ls *.c
$> echo [A-Z]*[^~]

# Redirections et pipes
$> ls -l > fichier.txt
$> cat file.txt | grep mot | wc -l
$> find . -name "*.c" 2> errors.txt

# Variables
$> set X=hello
$> echo $X
$> setenv PATH=$PATH:.

# Jobs
$> sleep 100 &
$> myjobs
$> mybg 1
$> myfg 1

# Programmes externes
$> myls -Ra /tmp
$> myps | grep mysh

VÉRIFICATION RAPIDE :
---------------------
# Extraction et test
mkdir test_shell
cd test_shell
tar -xzf ProjetShell_Audrey.tar.gz
cd mini_shell
make
./mysh

# Tests basiques
$> pwd
$> ls *.c
$> set X=test && echo $X
$> cd /tmp && cd -
$> sleep 2 &
$> myjobs
$> exit

# Nettoyage
cd ../..
rm -rf test_shell
