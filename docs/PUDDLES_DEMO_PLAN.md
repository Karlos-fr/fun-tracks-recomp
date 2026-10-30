# Démo : flaques avec profondeur

Objectif : prouver le volume sur les routes du jeu, avec les flaques de Driveclub comme référence
visuelle ; aucune hypothèse sur ses techniques internes.

1. Creuser une cuvette commune aux faces d'un morceau de route dans leur copie GPU, sans changer
   les collisions. Son rayon est borné par les bords extérieurs, pas par les diagonales internes.
2. Découper une seconde surface, horizontale, au niveau de l'eau de chaque cuvette. Le fond et
   l'eau ont des positions distinctes ; le bord vient de leur intersection.
3. Montrer le fond texturé, une faible réfraction et une réflexion croissante à incidence rasante.
4. Comparer les mêmes images en modes actuel, volume, cuvettes vides et profondeur.

Validation : creux lisible sans eau, fond visible sous l'eau, contours stables, eau horizontale
sur une pente, profondeur SSR sur l'eau, coût borné, mode désactivé inchangé.

Réalisation : une cuvette par placement admissible, formes, tailles, centres et présence variables
par hachage déterministe. Au plus huit faces de chaussée par morceau, chacune subdivisée en 400
triangles. Les faces originales sont remplacées, l'eau est découpée contre le fond. Les raccords
extérieurs restent secs. Le classement de route de la démo reprend celui de la collision
(`track_geometry_loading.c`) : genres inférieurs à 40, hors terminaisons 5, 6 et 7.

Le fond conserve la texture du circuit. Le matériau d'eau calcule une réfraction peu profonde,
une atténuation et un Fresnel ; le tampon des positions reçoit bien la surface d'eau géométrique.
Les anciens masques de flaques sont désactivés dans la démo. L'algorithme SSR reste identique pour
la comparaison ; aucune correction générale de ses limites n'est incluse ici.

## Lancer et capturer

Après `cmake --build --preset windows-x64` :

```powershell
python tools/puddle_demo.py --game D:/VibeCoding/FT/Install --video --modes before volume --output build/puddle_demo/video
python tools/puddle_video.py --before build/puddle_demo/video/before/shots --after build/puddle_demo/video/volume/shots --output build/puddle_demo/comparatif.mp4
```

Adapter `--game` au dossier installé. Le script fige une copie de l'exécutable, rejoue le même
parcours et restaure sauvegardes et fichier INI, y compris en cas d'échec. Sans `--video`, il prend
cinq images. `--modes empty depth` montre les cuvettes vides et la profondeur en fausses couleurs.
`--fill 0.0` à `--fill 1.0` règle le remplissage ; la valeur par défaut est 0,90.

Pour utiliser le rendu dans une partie normale : variable `FT_RENDER_PUDDLE_DEMO=volume` avant
le lancement, puis éclairage dynamique et reflets complets dans les options. `empty` et `depth`
sont les modes de contrôle ; variable absente, vide ou `before` : rendu habituel. Le remplissage
peut aussi être fixé par `FT_RENDER_PUDDLE_FILL`. Aucun réglage de démo n'est enregistré dans l'INI.

## Limites

Pentes inférieures à 6 %, objets sans tangage ni roulis, cuvettes contenues dans un morceau de
chaussée. Les objets réutilisant un maillage ont chacun leur copie en démo ; le budget CPU/GPU
est donc supérieur au rendu habituel. Le fond transmis est une approximation locale du matériau
de la chaussée, pas une passe de transparence générale. Pas de ruissellement ni d'interaction
pneus/eau ; SSR limité au champ visible. La caméra de course haute atténue fortement les indices
de profondeur : un recadrage et les vues vides/profondeur servent à vérifier la géométrie.

Ce prototype démontre la construction et les contours ; il ne reproduit pas le rendu complet de
Driveclub. Une intégration finale demanderait un placement contrôlé par circuit et un travail
distinct sur les reflets et les matériaux.

## Vérification du 30 octobre 2026

- Versions Windows 32 et 64 bits compilées ; exécution de la démo sur les deux architectures.
- Mode désactivé : cinq captures et leurs horloges identiques octet pour octet à l'exécutable
  antérieur 32 bits. Les collisions et les données du jeu ne sont pas modifiées.
- Comparatif : 280 captures par variante, horloges strictement identiques. Vidéo livrée dans
  `build/puddle_demo/comparatif_flaques.mp4` : 19,8 secondes, course puis zoom identique des deux côtés.
- Vues de contrôle : `build/puddle_demo/diagnostic/empty/shots` et `depth/shots`.
- Contrôles de noms, documentation des routines et espaces du diff effectués. Les morceaux de
  shader restent sous la limite de 4 095 caractères.

Les durées des captures incluent leur écriture et ne constituent pas une mesure GPU : l'optimisation
et les mesures Android restent hors de cette démonstration.
