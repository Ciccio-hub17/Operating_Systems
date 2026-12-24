#!/bin/bash
#Controlla ogni X secondi se un Utente U è loggato o ha fatto il logout
if [[ $# -ne 2 ]]; then
	echo "Numero di argomenti diverso da 2"
	exit 1
fi
while (( 1 )); do
	sleep $1
	if ! users | grep -w -q $2; then
		echo "L'utente $2 ha fatto il logout"
	else
		echo "L'utente $2 è ancora loggato"
	fi
done
exit 0
