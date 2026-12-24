#!/bin/bash
#devo controllare ogni sotto cartella e cambiare i nomi dei file

cambio() {
	local dir="$1"
	shift
	for f in "$dir"/*; do
		[[ -e "$f" ]] || continue
		if [[ -d "$f" ]]; then
			cambio "$f" $@
		else
			file=$(basename "$f")
			minuscole="$*"
			maiuscole=$(echo "$minuscole" | tr 'a-z' 'A-Z')
			nuovo=$(echo "$file" | tr "$minuscole" "$maiuscole")
			if [[ "$file" != "$nuovo" ]]; then
				mv "$f" "$dir"/"$nuovo"
			fi
		fi
	done

}


if [[ $# -lt 2 ]]; then
	echo "Il numero di argomenti è minore di 2"
	exit 1
fi
dir=$1
shift
cambio $dir $@

