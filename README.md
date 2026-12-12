# pipex

Programme en C qui reproduit le pipe du shell : `./pipex infile "cmd1" "cmd2" outfile` fait la même chose que `< infile cmd1 | cmd2 > outfile` (projet de l'école 42).
Le bonus enchaîne plus de deux commandes et gère le `here_doc` (`<<` et `>>`).

![Partie obligatoire comparée à bash](assets/obligatoire.gif)

*Même commande avec pipex puis avec bash : même résultat, même message d'erreur, même code de retour.*

## Sommaire

- [Fonctionnalités](#fonctionnalités)
- [Installation](#installation)
- [Utilisation](#utilisation)
- [Démonstration du bonus](#démonstration-du-bonus)
- [Fonctionnement](#fonctionnement)
- [Comparaison avec bash](#comparaison-avec-bash)
- [Choix techniques](#choix-techniques)
- [Défauts connus et leur cause](#défauts-connus-et-leur-cause)
- [Structure du projet](#structure-du-projet)
- [Ressources](#ressources)
- [Auteur](#auteur)

## Fonctionnalités

Partie obligatoire :

- Deux commandes reliées par un pipe, l'entrée lue dans un fichier, la sortie écrite dans un autre.
- Les commandes sont cherchées dans le `PATH`, ou lancées directement si on donne un chemin (`/bin/cat`).
- Les deux commandes tournent en même temps, comme dans le shell : `./pipex in "sleep 2" "sleep 2" out` dure 2 secondes, pas 4.
- Le code de retour est celui de la dernière commande (127 si elle est introuvable).
- Si le fichier d'entrée n'existe pas ou si la première commande est introuvable, la deuxième est quand même lancée, comme dans bash.
- Aucune fuite mémoire et aucun descripteur de fichier laissé ouvert, dans le parent comme dans les enfants (vérifié avec valgrind).

Bonus :

- Plus de deux commandes : `./pipex infile cmd1 cmd2 cmd3 ... outfile` (voir la [limite connue](#nombre-impair-de-commandes-à-partir-de-5) sur le nombre de commandes).
- `here_doc` : `./pipex here_doc LIMITEUR cmd1 cmd2 outfile` lit l'entrée au clavier jusqu'au limiteur et ajoute le résultat à la fin du fichier de sortie, comme `cmd1 << LIMITEUR | cmd2 >> outfile`.

## Installation

Le projet n'a besoin que de `make` et d'un compilateur C. Ma libft et mon get_next_line sont inclus dans le dépôt.

```sh
git clone https://github.com/school-42-mvignes/pipex.git
cd pipex
make          # partie obligatoire
make bonus    # version bonus
```

Les deux cibles produisent un exécutable qui s'appelle `pipex`. Sur une machine Linux où `cc` est un gcc récent, la libft ne compile pas telle quelle (voir [Défauts connus](#compilation-avec-un-gcc-récent)) : utiliser `make CC=clang`.

| Commande | Effet |
|---|---|
| `make` | compile la libft, la partie obligatoire, puis `pipex` |
| `make bonus` | compile la libft, la partie bonus, puis `pipex` |
| `make clean` | supprime les `.o` |
| `make fclean` | supprime les `.o`, les `.a` et l'exécutable |
| `make re` | recompile la partie obligatoire |

## Utilisation

### Partie obligatoire

```sh
$ ./pipex Makefile "grep clean" "wc -l" out
$ cat out
10
$ < Makefile grep clean | wc -l
10
```

Il faut exactement quatre arguments, sinon :

```sh
$ ./pipex Makefile cat out
Usage: ./pipex infile cmd1 cmd2 outfile
```

### Bonus

```sh
$ ./pipex Makefile "cat" "grep make" "sort" "wc -l" out
$ cat out
10
```

```sh
$ ./pipex here_doc FIN "grep pomme" "wc -l" out
here_doc =une pomme
here_doc =une poire
here_doc =encore une pomme
here_doc =FIN
$ cat out
10
2
```

Le `2` s'ajoute après le `10` déjà présent : avec `here_doc`, le fichier de sortie n'est pas vidé.

## Démonstration du bonus

![Quatre commandes puis here_doc](assets/bonus.gif)

*Quatre commandes enchaînées, comparées à bash, puis un `here_doc` dont le résultat s'ajoute à la fin de `out`.*

## Fonctionnement

1. **Lecture des arguments.** Chaque commande est découpée sur les espaces (`ft_split`) et rangée dans une liste chaînée (`t_cmd`). Le fichier d'entrée, le fichier de sortie et l'environnement vont dans une structure `t_pipex`.
2. **Première commande** (`exec_first_cmd`). Le parent crée un pipe puis un processus enfant. L'enfant ouvre le fichier d'entrée, le branche sur son entrée standard avec `dup2`, branche le côté écriture du pipe sur sa sortie standard, et lance la commande avec `execve`.
3. **Commandes du milieu** (bonus, `child_mid_bonus.c`). Pour chacune, un nouveau pipe : l'enfant lit dans le pipe précédent et écrit dans le nouveau.
4. **Dernière commande** (`exec_last_cmd`). L'enfant lit dans le dernier pipe, ouvre le fichier de sortie (vidé, ou en ajout pour `here_doc`) et le branche sur sa sortie standard.
5. **Attente.** Le parent ferme ses copies des pipes, attend tous les enfants avec `wait`, et renvoie le code de retour de la dernière commande, qu'il reconnaît grâce à son PID.

Le parent ferme chaque extrémité de pipe dès qu'il n'en a plus besoin. C'est indispensable : tant qu'un côté écriture reste ouvert quelque part, la commande suivante ne reçoit jamais la fin de fichier et ne se termine pas.

Pour trouver une commande (`find_path`) : si elle contient un `/` et qu'elle est exécutable, elle est utilisée telle quelle. Sinon, la variable `PATH` de l'environnement est découpée sur les `:` et chaque dossier est essayé avec `access`.

Pour `here_doc`, les lignes tapées sont lues avec `get_next_line` et écrites dans un fichier temporaire `.here_doc`, qui sert ensuite de fichier d'entrée.

## Comparaison avec bash

Chaque cas a été lancé avec pipex puis avec la commande bash équivalente, en comparant le fichier de sortie et le code de retour.

| Cas | pipex | bash | Sortie |
|---|---|---|---|
| `cat` \| `wc -l` | 0 | 0 | identique |
| `grep pomme` \| `wc -w` | 0 | 0 | identique |
| `sort` \| `uniq -c` | 0 | 0 | identique |
| chemins absolus `/bin/cat` \| `/usr/bin/wc -c` | 0 | 0 | identique |
| fichier d'entrée absent | 0 | 0 | identique |
| première commande inconnue | 0 | 0 | identique |
| dernière commande inconnue | 127 | 127 | identique |
| dernière commande qui échoue (`grep` sans résultat) | 1 | 1 | identique |
| fichier de sortie sans droit d'écriture | 1 | 1 | |
| bonus : 3, 4 et 8 commandes | 0 | 0 | identique |
| bonus : commande du milieu inconnue | 0 | 0 | identique |
| bonus : 5 Mo qui traversent 4 commandes | 0 | 0 | identique |
| bonus : `here_doc` avec 2 et 3 commandes | 0 | 0 | identique |

Les messages d'erreur ressemblent à ceux de bash sans être identiques : `commandebidon: command not found` au lieu de `bash: line 1: commandebidon: command not found`, et `open infile: No such file or directory` au lieu du nom du fichier.

## Choix techniques

**Une liste chaînée de commandes.** Chaque maillon contient le tableau d'arguments prêt pour `execve`. La partie obligatoire et le bonus utilisent la même structure : pour le bonus, il suffit de parcourir la liste plus loin.

**Des petites fonctions qui vérifient tout.** `create_pipe`, `create_fork`, `redirect_fd`, `open_file_read` et `open_file_write` enveloppent chacune un appel système, testent le retour et affichent l'erreur avec `perror`. Le reste du code n'a plus à s'en occuper.

**Tout libérer avant de quitter un enfant.** Quand une commande est introuvable ou qu'un fichier ne s'ouvre pas, l'enfant libère la liste et la structure avant `exit`. C'est ce qui donne zéro fuite sous valgrind, y compris dans les processus enfants.

**Deux dossiers séparés.** `Mandatory/` et `Bonus/` ont chacun leur Makefile et leurs fichiers. Les fichiers du bonus sont des copies de ceux de la partie obligatoire, avec le suffixe `_bonus` demandé par le sujet, plus `child_mid_bonus.c` et `here_doc_bonus.c`.

## Défauts connus et leur cause

### Nombre impair de commandes à partir de 5

Avec le bonus, 2, 3, 4, 6, 8 ou 10 commandes fonctionnent. Avec 5, 7, 9 ou 11 commandes, la dernière ne se lance pas :

```sh
$ ./pipex Makefile cat cat cat cat "wc -l" out
dup2: Bad file descriptor
```

Cause : le tableau `pipe[2]` est réutilisé pendant toute la chaîne, mais pour plus de trois commandes seul `pipe[0]` est mis à jour (`call_exec_mid_sup3`). `pipe[1]` garde le numéro du tout premier pipe, fermé depuis longtemps. Comme le système redonne toujours le plus petit numéro libre, les pipes suivants reçoivent alternativement les numéros 3 et 4. Une fois sur deux, le côté lecture du dernier pipe porte donc le même numéro que ce vieux `pipe[1]`. Or le dernier enfant commence par `close(pipe[1])` : il ferme sans le savoir le pipe dans lequel il doit lire, et le `dup2` qui suit échoue.

Comment j'en suis arrivé là : j'avais écrit une première version des commandes du milieu qui fonctionnait pour 3 commandes (`call_exec_mid`), puis une autre qui fonctionnait pour plus de 3 (`call_exec_mid_sup3`). Je n'ai pas réussi à écrire une seule fonction qui gère les deux cas, donc j'ai gardé les deux et ajouté un `if` sur le nombre de commandes. C'est ce `if` qui masque le problème : aucune des deux versions ne suit correctement les descripteurs, chacune tombe juste dans son cas, et je n'avais pas testé avec 5 commandes.

Ce que je changerais : ne garder d'une commande à l'autre que le descripteur de lecture du pipe précédent, dans une seule variable, et ne plus jamais refermer un numéro déjà fermé. Les deux fonctions séparées pour « 3 commandes » et « plus de 3 » deviendraient une seule boucle.

### here_doc

| Cas | Ce que fait le programme | Ce qu'il faudrait |
|---|---|---|
| Ctrl-D avant le limiteur | segfault : `get_next_line` renvoie `NULL` et il est comparé sans test | s'arrêter comme si le limiteur avait été tapé |
| limiteur `FIN`, ligne `FINAL` | la saisie s'arrête : seul le début de la ligne est comparé | exiger la ligne exacte |
| fichier d'entrée dont le nom commence par `here_doc` | traité comme un `here_doc` | comparer le nom entier |
| après l'exécution | le fichier `.here_doc` reste dans le dossier (l'appel à `unlink` est en commentaire) | le supprimer, ou utiliser un pipe à la place du fichier |

Les trois premiers viennent de la même chose : j'utilise `ft_strncmp` avec la longueur du mot attendu, ce qui teste « commence par » et pas « est égal à ».

### Découpage des commandes sur les espaces

`./pipex in "awk '{print \$1}'" "wc -l" out` ne fonctionne pas : la commande est coupée sur chaque espace sans tenir compte des guillemets, donc `awk` reçoit `'{print` et `$1}'` comme deux arguments séparés. Il faudrait un découpage qui garde ensemble ce qui est entre guillemets.

### Autres points

- **`strncmp` de la libc.** `search_my_path` appelle `strncmp` au lieu de mon `ft_strncmp`. Ce n'est pas une fonction autorisée par le sujet.
- **Chemin inexistant.** `./pipex in /bin/nexistepas "wc -l" out` affiche `command not found` là où bash affiche `No such file or directory`.
- **Commande vide.** `./pipex in cat "" out` renvoie 127 sans aucun message.
- **`make bonus`.** L'exécutable s'appelle `pipex` comme celui de la partie obligatoire, et il est relinké à chaque appel.
- **Règle des Makefile.** Dans `Mandatory/Makefile`, la règle `%.o` dépend de `../pipex.h`, un fichier qui n'existe plus depuis que le header est dans `Mandatory/`. make se rabat sur sa règle par défaut, donc ça compile, mais modifier `pipex.h` ne recompile pas les `.o`.

### Compilation avec un gcc récent

Dans `libft/Makefile`, la règle de compilation passe `-I libft.h` : `-I` attend un dossier, pas un fichier. clang l'ignore, mais gcc 12 le signale, et avec `-Werror` la compilation s'arrête. Sur macOS, où `cc` est clang, tout compile ; sous Linux avec gcc 12, il faut `make CC=clang`. J'ai corrigé ce point dans [ma libft](https://github.com/school-42-mvignes/libft), pas dans la copie embarquée ici.

## Structure du projet

```
pipex/
├── Makefile                 Makefile principal, appelle ceux des sous-dossiers
├── Mandatory/               partie obligatoire
│   ├── file_main.c            main, lecture des arguments, attente des enfants
│   ├── child.c                premier et dernier enfant
│   ├── create.c               open, pipe, fork, dup2 avec gestion d'erreur
│   ├── path_and_exec.c        recherche dans le PATH et execve
│   ├── utils.c                liste de commandes et libération
│   └── pipex.h
├── Bonus/                   mêmes fichiers avec le suffixe _bonus, plus :
│   ├── child_mid_bonus.c      commandes du milieu
│   └── here_doc_bonus.c       here_doc
├── get_next_line_pipex/     mon get_next_line, pour lire le here_doc
├── libft/                   ma libft
├── pipex_note               mes notes : fonctions autorisées, comportement du heredoc, tests
└── assets/                  GIF de ce README
```

## Ressources

Les sites que j'ai utilisés pour les pages de manuel, listés dans `pipex_note` :

- [learn.microsoft.com](https://learn.microsoft.com/fr-fr/)
- [man-linux-magique.net](https://www.man-linux-magique.net/index.html)
- [manpagesfr.free.fr](http://manpagesfr.free.fr/consulter.html)
- [koor.fr](https://koor.fr/)
- [ibm.com/docs](https://www.ibm.com/docs/fr)
- [die.net](https://www.die.net/)

## Auteur

Matthieu Vignes (`mvignes`), étudiant à l'École 42 Paris.
