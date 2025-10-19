#!/bin/bash

# Liste des dossiers
folders=("test/syn-err" "test/sem-err" "test/good" "test/warn")

# Boucle sur chaque dossier
for folder in "${folders[@]}"; do
    echo "#======================== Testing files in $folder ========================#"

    for file in "$folder"/*.tpc; do
        filename=$(basename "$file")

        ./bin/tpcc < "$file"
        ret_code=$?

        echo ">>> $filename : OK (retour $ret_code)"
        
    done

    echo
done
