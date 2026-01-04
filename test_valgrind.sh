[200~#!/bin/bash

echo "==========================================="
echo "   TEST VALGRIND - DÉTECTION DE FUITES"
echo "==========================================="
echo ""

# Compilation
echo "Compilation..."
make fclean > /dev/null 2>&1
make > /dev/null 2>&1

if [ $? -ne 0 ]; then
    echo "ERREUR DE COMPILATION !"
    make
    exit 1
fi

echo "Compilation réussie"
echo ""

# Crée un fichier de commandes de test
cat > /tmp/test_commands.txt << 'EOF'
pwd
ls
set X=test
echo $X
setenv Y=world
echo $Y
cd /tmp
pwd
cd -
pwd
ls *.c
exit
EOF

echo "Lancement de Valgrind..."
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
echo ""

# Lance valgrind
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./mysh < /tmp/test_commands.txt 2>&1 | tee /tmp/valgrind_output.txt

echo ""
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
echo ""

# Analyse des résultats
echo "RÉSUMÉ DES FUITES :"
echo ""

grep "definitely lost:" /tmp/valgrind_output.txt
grep "indirectly lost:" /tmp/valgrind_output.txt
grep "possibly lost:" /tmp/valgrind_output.txt
grep "still reachable:" /tmp/valgrind_output.txt

echo ""

# Extrait les bytes definitely lost
LOST=$(grep "definitely lost:" /tmp/valgrind_output.txt | awk '{print $4}')

if [ "$LOST" = "0" ]; then
    echo "AUCUNE FUITE ! PARFAIT !"
elif [ "$LOST" -lt "100" ]; then
    echo "FUITES  ($LOST bytes)"
else
    echo "FUITES IMPORTANTES ($LOST bytes) !"
fi

echo ""
echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
echo ""
echo "Rapport complet sauvegardé : /tmp/valgrind_output.txt"
echo "Pour voir le détail : cat /tmp/valgrind_output.txt"
echo ""
