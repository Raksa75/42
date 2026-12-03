#!/bin/bash
# Simulateur d'examen 42, lance par "raksa exam" (ce fichier est charge par raksa.sh).
#
# - Les sujets (sub.txt) et la plupart des solutions de reference viennent du depot
#   terminal-42s/42_examshell, telecharge au premier lancement dans exam/banque/
#   (non suivi par git).
# - Les tests, les main de test et les solutions corrigees sont dans
#   exam/exercices/<exercice>/ : tests.txt, main.c (exercices de fonction),
#   solution.c (remplace la solution du depot quand elle est fausse), *.h.
# - L'examen se passe dans ~/exam : ex0/consigne/consigne.txt et ex0/rendu/, puis ex1...

EXAM_HOME="$TESTERS/exam"
EXAM_BANK="$EXAM_HOME/banque"
EXAM_BANK_URL="https://github.com/terminal-42s/42_examshell"
EXAM_BANK_COMMIT="040f5df08651c9d640bcb7f0df00d0e21153eb57"
EXAM_RANK="rank02"
EXAM_DUREE=$((3 * 3600))
EXAM_TIMEOUT=5
EXAM_WORK="${RAKSA_EXAM_DIR:-$HOME/exam}"
EXAM_STATE="$EXAM_WORK/.session"
EXAM_VARS="E_MODE E_START E_DUREE E_NUM E_LEVEL E_EXO E_ESSAIS E_SCORE E_DONNES E_HISTO E_FINI"

# ---------------------------------------------------------------- banque de sujets

ex_rank_dir() { echo "$EXAM_BANK/.resources/$EXAM_RANK"; }
ex_bank_ok() { [ -f "$(ex_rank_dir)/level0/first_word/sub.txt" ]; }

ex_fetch_bank() {
	local tmp="$EXAM_BANK.tmp"
	ex_bank_ok && return 0
	if ! command -v git >/dev/null 2>&1; then
		echo -e "  ${RED}git n'est pas installe : impossible de telecharger les sujets.${RESET}"
		return 1
	fi
	echo -e "\n  ${CYAN}Premier lancement : je telecharge les sujets d'examen${RESET}"
	echo -e "  ${DIM}($EXAM_BANK_URL)${RESET}"
	rm -rf "$tmp"
	if git init -q "$tmp" && git -C "$tmp" fetch -q --depth 1 "$EXAM_BANK_URL" "$EXAM_BANK_COMMIT" \
		&& git -C "$tmp" checkout -q FETCH_HEAD 2>/dev/null; then
		rm -rf "$EXAM_BANK"
		mv "$tmp" "$EXAM_BANK"
		echo -e "  ${GREEN}✔ Sujets telecharges.${RESET}"
		return 0
	fi
	rm -rf "$tmp"
	echo -e "  ${RED}Telechargement impossible : verifie ta connexion internet, puis relance raksa exam.${RESET}"
	return 1
}

ex_levels() {
	local d
	for d in "$(ex_rank_dir)"/level*/; do
		d="${d%/}"
		echo "${d##*level}"
	done | sort -n
}

ex_nb_levels() { ex_levels | wc -l; }

ex_exos_of_level() {
	local d n
	for d in "$(ex_rank_dir)/level$1"/*/; do
		n="$(basename "$d")"
		[ -f "$d/sub.txt" ] && [ -f "$EXAM_HOME/exercices/$n/tests.txt" ] && echo "$n"
	done
}

ex_level_of() {
	local l
	for l in $(ex_levels); do
		[ -f "$(ex_rank_dir)/level$l/$1/sub.txt" ] && { echo "$l"; return 0; }
	done
	return 1
}

ex_sub() { echo "$(ex_rank_dir)/level$E_LEVEL/$E_EXO/sub.txt"; }

# "Expected files   : a.c, b.h" -> a.c b.h
ex_expected() {
	grep -i -m1 '^Expected files' "$1" | sed 's/^[^:]*:[[:space:]]*//; s/,/ /g' | tr -d '\r'
}

# "Allowed functions: write, malloc" -> write malloc ("None", "-" ou vide -> rien)
ex_allowed() {
	grep -i -m1 '^Allowed functions' "$1" | sed 's/^[^:]*:[[:space:]]*//; s/,/ /g' | tr -d '\r' \
		| tr 'A-Z' 'a-z' | sed 's/\bnone\b//; s/^[[:space:]]*-[[:space:]]*$//'
}

