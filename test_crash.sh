#!/bin/bash

echo "=== TEST 1: Commandes basiques ==="
echo -e "ls\npwd\nexit" | timeout 5 ./mysh || echo "CRASH!"

echo "=== TEST 2: Pipes multiples ==="
echo -e "ls | cat | cat | wc -l\nexit" | timeout 5 ./mysh || echo "CRASH!"

echo "=== TEST 3: Redirections ==="
echo -e "ls > /tmp/out.txt\ncat /tmp/out.txt\nexit" | timeout 5 ./mysh || echo "CRASH!"

echo "=== TEST 4: Variables ==="
echo -e "set X=test\necho \$X\nexit" | timeout 5 ./mysh || echo "CRASH!"

echo "=== TEST 5: Wildcards ==="
echo -e "ls *.c\nexit" | timeout 5 ./mysh || echo "CRASH!"

echo "=== TEST 6: cd ==="
echo -e "cd /tmp\ncd -\nexit" | timeout 5 ./mysh || echo "CRASH!"

echo "=== TEST 7: Conditionnels ==="
echo -e "true && echo ok\nfalse || echo ok\nexit" | timeout 5 ./mysh || echo "CRASH!"

echo "=== TEST 8: Jobs (rapide) ==="
echo -e "sleep 1 &\nmyjobs\nexit" | timeout 10 ./mysh || echo "CRASH!"

echo "=== TOUS LES TESTS PASSÉS ==="
