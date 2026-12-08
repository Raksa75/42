#!/bin/bash
# raksa recup : recupere un fichier telecharge (sous Windows avec WSL, ou sous Linux).
# - trouve le dossier Telechargements tout seul (WSL : C:\Users\<compte>\Downloads)
# - une archive (.tar.gz, .tgz, .tar, .zip) est extraite, a la racine du repo si elle
#   en vient (ses dossiers existent deja a la racine), sinon dans le dossier courant
# - un autre fichier est copie dans le dossier courant
# - montre ce qui va etre remplace et demande avant d'ecraser
# - remet les fins de ligne Linux dans les fichiers texte venus de Windows (CRLF)
#
# Reglages possibles : WIN_USER (compte Windows), RAKSA_DOWNLOADS (dossier a utiliser).

RECUP_WIN_USERS="${RECUP_WIN_USERS:-/mnt/c/Users}"

recup_downloads() {
	local u d
	if [ -n "$RAKSA_DOWNLOADS" ]; then
		echo "$RAKSA_DOWNLOADS"
		return 0
	fi
	if [ -d "$RECUP_WIN_USERS" ]; then
		u="$WIN_USER"
		[ -z "$u" ] && u="$(cd /mnt/c 2>/dev/null && cmd.exe /c 'echo %USERNAME%' 2>/dev/null | tr -d '\r')"
		if [ -z "$u" ] || [ ! -d "$RECUP_WIN_USERS/$u" ]; then
			# sinon : le seul vrai compte de C:\Users
			u="$(ls "$RECUP_WIN_USERS" 2>/dev/null | grep -v -x -e Public -e Default -e 'Default User' \
				-e 'All Users' -e desktop.ini -e WsiAccount -e defaultuser0)"
			[ "$(echo "$u" | grep -c .)" -ne 1 ] && u=""
		fi
		if [ -n "$u" ] && [ -d "$RECUP_WIN_USERS/$u/Downloads" ]; then
			echo "$RECUP_WIN_USERS/$u/Downloads"
			return 0
		fi
	fi
	d="$(xdg-user-dir DOWNLOAD 2>/dev/null)"
	if [ -n "$d" ] && [ "$d" != "$HOME" ] && [ -d "$d" ]; then
		echo "$d"
		return 0
	fi
	for d in "$HOME/Downloads" "$HOME/Téléchargements"; do
		[ -d "$d" ] && { echo "$d"; return 0; }
	done
	return 1
}

# Fichiers du dossier, du plus recent au plus ancien ($2 : debut du nom, facultatif)
recup_latest() {
	find "$1" -maxdepth 1 -type f ! -name '*.crdownload' ! -name '*.part' ! -name '*.tmp' \
		! -name 'desktop.ini' ! -name '*:Zone.Identifier' -iname "${2}*" -printf '%T@\t%p\n' 2>/dev/null \
		| sort -rn | cut -f2-
}

recup_short() { echo "${1/#$HOME/\~}"; }

recup_age() {
	local s=$(( $(date +%s) - $(stat -c %Y "$1") ))
	if [ $s -lt 60 ]; then echo "a l'instant"
	elif [ $s -lt 3600 ]; then echo "il y a $((s / 60)) min"
	elif [ $s -lt 86400 ]; then echo "il y a $((s / 3600)) h"
	else echo "il y a $((s / 86400)) j"; fi
}

recup_is_archive() {
	case "${1,,}" in
		*.tar.gz|*.tgz|*.tar|*.zip) return 0 ;;
	esac
	return 1
}

recup_entries() {
	case "${1,,}" in
		*.tar.gz|*.tgz) tar -tzf "$1" 2>/dev/null ;;
		*.tar) tar -tf "$1" 2>/dev/null ;;
		*.zip)
			if command -v unzip >/dev/null 2>&1; then unzip -Z1 "$1"
			else python3 -I -c 'import sys, zipfile; print("\n".join(zipfile.ZipFile(sys.argv[1]).namelist()))' "$1"; fi ;;
	esac
}

recup_extract() {
	case "${1,,}" in
		*.tar.gz|*.tgz) tar -xzf "$1" -C "$2" ;;
		*.tar) tar -xf "$1" -C "$2" ;;
		*.zip)
			if command -v unzip >/dev/null 2>&1; then unzip -o -q "$1" -d "$2"
			else python3 -I -m zipfile -e "$1" "$2"; fi ;;
	esac
}

recup_is_text() {
	case "$(basename "$1")" in
		*.c|*.h|*.sh|*.md|*.txt|*.conf|*.py|*.cpp|*.hpp|*.mk|Makefile|.gitignore) return 0 ;;
	esac
	return 1
}

# Remet les fins de ligne Linux (\n) dans les fichiers texte qui ont celles de Windows (\r\n)
recup_fix_crlf() {
	local f n=0
	for f in "$@"; do
		[ -f "$f" ] && recup_is_text "$f" && grep -q $'\r' "$f" || continue
		sed -i 's/\r$//' "$f"
		n=$((n + 1))
	done
	[ $n -gt 0 ] && echo -e "  ${DIM}Fins de ligne Windows corrigees dans $n fichier(s).${RESET}"
	return 0
}

