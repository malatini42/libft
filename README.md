# 🧰 libft — ma boîte à outils en C

> Recréer des briques essentielles de la bibliothèque C pour mieux comprendre ce qui se passe derrière les appels du quotidien.

![Illustration du projet libft](./libft.png)

## 🎯 Le défi

Libft est l’un des premiers projets du Common Core de 42. L’objectif est de réimplémenter des fonctions de manipulation de chaînes, de mémoire, de conversions et d’écriture, puis de les regrouper dans une bibliothèque statique réutilisable.

Ce travail apprend à raisonner sur les pointeurs, les tailles, les limites mémoire et les valeurs de retour. Il donne aussi un premier exercice concret de structuration d’un projet C avec un `Makefile` et des tests.

## 🧠 Notions travaillées

- chaînes terminées par `\0`, pointeurs et tableaux;
- allocation et gestion de mémoire;
- fonctions de chaînes et de caractères;
- listes chaînées pour les fonctions bonus;
- compilation d’une bibliothèque `.a`, règles de style et tests de cas limites.

## 🛠️ Compiler et vérifier

Depuis la racine du dépôt :

```sh
make
make test
make norminette
```

`make` construit `libft.a`. Le dépôt contient aussi des fonctions historiques supplémentaires (`ft_strcpy`, `ft_strstr`, `ft_strsplit`); elles ne font pas nécessairement partie de la version actuelle du sujet.

`make test` compile et lance le testeur fourni. Son analyseur de code a été corrigé pour rester compatible avec Clang récent : l’ancienne condition utilisait `||`, ce qui rendait le test des accolades toujours vrai et déclenchait un avertissement traité comme une erreur. Elle utilise maintenant `&&`; le caractère passé à `isspace` est aussi converti en `unsigned char`, comme l’exige la fonction C pour éviter un comportement indéfini avec les octets non ASCII. Les workflows GitHub gardent leurs vérifications de compilation multi-système, de Norminette et de tests sur les PRs vers `master` et les pushes sur `master`.

## 📅 Repère historique

Projet réalisé dans le cursus 42 en **2021–2022**. Le README d’origine indique une validation à **115 %** selon le barème de l’époque. Les sujets et exigences de 42 évoluent : ce résultat décrit cette version historique, pas la conformité au sujet actuel.