# ---------------------------------------------------------------- session

ex_save() {
	local v
	mkdir -p "$EXAM_WORK"
	for v in $EXAM_VARS; do printf '%s=%q\n' "$v" "${!v}"; done > "$EXAM_STATE"
}

ex_load() {
	local v
	for v in $EXAM_VARS; do unset "$v"; done
	[ -f "$EXAM_STATE" ] && source "$EXAM_STATE"
}

ex_active() { ex_load; [ -f "$EXAM_STATE" ] && [ "$E_FINI" = 0 ]; }

ex_now() { date +%s; }

ex_left() { echo $((E_START + E_DUREE - $(ex_now))); }

ex_time_over() { [ "$E_MODE" = exam ] && [ "$(ex_left)" -le 0 ]; }

ex_fmt() {
	local s=$1
	[ "$s" -lt 0 ] && s=0
	printf '%dh%02d:%02d' $((s / 3600)) $((s % 3600 / 60)) $((s % 60))
}

ex_short() { echo "${1/#$HOME/\~}"; }

# Range ou supprime un ancien examen avant d'en commencer un nouveau.
ex_prepare_workdir() {
	local dest
	if [ -d "$EXAM_WORK" ] && [ -n "$(ls -A "$EXAM_WORK" 2>/dev/null)" ]; then
		echo -e "\n  ${YELLOW}Le dossier $(ex_short "$EXAM_WORK") contient deja un examen.${RESET}"
		select_menu 0 "Qu'est-ce que j'en fais ?" \
			"Je le garde dans $(ex_short "$EXAM_WORK")_anciens/" \
			"Je le supprime" "${DIM}Annuler${RESET}"
		case "$MENU_RESULT" in
			0) dest="${EXAM_WORK}_anciens/$(date +%Y-%m-%d_%H-%M-%S)"
			   mkdir -p "$(dirname "$dest")" && mv "$EXAM_WORK" "$dest" || return 1
			   echo -e "  ${DIM}Ancien examen range dans $(ex_short "$dest")${RESET}" ;;
			1) rm -rf "$EXAM_WORK" ;;
			*) return 1 ;;
		esac
	fi
	mkdir -p "$EXAM_WORK/traces"
}

ex_start() {
	local mode="$1" level="$2" exo="$3"
	ex_prepare_workdir || return 1
	screen_off 2>/dev/null
	E_MODE="$mode"
	E_START="$(ex_now)"
	E_DUREE=0
	[ "$mode" = exam ] && E_DUREE=$EXAM_DUREE
	E_NUM=0
	E_SCORE=0
	E_DONNES=""
	E_HISTO=""
	E_FINI=0
	clear 2>/dev/null
	if [ "$mode" = exam ]; then
		box "$MAGENTA" "${BOLD}${MAGENTA}EXAMEN $EXAM_RANK${RESET}" "" \
			"Duree : $(ex_fmt "$E_DUREE"), niveaux 0 a $(($(ex_nb_levels) - 1))" \
			"Un exercice au hasard par niveau : reussis-le pour passer au suivant." \
			"La console d'examen s'ouvre : code, puis tape ${BOLD}grademe${RESET}."
	else
		box "$CYAN" "${BOLD}${CYAN}ENTRAINEMENT $EXAM_RANK${RESET}  ${DIM}(sans chrono)${RESET}" "" \
			"La console d'examen s'ouvre : code, puis tape ${BOLD}grademe${RESET}." \
			"Apres une reussite, tu recois un autre exercice du meme niveau."
	fi
	ex_new_exo "$level" "$exo"
}