recup_archive() {
	local file="$1" dest root entries tops t bad=0 news=() olds=() e list=()
	entries="$(recup_entries "$file")" || { echo -e "  ${RED}Archive illisible : $file${RESET}"; return 1; }
	if echo "$entries" | grep -q -e '^/' -e '\(^\|/\)\.\.\(/\|$\)'; then
		echo -e "  ${RED}Archive refusee : elle contient des chemins qui sortent du dossier (/ ou ..).${RESET}"
		return 1
	fi
	# a la racine du repo si tous ses dossiers du haut y existent deja
	dest="$PWD"
	root="$(git rev-parse --show-toplevel 2>/dev/null)"
	if [ -n "$root" ]; then
		tops="$(echo "$entries" | sed 's#^\./##' | cut -d/ -f1 | grep . | sort -u)"
		for t in $tops; do [ -e "$root/$t" ] || bad=1; done
		[ $bad = 0 ] && dest="$root"
	fi
	while IFS= read -r e; do
		e="${e#./}"
		[ -z "$e" ] || [[ "$e" == */ ]] && continue
		if [ -e "$dest/$e" ]; then olds+=("$e"); else news+=("$e"); fi
	done <<< "$entries"
	echo -e "\n  ${BOLD}$(basename "$file")${RESET}  ${DIM}($(recup_age "$file"))${RESET}"
	echo -e "  Destination : ${CYAN}$(recup_short "$dest")${RESET}"
	[ "$dest" != "$PWD" ] && echo -e "  ${DIM}(la racine du repo : l'archive en vient)${RESET}"
	echo -e "  ${GREEN}${#news[@]} nouveau(x) fichier(s)${RESET}, ${YELLOW}${#olds[@]} fichier(s) remplace(s)${RESET}"
	for e in "${olds[@]:0:12}"; do echo -e "    ${YELLOW}~${RESET} $e"; done
	[ ${#olds[@]} -gt 12 ] && echo -e "    ${DIM}... et $(( ${#olds[@]} - 12 )) autres${RESET}"
	ask_yes_no "Extraire ici ?" "o" || { echo -e "  ${DIM}Rien n'a ete fait.${RESET}"; return 1; }
	recup_extract "$file" "$dest" || { echo -e "  ${RED}L'extraction a echoue.${RESET}"; return 1; }
	mapfile -t list < <(echo "$entries" | sed 's#^\./##')
	(cd "$dest" && recup_fix_crlf "${list[@]}")
	echo -e "  ${GREEN}✔ Extrait dans $(recup_short "$dest")${RESET}"
	[ -n "$root" ] && echo -e "  ${DIM}git status pour voir ce qui a change.${RESET}"
	return 0
}

recup_file() {
	local file="$1" name
	name="$(basename "$file")"
	echo -e "\n  ${BOLD}$name${RESET}  ${DIM}($(recup_age "$file"))${RESET}"
	echo -e "  Destination : ${CYAN}$(recup_short "$PWD")/$name${RESET}"
	if [ -e "$PWD/$name" ]; then
		echo -e "  ${YELLOW}Un fichier $name existe deja ici : il sera remplace.${RESET}"
		ask_yes_no "Le remplacer ?" "n" || { echo -e "  ${DIM}Rien n'a ete fait.${RESET}"; return 1; }
	else
		ask_yes_no "Le copier ici ?" "o" || { echo -e "  ${DIM}Rien n'a ete fait.${RESET}"; return 1; }
	fi
	cp "$file" "$PWD/$name" || return 1
	recup_fix_crlf "$PWD/$name"
	[[ "$name" == *.sh ]] && chmod +x "$PWD/$name"
	echo -e "  ${GREEN}✔ Copie dans $(recup_short "$PWD")/${RESET}"
}

recup_usage() {
	echo -e "  ${CYAN}raksa recup${RESET}           choisit un des derniers fichiers telecharges et le met ici"
	echo -e "  ${CYAN}raksa recup <nom>${RESET}     le dernier telechargement dont le nom commence par <nom>"
	echo -e "  ${CYAN}raksa recup -l${RESET}        liste les derniers telechargements"
	echo -e "  ${DIM}Une archive (.tar.gz, .zip) est extraite, a la racine du repo si elle en vient.${RESET}"
	echo -e "  ${DIM}Un autre fichier est copie dans le dossier courant.${RESET}"
}

recup_cmd() {
	local dl list=() names=() f
	case "$1" in
		-h|--help|aide) recup_usage; return 0 ;;
	esac
	if ! dl="$(recup_downloads)"; then
		echo -e "  ${RED}Je ne trouve pas ton dossier Telechargements.${RESET}"
		echo -e "  Indique-le : ${CYAN}export RAKSA_DOWNLOADS=/mnt/c/Users/<compte>/Downloads${RESET}"
		return 1
	fi
	mapfile -t list < <(recup_latest "$dl" "$([ "$1" != -l ] && echo "$1")" | head -10)
	if [ ${#list[@]} -eq 0 ]; then
		if [ -n "$1" ] && [ "$1" != -l ]; then
			echo -e "  ${RED}Aucun telechargement ne commence par \"$1\" dans $dl${RESET}"
		else
			echo -e "  ${YELLOW}Aucun fichier dans $dl${RESET}"
		fi
		return 1
	fi
	if [ "$1" = -l ]; then
		echo -e "\n  ${BOLD}Derniers telechargements${RESET}  ${DIM}($dl)${RESET}\n"
		for f in "${list[@]}"; do printf "    %-40s ${DIM}%s${RESET}\n" "$(basename "$f")" "$(recup_age "$f")"; done
		return 0
	fi
	if [ -n "$1" ]; then
		f="${list[0]}"
	else
		for f in "${list[@]:0:6}"; do names+=("$(basename "$f")  ${DIM}$(recup_age "$f")${RESET}"); done
		echo -e "\n  ${DIM}Dossier : $dl${RESET}"
		select_menu 0 "Quel fichier recuperer ?" "${names[@]}" "${DIM}Annuler${RESET}"
		[ "$MENU_RESULT" -ge "${#names[@]}" ] && return 0
		f="${list[$MENU_RESULT]}"
	fi
	if recup_is_archive "$f"; then recup_archive "$f"; else recup_file "$f"; fi
}
