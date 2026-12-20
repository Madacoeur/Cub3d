#!/bin/bash
# lance ./cub3D sur toutes les cartes de maps/ et dit si le resultat est bon
# usage (depuis la racine du projet) : ./maps/test_maps.sh

BIN=./cub3D
OK=0
KO=0

# une carte invalide doit faire quitter le programme avec "Error" en 1re ligne
for map in maps/invalid/* maps/invalid/.cub; do
	# timeout : si la fenetre s'ouvre, le parsing a laisse passer l'erreur
	first=$(timeout 2 $BIN "$map" 2>&1 >/dev/null | head -n 1)
	if [ "$first" = "Error" ]; then
		echo "OK  invalide  $map"
		OK=$((OK + 1))
	else
		echo "KO  invalide  $map  (1re ligne : '$first')"
		KO=$((KO + 1))
	fi
done

# une carte valide doit ouvrir la fenetre sans erreur (on la coupe apres 2 s)
for map in maps/valid/*.cub; do
	out=$(timeout 2 $BIN "$map" 2>&1 >/dev/null)
	if [ $? -eq 124 ] && [ -z "$out" ]; then
		echo "OK  valide    $map"
		OK=$((OK + 1))
	else
		echo "KO  valide    $map  ($(echo "$out" | head -n 2 | tr '\n' ' '))"
		KO=$((KO + 1))
	fi
done

echo "--- $OK OK, $KO KO"
