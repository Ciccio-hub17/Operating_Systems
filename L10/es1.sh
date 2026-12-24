#!/bin/bash
#primo programma in bash
if [[ $# -ne 1 ]]; then
	echo "Il numero di argomenti è diverso da 1"
	exit 1
fi
if [[ -e "./$1" ]]; then
	echo "Il file esiste nella cartella corrente: "
	pwd
	exit 0
fi
res=$(find . -name $1)
if [[ -z $res ]]; then
	echo "Il file non esiste qui dentro"
else 
	echo "Il file esiste in questo path: $res"
fi
exit 0
