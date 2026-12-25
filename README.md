# Lumière

Casse-tête Android : tourne les miroirs et les prismes pour allumer tous les cristaux, en un nombre de coups limité.
48 niveaux en 6 chapitres, chacun avec une seule solution, et 8 styles visuels (objet `THEMES` dans `index.html`).

- `app/src/main/assets/index.html` : le jeu complet, jouable aussi dans un navigateur
- `app/src/main/java` : l'enveloppe Android (WebView, hors ligne, sans permission)
- `tools/gen.c` : générateur de niveaux avec solveur
- `tools/fonts.sh` : ajoute les polices des styles à l'appli pour le mode hors ligne (lancé par la fabrication automatique)
- `tools/verify.js` : contrôle des 48 niveaux (`node tools/verify.js`)

## Obtenir l'APK

Onglet **Actions**, dernier passage de **APK**, puis **Lumiere-apk** en bas de page. En local : ouvrir le dossier dans Android Studio, ou `gradle assembleDebug`.

Chaque APK de test est signé avec une clé temporaire : il faut désinstaller l'ancienne version avant d'installer la nouvelle, ce qui efface la progression.