# Choisit un exercice du niveau, pas encore donne dans cette session si possible.
ex_pick() {
	local list=() e
	for e in $(ex_exos_of_level "$1"); do
		[[ " $E_DONNES " == *" $e "* ]] || list+=("$e")
	done
	[ ${#list[@]} -eq 0 ] && list=($(ex_exos_of_level "$1"))
	echo "${list[RANDOM % ${#list[@]}]}"
}

ex_new_exo() {
	local level="$1" exo="$2" dir sub h
	[ -z "$exo" ] && exo="$(ex_pick "$level")"
	E_LEVEL="$level"
	E_EXO="$exo"
	E_ESSAIS=0
	E_DONNES="$E_DONNES $exo"
	dir="$EXAM_WORK/ex$E_NUM"
	sub="$(ex_sub)"
	mkdir -p "$dir/consigne" "$dir/rendu"
	cp "$sub" "$dir/consigne/consigne.txt"
	# en-tetes fournis par le sujet (ex : list.h pour sort_list), mais pas ceux a rendre
	for h in "$EXAM_HOME/exercices/$exo"/*.h; do
		[ -f "$h" ] || continue
		h="$(basename "$h")"
		grep -qw "$h" "$sub" && [[ " $(ex_expected "$sub") " != *" $h "* ]] \
			&& cp "$EXAM_HOME/exercices/$exo/$h" "$dir/consigne/"
	done
	ex_save
	ex_announce
}

ex_announce() {
	local dir="$EXAM_WORK/ex$E_NUM" f files=""
	for f in $(ex_expected "$(ex_sub)"); do files="$files $(ex_short "$dir/rendu/$f")"; done
	echo
	box "$CYAN" "${BOLD}Exercice $E_NUM  ·  niveau $E_LEVEL  ·  ${CYAN}$E_EXO${RESET}" "" \
		"Consigne : $(ex_short "$dir/consigne/consigne.txt")" \
		"A rendre :$files"
	echo
	sed 's/^/    /' "$dir/consigne/consigne.txt"
	echo
}

# ---------------------------------------------------------------- correction

ex_signal() {
	case "$1" in
		139) echo "Segmentation fault : acces a une memoire interdite (pointeur NULL, depassement de tableau...)" ;;
		134) echo "Abort : souvent un free en double ou une memoire abimee" ;;
		136) echo "Floating point exception : division ou modulo par zero" ;;
		135) echo "Bus error : acces memoire invalide" ;;
		*) echo "le programme a ete tue par le signal $(($1 - 128))" ;;
	esac
}

# Affiche un fichier facon "cat -A", decale, limite a 15 lignes.
ex_show() {
	local n
	n=$(wc -l < "$1")
	if [ ! -s "$1" ]; then
		echo "    (rien)"
		return
	fi
	cat -A "$1" | head -15 | sed 's/^/    /'
	[ "$n" -gt 15 ] && echo "    ... ($n lignes en tout)"
}

# Echec : titre + message, avec la trace aussi ecrite dans le fichier de trace.
ex_fail() {
	local title="$1" detail="$2"
	echo
	box "$RED" "${BOLD}${RED}✘ ECHEC${RESET}  ·  $E_EXO  ·  essai $E_ESSAIS" "" "$title"
	[ -n "$detail" ] && [ -s "$detail" ] && cat "$detail"
	{
		echo "Exercice $E_EXO (ex$E_NUM, niveau $E_LEVEL) - essai $E_ESSAIS - $(date '+%d/%m/%Y %H:%M:%S')"
		echo "ECHEC : $title"
		echo
		[ -n "$detail" ] && [ -f "$detail" ] && strip_colors < "$detail"
	} > "$TRACE_FILE"
	echo -e "\n  ${DIM}Trace : $(ex_short "$TRACE_FILE")${RESET}"
	ex_save
}

ex_grade() {
	local exo="$E_EXO" dir="$EXAM_WORK/ex$E_NUM" bank mine tmp sub f s missing=() wrong=()
	local srcs=() allowed forbidden=() kind cmdname line args n total passed failed rs us
	local first="" fkind="" fline="" note
	bank="$(ex_rank_dir)/level$E_LEVEL/$exo"
	mine="$EXAM_HOME/exercices/$exo"
	sub="$bank/sub.txt"
	E_ESSAIS=$((E_ESSAIS + 1))
	mkdir -p "$EXAM_WORK/traces"
	TRACE_FILE="$EXAM_WORK/traces/ex${E_NUM}_${exo}_essai${E_ESSAIS}.txt"
	tmp="$(mktemp -d)"
	mkdir -p "$tmp/ref" "$tmp/user" "$tmp/nb" "$tmp/run"
	echo -e "\n  ${DIM}Correction de $exo (essai $E_ESSAIS)...${RESET}"

	# 1. fichiers attendus
	for f in $(ex_expected "$sub"); do
		if [ ! -f "$dir/rendu/$f" ]; then
			missing+=("$f")
			[ -f "$dir/rendu/$exo/$f" ] && wrong+=("$f")
		fi
	done
	if [ ${#missing[@]} -gt 0 ]; then
		{
			echo -e "  Il manque : ${BOLD}${missing[*]}${RESET}"
			echo -e "  Ton dossier de rendu : $(ex_short "$dir/rendu")/"
			[ ${#wrong[@]} -gt 0 ] && echo -e "  ${YELLOW}Ton fichier est dans rendu/$exo/ : ici, il doit etre directement dans rendu/.${RESET}"
			f="$(ls -A "$dir/rendu" | tr '\n' ' ')"
			echo -e "  Contenu actuel de rendu/ : ${f:-(vide)}"
		} > "$tmp/detail"
		ex_fail "Fichier attendu absent" "$tmp/detail"
		rm -rf "$tmp"
		return 1
	fi

	# 2. la reference (solution corrigee si elle existe, sinon celle du depot)
	if [ -f "$mine/solution.c" ]; then
		cp "$mine/solution.c" "$tmp/ref/solution.c"
		cp "$mine"/*.h "$tmp/ref/" 2>/dev/null
	else
		cp "$bank/$exo.c" "$tmp/ref/solution.c"
		cp "$bank"/*.h "$tmp/ref/" 2>/dev/null
	fi
	srcs=("$tmp/ref/solution.c")
	[ -f "$mine/main.c" ] && srcs+=("$mine/main.c")
	if ! cc -w -I "$tmp/ref" -o "$tmp/ref/prog" "${srcs[@]}" 2> "$tmp/ref/cc.txt"; then
		echo -e "  ${RED}Erreur du simulateur : la solution de reference de $exo ne compile pas.${RESET}"
		sed 's/^/    /' "$tmp/ref/cc.txt" | head -10
		E_ESSAIS=$((E_ESSAIS - 1))
		rm -rf "$tmp"
		return 1
	fi

	# 3. compilation de ton rendu, avec les en-tetes du sujet en secours
	cp "$mine"/*.h "$tmp/user/" 2>/dev/null
	for f in $(ex_expected "$sub"); do cp "$dir/rendu/$f" "$tmp/user/"; done
	: > "$tmp/user/cc.txt"
	for f in $(ex_expected "$sub"); do
		[[ "$f" == *.c ]] || continue
		echo "\$> cc -Wall -Wextra -Werror -c $f" >> "$tmp/user/cc.txt"
		(cd "$tmp/user" && cc -Wall -Wextra -Werror -c "$f" -o "${f%.c}.o") >> "$tmp/user/cc.txt" 2>&1 || s=1
		(cd "$tmp/user" && cc -w -fno-builtin -c "$f" -o "../nb/${f%.c}.o") >/dev/null 2>&1
	done
	if [ "$s" = 1 ]; then
		{
			echo -e "  ${BOLD}cc -Wall -Wextra -Werror${RESET} affiche :"
			sed "s#$tmp/user/##g" "$tmp/user/cc.txt" | head -30 | sed 's/^/    /'
		} > "$tmp/detail"
		ex_fail "Ton code ne compile pas" "$tmp/detail"
		rm -rf "$tmp"
		return 1
	fi

	# 4. fonctions interdites (celles que ton code appelle et que le sujet n'autorise pas)
	allowed=" $(ex_allowed "$sub") "
	for s in $(nm -u "$tmp"/nb/*.o 2>/dev/null | awk '{print $NF}' | sed 's/@.*//' | sort -u); do
		[[ "$s" == _* ]] && continue
		[[ "$allowed" == *" $s "* ]] && continue
		cat "$tmp"/user/*.c | grep -qw -- "$s" && forbidden+=("$s")
	done
	if [ ${#forbidden[@]} -gt 0 ]; then
		{
			echo -e "  Tu utilises : ${BOLD}${RED}${forbidden[*]}${RESET}"
			echo -e "  Le sujet autorise seulement : ${BOLD}$(ex_allowed "$sub" | xargs)${RESET}"
			[ -z "$(ex_allowed "$sub" | xargs)" ] && echo "  (aucune fonction : tout doit etre ecrit a la main)"
		} > "$tmp/detail"
		ex_fail "Fonction interdite" "$tmp/detail"
		rm -rf "$tmp"
		return 1
	fi

	# 5. edition des liens (avec le main de test pour un exercice de fonction)
	if [ -f "$mine/main.c" ]; then
		kind="fonction"
		cmdname="test"
		cc -w -c "$mine/main.c" -o "$tmp/main.o" 2>/dev/null
		cc "$tmp"/user/*.o "$tmp/main.o" -o "$tmp/user/prog" 2> "$tmp/user/ld.txt"
	else
		kind="programme"
		cmdname="$exo"
		cc "$tmp"/user/*.o -o "$tmp/user/prog" 2> "$tmp/user/ld.txt"
	fi
	if [ ! -x "$tmp/user/prog" ]; then
		{
			grep -v '^collect2' "$tmp/user/ld.txt" | sed "s#$tmp/##g" | head -10 | sed 's/^/    /'
			if grep -q "multiple definition of \`main'" "$tmp/user/ld.txt"; then
				echo -e "\n  ${YELLOW}C'est un exercice de fonction : rends seulement la fonction, sans main.${RESET}"
			elif grep -q "undefined reference to \`main'" "$tmp/user/ld.txt"; then
				echo -e "\n  ${YELLOW}C'est un programme : il faut un main.${RESET}"
			elif grep -q "undefined reference" "$tmp/user/ld.txt"; then
				echo -e "\n  ${YELLOW}Une fonction est introuvable : verifie son nom et son prototype dans la consigne.${RESET}"
			fi
		} > "$tmp/detail"
		ex_fail "Erreur a l'edition des liens" "$tmp/detail"
		rm -rf "$tmp"
		return 1
	fi

	# 6. les tests : meme arguments pour la reference et pour toi, les sorties doivent etre identiques
	total=$(grep -cv '^#\|^[[:space:]]*$' "$mine/tests.txt")
	n=0; passed=0; failed=0
	: > "$tmp/all"
	while IFS= read -r line; do
		case "$line" in \#*|"") continue ;; esac
		n=$((n + 1))
		if [ "$line" = "-" ]; then args=(); else eval "args=($line)"; fi
		(cd "$tmp/run" && timeout -k 1 "$EXAM_TIMEOUT" ../ref/prog "${args[@]}" > ../exp.txt 2>/dev/null < /dev/null) 2>/dev/null
		rs=$?
		[ $rs -ge 124 ] && continue
		(cd "$tmp/run" && timeout -k 1 "$EXAM_TIMEOUT" ../user/prog "${args[@]}" > ../got.txt 2>/dev/null < /dev/null) 2>/dev/null
		us=$?
		if [ $us -eq 124 ] || [ $us -eq 137 ]; then
			note="Timeout : ton $kind tourne encore apres ${EXAM_TIMEOUT}s (boucle infinie ?)"
		elif [ $us -gt 128 ]; then
			note="Crash : $(ex_signal $us)"
		elif ! cmp -s "$tmp/exp.txt" "$tmp/got.txt"; then
			note="Sortie differente"
		else
			passed=$((passed + 1))
			continue
		fi
		failed=$((failed + 1))
		{
			echo -e "  ${BOLD}Test $n sur $total${RESET} : $note"
			[ "$line" = "-" ] && line=""
			echo -e "    \$> ./$cmdname $line | cat -A"
			echo -e "  ${GREEN}Sortie attendue :${RESET}"
			ex_show "$tmp/exp.txt"
			echo -e "  ${RED}Ta sortie :${RESET}"
			ex_show "$tmp/got.txt"
			echo
		} > "$tmp/one"
		[ -z "$first" ] && cp "$tmp/one" "$tmp/first" && first=1
		cat "$tmp/one" >> "$tmp/all"
	done < "$mine/tests.txt"

	if [ $failed -gt 0 ]; then
		{
			cat "$tmp/first"
			[ "$kind" = fonction ] && echo -e "  ${DIM}./test = le main de test qui appelle ta fonction : $(ex_short "$mine/main.c")${RESET}"
			echo -e "  ${DIM}(cat -A : \$ = fin de ligne, ^I = tabulation)${RESET}"
		} > "$tmp/detail"
		cp "$tmp/all" "$tmp/all_tests"
		ex_fail "$failed test(s) sur $total echoue(nt)" "$tmp/detail"
		{ echo; echo "Tous les tests echoues :"; echo; strip_colors < "$tmp/all_tests"; } >> "$TRACE_FILE"
		rm -rf "$tmp"
		return 1
	fi
	rm -rf "$tmp"
	ex_success "$passed"
}

ex_success() {
	local nb last
	nb=$(ex_nb_levels)
	last=$(ex_levels | tail -1)
	echo
	box "$GREEN" "${BOLD}${GREEN}✔ SUCCES${RESET}  ·  $E_EXO  ·  niveau $E_LEVEL" "" \
		"$([ "$1" -gt 1 ] && echo "Les $1 tests passent" || echo "Le test passe"), en $E_ESSAIS essai(s)."
	E_HISTO="${E_HISTO}ex$E_NUM  niveau $E_LEVEL  $E_EXO : reussi en $E_ESSAIS essai(s)|"
	if [ "$E_MODE" = exam ]; then
		E_SCORE=$(( (E_LEVEL + 1) * 100 / nb ))
		echo -e "  Note : ${BOLD}$E_SCORE/100${RESET}"
		if [ "$E_LEVEL" -ge "$last" ]; then
			ex_finish "Tu as reussi tous les niveaux !"
			return 0
		fi
		E_NUM=$((E_NUM + 1))
		ex_new_exo $((E_LEVEL + 1))
	else
		E_NUM=$((E_NUM + 1))
		ex_new_exo "$E_LEVEL"
	fi
}

# ---------------------------------------------------------------- la console d'examen

ex_status() {
	local lines=() h l
	if [ "$E_MODE" = exam ]; then
		lines+=("Temps restant : ${BOLD}$(ex_fmt "$(ex_left)")${RESET}" "Note actuelle : ${BOLD}$E_SCORE/100${RESET}")
	else
		lines+=("Entrainement, sans chrono (depuis $(ex_fmt $(( $(ex_now) - E_START ))))")
	fi
	lines+=("Exercice en cours : ex$E_NUM, niveau $E_LEVEL, ${CYAN}$E_EXO${RESET} ($E_ESSAIS essai(s))")
	lines+=("Dossier : $(ex_short "$EXAM_WORK/ex$E_NUM")/")
	if [ -n "$E_HISTO" ]; then
		lines+=("" "Deja reussis :")
		IFS='|' read -ra h <<< "$E_HISTO"
		for l in "${h[@]}"; do [ -n "$l" ] && lines+=("  ${GREEN}✔${RESET} $l"); done
	fi
	echo
	box "$CYAN" "${BOLD}Status${RESET}" "" "${lines[@]}"
}

ex_finish() {
	local reason="$1" lines=() h l used
	E_FINI=1
	ex_save
	used=$(( $(ex_now) - E_START ))
	[ "$E_MODE" = exam ] && [ $used -gt "$E_DUREE" ] && used=$E_DUREE
	if [ "$E_MODE" = exam ]; then
		lines+=("$reason" "" "Note : ${BOLD}$E_SCORE/100${RESET}   ${DIM}(temps utilise : $(ex_fmt $used))${RESET}")
	else
		lines+=("$reason" "" "Temps : $(ex_fmt $used)")
	fi
	if [ -n "$E_HISTO" ]; then
		lines+=("")
		IFS='|' read -ra h <<< "$E_HISTO"
		for l in "${h[@]}"; do [ -n "$l" ] && lines+=("${GREEN}✔${RESET} $l"); done
	fi
	[ "$E_SCORE" -lt 100 ] || [ "$E_MODE" != exam ] \
		&& lines+=("${RED}✘${RESET} ex$E_NUM  niveau $E_LEVEL  $E_EXO : $E_ESSAIS essai(s)")
	lines+=("" "${DIM}Tes fichiers et les traces restent dans $(ex_short "$EXAM_WORK")/${RESET}")
	echo
	if [ "$E_MODE" = exam ] && [ "$E_SCORE" -ge 100 ]; then
		box "$GREEN" "${BOLD}${GREEN}EXAMEN TERMINE${RESET}" "" "${lines[@]}"
	elif [ "$E_MODE" = exam ]; then
		box "$MAGENTA" "${BOLD}${MAGENTA}EXAMEN TERMINE${RESET}" "" "${lines[@]}"
	else
		box "$CYAN" "${BOLD}${CYAN}ENTRAINEMENT TERMINE${RESET}" "" "${lines[@]}"
	fi
}

ex_help() {
	echo -e "
  ${BOLD}Console d'examen${RESET} : un vrai terminal (ls, vim, cc...), avec en plus :

  ${BOLD}grademe${RESET}    corrige ton exercice, comme la moulinette (depuis n'importe quel dossier)
  ${BOLD}status${RESET}     temps restant, note, exercice en cours
  ${BOLD}consigne${RESET}   reaffiche la consigne
  ${BOLD}finish${RESET}     termine l'examen et affiche la note
  ${BOLD}exit${RESET}       ferme la console : l'examen est sauvegarde, ${CYAN}raksa exam${RESET} pour revenir

  ${DIM}Ton code : $(ex_short "$EXAM_WORK/ex$E_NUM/rendu")/${RESET}"
}

# Ouvre la console d'examen : un vrai bash, dans le dossier rendu/ de l'exercice, avec les
# commandes grademe, status, consigne et finish (voir console.rc) et le temps dans le prompt.
ex_console() {
	local old_trap
	EX_SHELL_RAN=1
	ex_load
	screen_off 2>/dev/null
	if [ -n "$EXAM_CONSOLE" ]; then
		echo -e "  ${DIM}Tu es deja dans la console d'examen.${RESET}"
		ex_status
		return 0
	fi
	echo -e "  ${GREEN}La console d'examen s'ouvre${RESET}, dans ton dossier rendu/."
	echo -e "  Code ici (vim, cc...), puis tape ${BOLD}grademe${RESET}.  ${DIM}aide : les commandes · exit : fermer${RESET}\n"
	old_trap="$(trap -p INT)"
	trap ':' INT
	EXAM_CONSOLE=1 EXAM_RAKSA="$TESTERS/raksa.sh" EXAM_WORK="$EXAM_WORK" EXAM_STATE="$EXAM_STATE" \
		RAKSA_EXAM_DIR="$EXAM_WORK" bash --rcfile "$EXAM_HOME/console.rc" -i
	eval "${old_trap:-trap - INT}"
	ex_load
	if [ "$E_FINI" != 1 ]; then
		echo -e "\n  ${DIM}Console fermee. L'examen est sauvegarde :${RESET} ${CYAN}raksa exam${RESET} ${DIM}pour revenir.${RESET}"
		[ "$E_MODE" = exam ] && echo -e "  ${DIM}Attention : le chrono continue ($(ex_fmt "$(ex_left)") restantes).${RESET}"
	fi
	return 0
}

# Les commandes de la console (raksa exam grademe, status...) : elles retrouvent toutes
# seules l'examen en cours dans ~/exam/.session.
ex_console_cmd() {
	if ! ex_active; then
		echo -e "  ${YELLOW}Aucun examen en cours.${RESET} Lance-en un avec ${CYAN}raksa exam${RESET}."
		return 1
	fi
	if ex_time_over; then
		echo -e "\n  ${RED}${BOLD}Temps ecoule !${RESET}"
		ex_finish "Les $(ex_fmt "$E_DUREE") sont passees."
		return 1
	fi
	case "$1" in
		grademe) ex_grade ;;
		status) ex_status ;;
		consigne) echo; sed 's/^/    /' "$EXAM_WORK/ex$E_NUM/consigne/consigne.txt"; echo ;;
		aide-console) ex_help ;;
		finish)
			if ask_yes_no "Terminer l'examen pour de bon ?" "n"; then
				ex_finish "Examen arrete avant la fin."
			fi ;;
	esac
}

# ---------------------------------------------------------------- menus et ligne de commande

ex_list() {
	local l e
	echo -e "\n  ${BOLD}Exercices de l'examen $EXAM_RANK${RESET}"
	for l in $(ex_levels); do
		echo -e "\n  ${CYAN}Niveau $l${RESET}"
		ex_exos_of_level "$l" | awk '{printf "%-22s", $0} NR % 3 == 0 {print ""} END {if (NR % 3) print ""}' | sed 's/^/    /'
	done
	echo -e "\n  ${DIM}raksa exam <exercice> pour s'entrainer sur l'un d'eux${RESET}"
}

ex_usage() {
	echo -e "  ${CYAN}raksa exam${RESET}               lance un examen ou rouvre la console de celui en cours"
	echo -e "  ${CYAN}raksa exam <exercice>${RESET}    entrainement sur un exercice (ex : raksa exam ft_split)"
	echo -e "  ${CYAN}raksa exam liste${RESET}         liste des exercices par niveau"
	echo -e "  ${CYAN}raksa exam grademe${RESET}       corrige l'exercice en cours (aussi : status, consigne, finish)"
	echo -e "  ${DIM}L'examen se passe dans $(ex_short "$EXAM_WORK")/ (RAKSA_EXAM_DIR pour changer)${RESET}"
}

exam_cmd() {
	local arg="$1" lvl
	case "$arg" in
		-h|--help|aide) ex_usage; return 0 ;;
	esac
	ex_fetch_bank || return 1
	case "$arg" in
		liste) ex_list; return 0 ;;
		grademe|status|consigne|finish|aide-console) ex_console_cmd "$arg"; return $? ;;
	esac
	if ex_active; then
		if [ -n "$arg" ]; then
			echo -e "\n  ${YELLOW}Un examen est en cours ($E_EXO). Termine-le d'abord : raksa exam, puis finish.${RESET}"
			return 1
		fi
		screen_off 2>/dev/null
		if ex_time_over; then
			echo -e "\n  ${RED}${BOLD}Temps ecoule !${RESET}"
			ex_finish "Les $(ex_fmt "$E_DUREE") sont passees."
			return 0
		fi
		echo -e "\n  ${GREEN}Examen en cours : je reprends ou tu en etais.${RESET}"
		[ "$E_MODE" = exam ] && echo -e "  Temps restant : ${BOLD}$(ex_fmt "$(ex_left)")${RESET}"
		ex_announce
		ex_console
		return 0
	fi
	if [ -n "$arg" ]; then
		if ! lvl="$(ex_level_of "$arg")" || [ ! -f "$EXAM_HOME/exercices/$arg/tests.txt" ]; then
			echo -e "  ${RED}Exercice inconnu : $arg${RESET}"
			ex_list
			return 1
		fi
		ex_start entrainement "$lvl" "$arg" && ex_console
		return 0
	fi
	ex_menu
}

# Le menu : examen, entrainement sur un niveau ou sur un exercice precis
ex_menu() {
	select_menu 0 "Examen $EXAM_RANK" \
		"Lancer un examen              ${DIM}(3h, un exercice au hasard par niveau)${RESET}" \
		"M'entrainer sur un niveau     ${DIM}(sans chrono, exercices au hasard)${RESET}" \
		"M'entrainer sur un exercice precis" \
		"Voir la liste des exercices" "${DIM}Retour${RESET}"
	case "$MENU_RESULT" in
		0) ex_start exam 0 "" && ex_console ;;
		1) ex_choose_level && ex_start entrainement "$EX_LEVEL" "" && ex_console ;;
		2) ex_choose_level && ex_choose_exo "$EX_LEVEL" && ex_start entrainement "$EX_LEVEL" "$EX_EXO" && ex_console ;;
		3) ex_list; pause ;;
	esac
}

ex_choose_level() {
	local levels=() names=() l
	for l in $(ex_levels); do
		levels+=("$l")
		names+=("Niveau $l  ${DIM}($(ex_exos_of_level "$l" | wc -l) exercices)${RESET}")
	done
	select_menu 0 "Quel niveau ?" "${names[@]}" "${DIM}Retour${RESET}"
	[ "$MENU_RESULT" -ge "${#levels[@]}" ] && return 1
	EX_LEVEL="${levels[$MENU_RESULT]}"
}

ex_choose_exo() {
	local list=()
	list=($(ex_exos_of_level "$1"))
	select_menu 0 "Quel exercice ?" "${list[@]}" "${DIM}Retour${RESET}"
	[ "$MENU_RESULT" -ge "${#list[@]}" ] && return 1
	EX_EXO="${list[$MENU_RESULT]}"
}
