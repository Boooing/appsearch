#!/usr/bin/env bash
# Copie les polices libres des styles dans l'appli, pour qu'elles s'affichent sans internet.
set -euo pipefail
A="$(cd "$(dirname "$0")/.." && pwd)/app/src/main/assets"; W=$(mktemp -d); mkdir -p "$A/fonts"; : > "$A/fonts.css"
while IFS='|' read -r id name weights; do
  npm install --silent --no-save --ignore-scripts --prefix "$W" "@fontsource/$id@5"
  for w in $weights; do f="$id-latin-$w-normal.woff2"
    cp "$W/node_modules/@fontsource/$id/files/$f" "$A/fonts/$f"
    echo "@font-face{font-family:\"$name\";font-weight:$w;src:url(fonts/$f) format(\"woff2\")}" >> "$A/fonts.css"
  done
done <<'L'
limelight|Limelight|400
outfit|Outfit|400 600
bangers|Bangers|400
comic-neue|Comic Neue|700
dela-gothic-one|Dela Gothic One|400
orbitron|Orbitron|700
chakra-petch|Chakra Petch|400 600
cinzel|Cinzel|700
alegreya-sans|Alegreya Sans|500 700
press-start-2p|Press Start 2P|400
vt323|VT323|400
fredoka|Fredoka|400 600
mountains-of-christmas|Mountains of Christmas|700
L
sed -i 's#<link rel="stylesheet" href="https://fonts.googleapis.com[^>]*>#<link rel="stylesheet" href="fonts.css">#' "$A/index.html"
grep -q 'href="fonts.css"' "$A/index.html"; ls "$A/fonts" | wc -l
