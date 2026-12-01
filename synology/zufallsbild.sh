#!/bin/sh
# Zufaellige Bilder aus einem Ordner der Synology holen, auf 480x480 umrechnen und im Takt an den Bilderrahmen schicken.
# Laeuft in einer Endlosschleife. / Picks random pictures from a folder on the Synology, converts them to 480x480 and sends
# them to the picture frame at a fixed interval. Runs in an endless loop.
#
# Aufruf / usage:   sh zufallsbild.sh [Ordner] [Rahmen-IP-oder-Name]
#   sh zufallsbild.sh /volume1/photo/Urlaub 192.168.1.50
# Einstellungen per Umgebungsvariable / settings via environment variables:
#   INTERVAL=15    Sekunden zwischen zwei Bildern / seconds between two pictures
#   (MODE entfaellt: das Skript sendet immer beide Fassungen, Ausschnitt und ganzes Bild; der Rahmen waehlt unter Anzeige > Darstellung)
#   SLOT=00-zufall Name im Rahmen ("00-" sortiert vorn, das neue Bild erscheint sofort) / name in the frame
#   ONCE=1         nur ein Durchlauf, keine Schleife / a single run, no loop
#   REPEAT=1       Wiederholungen erlauben (sonst kommt jedes Bild erst nach allen anderen wieder; Liste: gesehen.txt)
#   MQTT=0         ohne MQTT dauernd arbeiten (Standard: nur auf Anforderung per MQTT, siehe unten und mqtt.txt)
#   DRYRUN=1       nur ein Bild waehlen und anzeigen, nichts senden / only pick and show a picture, send nothing
#
# Dauerbetrieb: DSM > Systemsteuerung > Aufgabenplaner > Erstellen > Ausgeloeste Aufgabe > Benutzerdefiniertes Skript,
# Ereignis "Hochfahren", Benutzer root, Befehl:  sh /volume1/scripts/zufallsbild.sh /volume1/photo 192.168.1.50 >/dev/null 2>&1 &
# Dann die Aufgabe einmal manuell ausfuehren. Beenden: Prozess "zufallsbild.sh" beenden (z. B. pkill -f zufallsbild.sh).
# Permanent operation: DSM > Control Panel > Task Scheduler > Create > Triggered Task > User-defined script, event "Boot-up",
# user root, command as above. Then run the task once manually. Stop: kill the process "zufallsbild.sh" (e.g. pkill -f zufallsbild.sh).
#
# Umrechnen: ImageMagick (convert/magick), sonst ffmpeg, sonst Python mit Pillow. Eines davon muss auf der Synology laufen.
# Converting: ImageMagick (convert/magick), otherwise ffmpeg, otherwise Python with Pillow. One of them must work on the Synology.

FOLDER="${1:-/volume1/photo}"
FRAME="${2:-bilderrahmen.local}"
INTERVAL="${INTERVAL:-15}"
SLOT="${SLOT:-00-zufall}"
QUALITY="${QUALITY:-85}"
SELFILE=""; ORDERFILE=""   # Auswahl und Reihenfolge von der Webseite des Rahmens (MQTT-Betrieb) / selection and order from the frame's web page (MQTT mode)
POSFILE="${POSFILE:-$(dirname "$0")/position.txt}"   # zuletzt gesendetes Bild bei der Reihenfolge "der Reihe nach" / picture sent last for the order "in order"
export LC_NUMERIC=C   # Dezimalpunkt auch bei deutscher Spracheinstellung / decimal point also with a German locale
TMPDIR="${TMPDIR:-/tmp}"
IN="$TMPDIR/frame_in.$$"
OUT="$TMPDIR/frame_out.$$.jpg"
OUT2="$TMPDIR/frame_out2.$$.jpg"
LIST="$TMPDIR/frame_list.$$"
LIST2="$TMPDIR/frame_list2.$$"
SEEN="${SEEN:-$(dirname "$0")/gesehen.txt}"
TXT="$TMPDIR/frame_txt.$$.txt"
ERRF="$TMPDIR/frame_err.$$"
trap 'rm -f "$IN" "$OUT" "$OUT2" "$LIST" "$LIST2" "$TXT" "$ERRF"' EXIT
trap 'exit 0' INT TERM

log() { echo "$(date '+%Y-%m-%d %H:%M:%S') $*"; }

# Umrechner einmal suchen / find the converter once
CONV=""
for c in magick convert /usr/bin/convert /usr/local/bin/convert /opt/bin/convert; do
    if command -v "$c" >/dev/null 2>&1; then CONV="$c"; break; fi
done
# ImageMagick der Synology findet seine Konfiguration (colors.xml) manchmal nicht ("UnableToOpenConfigureFile"): den Ordner
# suchen und per MAGICK_CONFIGURE_PATH angeben. Die Meldung ist nur eine Warnung, das Umrechnen klappt meist trotzdem.
# The Synology's ImageMagick sometimes does not find its configuration (colors.xml) ("UnableToOpenConfigureFile"): look for
# the folder and give it via MAGICK_CONFIGURE_PATH. The message is only a warning, converting mostly works anyway.
if [ -n "$CONV" ] && [ -z "$MAGICK_CONFIGURE_PATH" ]; then
    for d in /usr/share/ImageMagick* /usr/lib/ImageMagick* /usr/local/share/ImageMagick* /opt/share/ImageMagick* /var/packages/*/target/etc/ImageMagick* /var/packages/*/target/share/ImageMagick*; do
        if [ -f "$d/colors.xml" ]; then export MAGICK_CONFIGURE_PATH="$d"; break; fi
        for s in "$d"/config*; do
            if [ -f "$s/colors.xml" ]; then export MAGICK_CONFIGURE_PATH="$s"; break 2; fi
        done
    done
fi
FFM=""
for f in ffmpeg /usr/bin/ffmpeg /var/packages/ffmpeg/target/bin/ffmpeg /var/packages/VideoStation/target/bin/ffmpeg /opt/bin/ffmpeg; do
    if command -v "$f" >/dev/null 2>&1; then FFM="$f"; break; fi
done
PY=""
for p in python3 /usr/bin/python3 /bin/python3 /usr/local/bin/python3 /opt/bin/python3; do
    if command -v "$p" >/dev/null 2>&1 && "$p" -c 'import PIL' >/dev/null 2>&1; then PY="$p"; break; fi
done


# ---- Bildunterschrift: Datum und Ort aus den EXIF-Daten, sonst aus dem Ordnernamen --------------------------------
# ---- Caption: date and place from the EXIF data, otherwise from the folder name -----------------------------------
# Ortsname von nominatim.openstreetmap.org (Internet noetig): gesendet werden nur auf 2 Stellen (rund 1 km) gerundete
# Koordinaten, je Ort einmal, danach aus ortcache.txt neben dem Skript. NOCAPTION=1 schaltet die Unterschrift ab,
# NOPLACE=1 fragt keinen Ortsnamen ab (dann Ordnername).
# Place name from nominatim.openstreetmap.org (internet needed): only coordinates rounded to 2 decimals (about 1 km)
# are sent, once per place, afterwards from ortcache.txt next to the script. NOCAPTION=1 switches the caption off,
# NOPLACE=1 asks for no place name (the folder name is used then).
CACHE="${CACHE:-$(dirname "$0")/ortcache.txt}"
EXIFTOOL=""
for e in exiftool /usr/bin/exiftool /usr/local/bin/exiftool /opt/bin/exiftool; do
    if command -v "$e" >/dev/null 2>&1; then EXIFTOOL="$e"; break; fi
done
IDENT=""
for i in identify /usr/bin/identify /usr/local/bin/identify /opt/bin/identify; do
    if command -v "$i" >/dev/null 2>&1; then IDENT="$i"; break; fi
done

# Ordnerpfad unterhalb von FOLDER als Bildunterschrift: "2016/03 Winterurlaub/Ina" -> "03.2016 - Winterurlaub - Ina".
# Jede Ebene einzeln: "2016" = Jahr, "03 Name" (nach einem Jahr) = Monat und Name, "2016-03-12 Name" / "2016-03 Name" =
# Datum und Name, "2016 Name" = Jahr und Name, sonst nur der Name. Liegt das Bild direkt in FOLDER, zaehlt dessen Ordner
# (und ein Jahres-Ordner davor). Ergebnis: FDATE, FNAMES (mit " - " verbunden), FYEAR
# Folder path below FOLDER as the caption: see the examples above. Every level on its own. If the picture lies directly in
# FOLDER, its folder counts (and a year folder before it). Result: FDATE, FNAMES (joined with " - "), FYEAR
folder_info() {
    DIR=$(dirname "$1")
    ROOT="${FOLDER%/}"
    REL="${DIR#"$ROOT"}"; REL="${REL#/}"
    if [ -z "$REL" ]; then
        REL=$(basename "$ROOT")
        ROOTP=$(basename "$(dirname "$ROOT")")
        if echo "$ROOTP" | grep -Eq '^(19|20)[0-9]{2}$'; then REL="$ROOTP/$REL"; fi
    fi
    FY=""; FM=""; FD=""; FNAMES=""
    OLDIFS="$IFS"
    set -f
    IFS='
'
    for S in $(echo "$REL" | tr '/' '\n'); do
        IFS="$OLDIFS"
        NAME=""
        if echo "$S" | grep -Eq '^(19|20)[0-9]{2}$'; then
            FY="$S"
        elif echo "$S" | grep -Eq '^[0-9]{4}[-._]?[0-9]{2}[-._]?[0-9]{2}([ ._-]|$)'; then
            FY=$(echo "$S" | sed -E 's/^([0-9]{4}).*/\1/')
            FM=$(echo "$S" | sed -E 's/^[0-9]{4}[-._]?([0-9]{2}).*/\1/')
            FD=$(echo "$S" | sed -E 's/^[0-9]{4}[-._]?[0-9]{2}[-._]?([0-9]{2}).*/\1/')
            NAME=$(echo "$S" | sed -E 's/^[0-9]{4}[-._]?[0-9]{2}[-._]?[0-9]{2}[ ._-]*//')
        elif echo "$S" | grep -Eq '^[0-9]{4}[-._][0-9]{1,2}([ ._-]|$)'; then
            FY=$(echo "$S" | sed -E 's/^([0-9]{4}).*/\1/')
            FM=$(echo "$S" | sed -E 's/^[0-9]{4}[-._]([0-9]{1,2}).*/\1/' | awk '{printf "%02d", $1}')
            NAME=$(echo "$S" | sed -E 's/^[0-9]{4}[-._][0-9]{1,2}[ ._-]*//')
        elif echo "$S" | grep -Eq '^[0-9]{1,2}[ ._-]+' && [ -n "$FY" ]; then
            MO=$(echo "$S" | sed -E 's/^([0-9]{1,2}).*/\1/' | awk '{print $1+0}')
            if [ "$MO" -ge 1 ] && [ "$MO" -le 12 ]; then
                FM=$(printf '%02d' "$MO")
                NAME=$(echo "$S" | sed -E 's/^[0-9]{1,2}[ ._-]+//')
            else
                NAME="$S"
            fi
        elif echo "$S" | grep -Eq '^(19|20)[0-9]{2}[ ._-]+'; then
            FY=$(echo "$S" | cut -c1-4)
            NAME=$(echo "$S" | sed -E 's/^[0-9]{4}[ ._-]*//')
        else
            NAME="$S"
        fi
        NAME=$(echo "$NAME" | tr '_' ' ')
        [ -n "$NAME" ] && FNAMES="${FNAMES:+$FNAMES - }$NAME"
        IFS='
'
    done
    IFS="$OLDIFS"
    set +f
    FYEAR="$FY"
    if [ -n "$FD" ] && [ -n "$FM" ] && [ -n "$FY" ]; then FDATE="$FD.$FM.$FY"
    elif [ -n "$FM" ] && [ -n "$FY" ]; then FDATE="$FM.$FY"
    else FDATE="$FY"; fi
}

# Datum aus dem Dateinamen: 20261003_150546 / IMG-20261003-WA01 / 2026-10-03 -> 03.10.2026, 990730-200126 (JJMMTT) ->
# 30.07.1999. Zweistelliges Jahr: passt es zum Jahres-Ordner (FYEAR), gilt dessen Jahr, sonst ab 70 = 19xx, darunter 20xx.
# Date from the file name: see the examples above. Two-digit year: if it fits the year folder (FYEAR) that year applies,
# otherwise 70 and above = 19xx, below = 20xx. Result: NDATE
file_date() {
    NDATE=""
    B=$(basename "$1"); B="${B%.*}"
    G=$(echo "$B" | grep -Eo '(^|[^0-9])(19|20)[0-9]{2}[-._]?(0[1-9]|1[0-2])[-._]?(0[1-9]|[12][0-9]|3[01])([^0-9]|$)' | head -n 1 | sed -E 's/^[^0-9]//; s/[^0-9]$//' | tr -d '._-')
    if [ -n "$G" ]; then
        NDATE=$(echo "$G" | sed -E 's/^([0-9]{4})([0-9]{2})([0-9]{2})$/\3.\2.\1/')
        return
    fi
    if echo "$B" | grep -Eq '^[0-9]{2}(0[1-9]|1[0-2])(0[1-9]|[12][0-9]|3[01])([-_. ]|$)'; then
        YY=$(echo "$B" | cut -c1-2); MM=$(echo "$B" | cut -c3-4); DD=$(echo "$B" | cut -c5-6)
        if [ -n "$FYEAR" ] && [ "$(echo "$FYEAR" | cut -c3-4)" = "$YY" ]; then YYYY="$FYEAR"
        elif [ "$(echo "$YY" | awk '{print $1+0}')" -ge 70 ]; then YYYY="19$YY"
        else YYYY="20$YY"; fi
        NDATE="$DD.$MM.$YYYY"
    fi
}

# Umlaute aufloesen: ae oe ue Ae Oe Ue ss / resolve umlauts
translit() { sed 's/ä/ae/g; s/ö/oe/g; s/ü/ue/g; s/Ä/Ae/g; s/Ö/Oe/g; s/Ü/Ue/g; s/ß/ss/g'; }

# Datum "dd.mm.yyyy" pruefen: Jahr 1900-2100, Monat 1-12, Tag 1-31 (Kameras ohne Uhr schreiben 0000:00:00); sonst leer
# Check a date "dd.mm.yyyy": year 1900-2100, month 1-12, day 1-31 (cameras without a clock write 0000:00:00); otherwise empty
valid_date() {
    echo "$1" | awk -F. 'NF == 3 && $1 + 0 >= 1 && $1 + 0 <= 31 && $2 + 0 >= 1 && $2 + 0 <= 12 && $3 + 0 >= 1900 && $3 + 0 <= 2100 { print $1 "." $2 "." $3 }'
}

# EXIF lesen: setzt EDATE (dd.mm.yyyy), ELAT, ELON (Dezimalgrad, 2 Stellen) oder laesst sie leer. Datum: Aufnahmezeit, sonst
# Digitalisierungszeit (nicht die Aenderungszeit: die ist nach dem Bearbeiten neu). GPS (0, 0) ohne Empfang und Werte
# ausserhalb von 90/180 Grad zaehlen als nicht vorhanden.
# Read EXIF: sets EDATE (dd.mm.yyyy), ELAT, ELON (decimal degrees, 2 decimals) or leaves them empty. Date: time taken,
# otherwise time digitised (not the modification time: it is new after editing). GPS (0, 0) without a fix and values
# beyond 90/180 degrees count as not present.
exif_info() {
    EDATE=""; ELAT=""; ELON=""
    if [ -n "$EXIFTOOL" ]; then
        EDATE=$("$EXIFTOOL" -s3 -d '%d.%m.%Y' -DateTimeOriginal -CreateDate "$1" 2>/dev/null | while IFS= read -r L; do V=$(valid_date "$L"); [ -n "$V" ] && { echo "$V"; break; }; done)
        ELAT=$("$EXIFTOOL" -s3 -n -Composite:GPSLatitude "$1" 2>/dev/null | awk 'NF{printf "%.2f", $1}')
        ELON=$("$EXIFTOOL" -s3 -n -Composite:GPSLongitude "$1" 2>/dev/null | awk 'NF{printf "%.2f", $1}')
    elif [ -n "$IDENT" ]; then
        RAW=$("$IDENT" -format '%[EXIF:DateTimeOriginal]|%[EXIF:DateTimeDigitized]|%[EXIF:GPSLatitude]|%[EXIF:GPSLatitudeRef]|%[EXIF:GPSLongitude]|%[EXIF:GPSLongitudeRef]' "$1[0]" 2>/dev/null | head -n 1)
        for F in 1 2; do
            D=$(echo "$RAW" | awk -F'|' -v f="$F" '{ if (match($f, /^[0-9][0-9][0-9][0-9]:[0-9][0-9]:[0-9][0-9]/)) print substr($f,9,2) "." substr($f,6,2) "." substr($f,1,4) }')
            EDATE=$(valid_date "$D")
            [ -n "$EDATE" ] && break
        done
        ELAT=$(echo "$RAW" | awk -F'|' '{ n=split($3, p, /, */); if (n==3) { split(p[1],a,"/"); split(p[2],b,"/"); split(p[3],c,"/"); if (a[2]+0 && b[2]+0 && c[2]+0) { v=a[1]/a[2]+b[1]/b[2]/60+c[1]/c[2]/3600; if ($4=="S") v=-v; printf "%.2f", v } } }')
        ELON=$(echo "$RAW" | awk -F'|' '{ n=split($5, p, /, */); if (n==3) { split(p[1],a,"/"); split(p[2],b,"/"); split(p[3],c,"/"); if (a[2]+0 && b[2]+0 && c[2]+0) { v=a[1]/a[2]+b[1]/b[2]/60+c[1]/c[2]/3600; if ($6=="W") v=-v; printf "%.2f", v } } }')
    fi
    if [ -n "$ELAT" ] && [ -n "$ELON" ]; then
        OKGPS=$(awk -v la="$ELAT" -v lo="$ELON" 'BEGIN { if (la >= -90 && la <= 90 && lo >= -180 && lo <= 180 && (la > 0.005 || la < -0.005 || lo > 0.005 || lo < -0.005)) print "1" }')
        [ -z "$OKGPS" ] && { ELAT=""; ELON=""; }
    else
        ELAT=""; ELON=""
    fi
}

# Ortsname zu gerundeten Koordinaten (Zwischenspeicher, sonst OpenStreetMap)
# Place name for rounded coordinates (cache, otherwise OpenStreetMap)
place_name() {
    KEY="$1,$2"
    HIT=$(awk -F'\t' -v k="$KEY" '$1==k {print $2; exit}' "$CACHE" 2>/dev/null)
    if [ -n "$HIT" ]; then echo "$HIT"; return; fi
    J=$(curl -s -m 20 -A "Bilderrahmen/1.0" "https://nominatim.openstreetmap.org/reverse?format=jsonv2&zoom=10&accept-language=de&lat=$1&lon=$2")
    NAME=""
    for f in city town village municipality county; do
        NAME=$(echo "$J" | sed -n "s/.*\"$f\":\"\([^\"]*\)\".*/\1/p" | head -n 1)
        [ -n "$NAME" ] && break
    done
    CC=$(echo "$J" | sed -n 's/.*"country_code":"\([^"]*\)".*/\1/p' | head -n 1)
    if [ -n "$NAME" ] && [ -n "$CC" ] && [ "$CC" != "de" ]; then
        CTRY=$(echo "$J" | sed -n 's/.*"country":"\([^"]*\)".*/\1/p' | head -n 1)
        [ -n "$CTRY" ] && NAME="$NAME, $CTRY"
    fi
    sleep 1   # hoechstens eine Abfrage je Sekunde / at most one request per second
    [ -n "$NAME" ] && printf '%s\t%s\n' "$KEY" "$NAME" >> "$CACHE"
    echo "$NAME"
}

# Vergleichstext: ohne Umlaute, klein, nur Buchstaben und Ziffern, Woerter einzeln / comparison text
norm() { echo "$1" | translit | tr 'A-Z' 'a-z' | sed 's/[^a-z0-9]/ /g; s/  */ /g; s/^ //; s/ $//'; }

# Texte, die aus der Unterschrift entfernt werden (Gross-/Kleinschreibung egal), eine Zeile je Text; hier weitere eintragen
# Texts removed from the caption (case does not matter), one line per text; add more here
STREICHEN="kopie von
kopieren von"

strip_phrases() {
    R="$1"
    OLDIFS="$IFS"; IFS='
'
    for PH in $STREICHEN; do
        RE=$(echo "$PH" | awk '{ n = split($0, c, ""); r = ""; for (i = 1; i <= n; i++) { if (c[i] ~ /[a-z]/) r = r "[" toupper(c[i]) c[i] "]"; else r = r c[i] } print r }')
        RE=$(echo "$RE" | sed 's/ /[ ._-]+/g')   # Woerter durch beliebige Leerzeichen/Punkte/Binde-/Unterstriche getrennt / words separated by any separators
        R=$(echo "$R" | sed -E "s/$RE([ ._-]+|\$)//g")
    done
    IFS="$OLDIFS"
    echo "$R" | sed -E 's/^[ ._-]+//; s/[ ._-]+$//'
}

# Datumsangaben im Namen (steckt schon im Datum vorn) entfernen: 03.10.2026, 10.2026, 2026
# Remove date details from a name (already in the date in front): 03.10.2026, 10.2026, 2026
strip_dates() {
    echo "$1" | sed -E 's/(^|[ ._-])(19|20)[0-9]{2}[-._]?(0[1-9]|1[0-2])[-._]?(0[1-9]|[12][0-9]|3[01])([ ._-]|$)/\1\5/g; s/(^|[ ._-])([1-9]|0[1-9]|[12][0-9]|3[01])\.([1-9]|0[1-9]|1[0-2])\.((19|20)?[0-9]{2})([ ._-]|$)/\1\6/g; s/(^|[ ._-])([1-9]|0[1-9]|1[0-2])\.(19|20)[0-9]{2}([ ._-]|$)/\1\4/g; s/(^|[ ._-])(19|20)[0-9]{2}([ ._-]|$)/\1\3/g' | sed -E 's/  +/ /g; s/^[ ._-]+//; s/[ ._-]+$//'
}

# Doppelte Teile (stdin, eine Zeile je Teil) entfernen: gleiche Texte und Teile, die als ganze Woerter schon in einem
# laengeren Teil stehen ("Dublin" in "Dublin Irland"); die Reihenfolge bleibt
# Remove duplicate parts (stdin, one line per part): equal texts and parts that already appear as whole words in a
# longer part; the order stays
unique_parts() {
    while IFS= read -r P; do
        [ -n "$P" ] && printf '%s\t%s\n' "$P" "$(norm "$P")"
    done | awk -F'\t' '
        { o[NR] = $1; n[NR] = " " $2 " "; keep[NR] = ($2 != "") }
        END {
            for (i = 1; i <= NR; i++) for (j = 1; j <= NR; j++) {
                if (i == j || !keep[i] || !keep[j]) continue
                if (n[i] == n[j]) { if (j > i) keep[j] = 0 }
                else if (index(n[j], n[i]) > 0) keep[i] = 0
            }
            for (i = 1; i <= NR; i++) if (keep[i]) print o[i]
        }'
}

# Text der Unterschrift: "Datum - Ordnername(n) - Ort", Umlaute aufgeloest, ohne doppelte Teile; Ergebnis in CAPTION.
# Datum: EXIF, sonst Dateiname, sonst Ordner. Der Ort (GPS, OpenStreetMap) kommt zuletzt.
# Caption text: "date - folder name(s) - place", umlauts resolved, without duplicate parts; result in CAPTION.
# Date: EXIF, otherwise file name, otherwise folder. The place (GPS, OpenStreetMap) comes last.
make_caption() {
    CAPTION=""
    [ -n "$NOCAPTION" ] && return
    folder_info "$1"
    exif_info "$1"
    file_date "$1"
    CDATE="${EDATE:-${NDATE:-$FDATE}}"
    CPLACE=""
    if [ -z "$NOPLACE" ] && [ -n "$ELAT" ] && [ -n "$ELON" ]; then CPLACE=$(place_name "$ELAT" "$ELON"); fi
    PARTS=$( { echo "$FNAMES" | sed 's/ - /\
/g'; echo "$CPLACE"; } | while IFS= read -r P; do
        P=$(strip_phrases "$P")
        [ -n "$CDATE" ] && P=$(strip_dates "$P")
        [ -n "$P" ] && printf '%s\n' "$P"
    done | unique_parts)
    CAPTION="$CDATE"
    OLDIFS="$IFS"; IFS='
'
    for P in $PARTS; do CAPTION="${CAPTION:+$CAPTION - }$P"; done
    IFS="$OLDIFS"
    CAPTION=$(echo "$CAPTION" | translit)
}

# Das Bild $IN nach $2 umrechnen: $1 = fill (Ausschnitt, fuellt 480x480) oder fit (ganzes Bild mit schwarzem Rand). Der Rahmen
# waehlt je nach Einstellung die eine oder die andere Fassung. Rueckgabe 0 = ok.
# Convert the picture $IN to $2: $1 = fill (crop, fills 480x480) or fit (whole picture with black bars). The frame picks one
# or the other depending on its setting. Returns 0 = ok.
convert_to() {
    VMODE="$1"; VOUT="$2"
    rm -f "$VOUT"
    if [ -n "$CONV" ]; then
        if [ "$VMODE" = "fit" ]; then
            "$CONV" "$IN" -auto-orient -resize 480x480 -background black -gravity center -extent 480x480 -strip -interlace None -quality "$QUALITY" "$VOUT" 2>"$ERRF"
        else
            "$CONV" "$IN" -auto-orient -resize 480x480^ -gravity center -extent 480x480 -strip -interlace None -quality "$QUALITY" "$VOUT" 2>"$ERRF"
        fi
    elif [ -n "$FFM" ]; then
        if [ "$VMODE" = "fit" ]; then
            VF="scale=480:480:force_original_aspect_ratio=decrease,pad=480:480:(ow-iw)/2:(oh-ih)/2:black"
        else
            VF="scale=480:480:force_original_aspect_ratio=increase,crop=480:480"
        fi
        "$FFM" -loglevel error -y -i "$IN" -vf "$VF" -q:v 3 -f image2 "$VOUT"
    elif [ -n "$PY" ]; then
        "$PY" - "$IN" "$VOUT" "$VMODE" "$QUALITY" <<'PYEOF'
import sys
from PIL import Image, ImageOps
src, dst, mode, q = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
im = ImageOps.exif_transpose(Image.open(src)).convert('RGB')
if mode == 'fit':
    im.thumbnail((480, 480), Image.LANCZOS)
    bg = Image.new('RGB', (480, 480), (0, 0, 0))
    bg.paste(im, ((480 - im.width) // 2, (480 - im.height) // 2))
    im = bg
else:
    im = ImageOps.fit(im, (480, 480), Image.LANCZOS)
im.save(dst, 'JPEG', quality=q)
PYEOF
    else
        log "Kein Umrechner gefunden (ImageMagick, ffmpeg oder Python mit Pillow) / no converter found"
        return 2
    fi
    if [ ! -s "$VOUT" ]; then
        log "Umrechnen fehlgeschlagen / conversion failed: $(head -c 300 "$ERRF" 2>/dev/null)"
        return 3
    fi
    return 0
}

# Liste der Kandidaten: ohne Auswahl alle Bilder im Fotoordner, sonst die Bilder der gewaehlten Ordner (Webseite des Rahmens,
# Tab Quelle; "R:<Ordner>" mit Unterordnern, "F:<Ordner>" nur der Ordner, "K:<Wort>,<Wort>" Ordnerpfad enthaelt alle Woerter).
# Immer nach Pfad sortiert (Byte-Reihenfolge).
# List of candidates: without a selection all pictures in the photo folder, otherwise the pictures of the chosen folders (the
# frame's web page, tab Quelle; "R:<folder>" with subfolders, "F:<folder>" only the folder, "K:<word>,<word>" folder path
# contains all words). Always sorted by path (byte order).
build_list() {
    SELTXT=""
    [ -n "$SELFILE" ] && SELTXT=$(cat "$SELFILE" 2>/dev/null | tr -d '\r')
    if [ -z "$SELTXT" ] || [ "$SELTXT" = "ALL" ]; then
        find "$FOLDER" -type f \( -iname '*.jpg' -o -iname '*.jpeg' \) -not -path '*/@eaDir/*' -not -path '*/#recycle/*' 2>/dev/null | LC_ALL=C sort -u
        return
    fi
    echo "$SELTXT" | tr '|' '\n' | while IFS= read -r E; do
        [ -z "$E" ] && continue
        KIND="${E%%:*}"
        REL="${E#*:}"
        case "$REL" in *..*) continue ;; esac
        if [ "$KIND" = "K" ]; then
            # Stichwoerter, durch Komma getrennt: Bilder, deren Ordnerpfad (unterhalb des Fotoordners) ALLE Woerter enthaelt, ohne
            # Beachtung der Gross-/Kleinschreibung. Ein Ordner mit dem Wort im Namen zaehlt samt seinen Unterordnern.
            # Keywords, separated by commas: pictures whose folder path (below the photo folder) contains ALL words,
            # case-insensitive. A folder with the word in its name counts together with its subfolders.
            case "$REL" in ''|*\\*) continue ;; esac
            find "$FOLDER" -type f \( -iname '*.jpg' -o -iname '*.jpeg' \) -not -path '*/@eaDir/*' -not -path '*/#recycle/*' 2>/dev/null | awk -v kw="$REL" -v skip="${#FOLDER}" '
                BEGIN { n = split(tolower(kw), w, ","); m = 0; for (i = 1; i <= n; i++) { gsub(/^ +| +$/, "", w[i]); if (w[i] != "") m++ } }
                { if (m == 0) next; d = substr($0, skip + 1); sub(/\/[^\/]*$/, "", d); d = tolower(d); for (i = 1; i <= n; i++) if (w[i] != "" && index(d, w[i]) == 0) next; print }'
            continue
        fi
        D="${FOLDER%/}${REL:+/$REL}"
        [ -d "$D" ] || continue
        DEPTH="-maxdepth 1"
        [ "$KIND" = "R" ] && DEPTH=""
        find "$D" $DEPTH -type f \( -iname '*.jpg' -o -iname '*.jpeg' \) -not -path '*/@eaDir/*' -not -path '*/#recycle/*' 2>/dev/null
    done | LC_ALL=C sort -u
}

# Vorbereiten: Bild waehlen, Unterschrift, beide Fassungen umrechnen. Rueckgabe 0 = bereit, sonst Fehler (die Schleife macht weiter)
# Prepare: pick a picture, caption, convert both versions. Returns 0 = ready, otherwise an error (the loop carries on)
prepare_one() {
    # 1. Ein JPEG aus den gewaehlten Ordnern (ohne Auswahl: aus dem ganzen Fotoordner), ohne Synology-Vorschauen und Papierkorb.
    #    Reihenfolge nach Einstellung der Webseite (Tab Quelle): seq = der Reihe nach, random = zufaellig.
    # 1. One JPEG from the chosen folders (without a selection: from the whole photo folder), without Synology thumbnails and
    #    recycle bin. Order as set on the web page (tab Quelle): seq = in order, random = random.
    build_list > "$LIST"
    COUNT=$(wc -l < "$LIST" | tr -d ' ')
    if [ "$COUNT" -eq 0 ]; then
        log "Keine JPEG-Dateien in der Auswahl / no JPEG files in the selection"
        return 1
    fi
    ORDER=""
    [ -n "$ORDERFILE" ] && ORDER=$(cat "$ORDERFILE" 2>/dev/null | tr -d '\r')
    if [ "$ORDER" = "seq" ]; then
        # Der Reihe nach: das erste Bild hinter dem zuletzt gesendeten (Byte-Reihenfolge), am Ende von vorn / in order: the first
        # picture after the one sent last (byte order), from the start again at the end
        LAST=$(cat "$POSFILE" 2>/dev/null)
        PICK=$(LC_ALL=C awk -v last="$LAST" 'NR == 1 { first = $0 } !f && $0 > last { print; f = 1 } END { if (!f) print first }' "$LIST")
        [ -z "$DRYRUN" ] && echo "$PICK" > "$POSFILE"
    else
        # Zufaellig: kein Bild kommt wieder, bevor alle einmal dran waren: gezeigte Bilder stehen in gesehen.txt, ist die Liste
        # durch, beginnt eine neue Runde. REPEAT=1 schaltet das ab (dann reiner Zufall mit Wiederholungen).
        # Random: no picture comes again before all have had their turn: shown pictures are listed in gesehen.txt; when the list
        # is used up, a new round begins. REPEAT=1 switches this off (pure random, repeats possible).
        CAND="$LIST"
        if [ -z "$REPEAT" ] && [ -s "$SEEN" ]; then
            grep -vxFf "$SEEN" "$LIST" > "$LIST2" 2>/dev/null
            if [ -s "$LIST2" ]; then
                CAND="$LIST2"
            else
                : > "$SEEN"
                log "Alle $COUNT Bilder gezeigt, neue Runde / all $COUNT pictures shown, new round"
            fi
        fi
        CCOUNT=$(wc -l < "$CAND" | tr -d ' ')
        if command -v shuf >/dev/null 2>&1; then
            PICK=$(shuf -n 1 "$CAND")
        else
            N=$(awk -v c="$CCOUNT" -v s="$(date +%s)$$" 'BEGIN{srand(s); print int(rand()*c)+1}')
            PICK=$(sed -n "${N}p" "$CAND")
        fi
        [ -z "$REPEAT" ] && [ -z "$DRYRUN" ] && echo "$PICK" >> "$SEEN"
    fi
    log "Bild / picture: $PICK"
    make_caption "$PICK"
    [ -n "$CAPTION" ] && log "Unterschrift / caption: $CAPTION"
    [ -n "$DRYRUN" ] && return 0

    # 2. Umrechnen: beide Fassungen (Ausschnitt und ganzes Bild) / convert: both versions (crop and whole picture)
    cp "$PICK" "$IN" || return 1
    convert_to fill "$OUT" || return $?
    convert_to fit "$OUT2" || return $?

    # Unterschrift fuer den Versand ablegen (leer = ein Leerzeichen, loescht eine alte) / store the caption for sending (empty = one space, clears an old one)
    printf '%s\n' "${CAPTION:- }" > "$TXT"
    return 0
}

# Die vorbereiteten Dateien (Unterschrift, ganzes Bild, Ausschnitt) in EINER Verbindung an den Rahmen senden, in dieser
# Reihenfolge: der Ausschnitt kommt zuletzt, seine Ankunft loest die Anzeige aus.
# Send the prepared files (caption, whole picture, crop) to the frame in ONE connection, in this order: the crop comes last,
# its arrival triggers the display.
send_prepared() {
    RES=$(curl -s -m 60 -F "file=@$TXT;filename=$SLOT.txt" -F "file=@$OUT2;filename=$SLOT-fit.jpg" -F "file=@$OUT;filename=$SLOT.jpg" "http://$FRAME/upload")
    if [ "$RES" = "OK" ]; then
        log "Gesendet / sent: $(wc -c < "$OUT") + $(wc -c < "$OUT2") Bytes (Ausschnitt + ganzes Bild) an / to $FRAME"
        return 0
    fi
    log "Senden fehlgeschlagen / sending failed (Antwort / reply: $RES)"
    return 4
}

# Ein Durchlauf: vorbereiten und senden / one run: prepare and send
run_once() {
    prepare_one || return $?
    [ -n "$DRYRUN" ] && return 0
    send_prepared
}

if [ -n "$DRYRUN" ] || [ -n "$ONCE" ]; then
    run_once
    exit $?
fi

# ---------------------------------------------------------------------------------------------------------------------
# Ohne MQTT (MQTT=0): Endlosschleife, Fehler (Rahmen aus, Freigabe weg) brechen nicht ab, nach einer Pause kommt der naechste
# Versuch.
# Without MQTT (MQTT=0): endless loop, errors (frame off, share gone) do not stop it, the next attempt follows after a pause.
if [ "$MQTT" = "0" ]; then
    log "Start ohne MQTT: Ordner $FOLDER, Rahmen $FRAME, alle $INTERVAL s"
    while true; do
        run_once
        sleep "$INTERVAL"
    done
fi

# ---------------------------------------------------------------------------------------------------------------------
# MQTT-Betrieb (Standard): Das Skript laeuft dauernd, arbeitet aber nur auf Anforderung.
#   <Basis>/synology/cmd     "start" beginnt die Arbeit, "stop" beendet sie (Rahmen aus)
#   <Basis>/synology/ping    regelmaessig von aussen (z. B. Node-RED alle 30 s); solange er kommt, wird gearbeitet
#   <Basis>/synology/run     "ON"/"OFF" (retained): im Pruefmodus entscheidet es, ob weitergearbeitet wird
#   <Basis>/synology/status  idle | working | check (retained, vom Skript)
#   <Basis>/cmd              Befehle an den Rahmen: "ON <Sekunden>" (Leihzeit) und "OFF"
# Bleibt der Ping laenger als PING_TIMEOUT aus, geht das Skript in den Pruefmodus: Es liest alle CHECK_INTERVAL Sekunden
# das Thema run. ON = weiterarbeiten (und beim naechsten Ping zurueck in den Normalbetrieb), sonst Arbeit beenden und den
# Rahmen ausschalten. Der Rahmen bekommt waehrend der Arbeit alle LEASE_REFRESH Sekunden "ON <LEASE>": faellt das Skript aus,
# schaltet er sich nach LEASE Sekunden von selbst ab.
#
# MQTT mode (default): the script runs all the time but works only on request. Topics above. If the ping stays away longer
# than PING_TIMEOUT the script goes into check mode: every CHECK_INTERVAL seconds it reads the topic run. ON = keep working
# (and back to normal operation at the next ping), otherwise end the work and switch the frame off. While working the frame
# gets "ON <LEASE>" every LEASE_REFRESH seconds: if the script fails the frame switches itself off after LEASE seconds.
MQTT_HOST="${MQTT_HOST:-192.168.1.10}"
MQTT_PORT="${MQTT_PORT:-1883}"
MQTT_BASE="${MQTT_BASE:-bilderrahmen}"
CTL="$MQTT_BASE/synology"
PING_TIMEOUT="${PING_TIMEOUT:-300}"
CHECK_INTERVAL="${CHECK_INTERVAL:-60}"
LEASE="${LEASE:-120}"
LEASE_REFRESH="${LEASE_REFRESH:-60}"
PREFETCH="${PREFETCH:-4}"   # so viele Bilder haelt der Rahmen vorab (gezeigtes + wartende), 1 = kein Vorab / pictures the frame holds in advance (shown + waiting), 1 = no prefetch

    # MQTT-Werkzeug: mosquitto_sub/mosquitto_pub, sonst der kleine Perl-Client mqtt_cli.pl neben diesem Skript (nur Perl-Kernmodule,
    # Perl ist auf der Synology normalerweise vorhanden). Beide haben dieselben Optionen.
    # MQTT tool: mosquitto_sub/mosquitto_pub, otherwise the small Perl client mqtt_cli.pl next to this script (Perl core modules
    # only, Perl is normally present on the Synology). Both have the same options.
SCRIPTDIR=$(cd "$(dirname "$0")" && pwd)
MSUB=""
for c in mosquitto_sub /usr/bin/mosquitto_sub /usr/local/bin/mosquitto_sub /opt/bin/mosquitto_sub /var/packages/Mosquitto/target/bin/mosquitto_sub; do
    if command -v "$c" >/dev/null 2>&1; then MSUB="$c"; break; fi
done
MPUB=""
for c in mosquitto_pub /usr/bin/mosquitto_pub /usr/local/bin/mosquitto_pub /opt/bin/mosquitto_pub /var/packages/Mosquitto/target/bin/mosquitto_pub; do
    if command -v "$c" >/dev/null 2>&1; then MPUB="$c"; break; fi
done
PERL=""
for c in perl /usr/bin/perl /usr/local/bin/perl /opt/bin/perl; do
    if command -v "$c" >/dev/null 2>&1; then PERL="$c"; break; fi
done
MQCLI="$SCRIPTDIR/mqtt_cli.pl"
if [ -n "$MSUB" ] && [ -n "$MPUB" ]; then
    MQ_TOOL="mosquitto"
elif [ -n "$PERL" ] && [ -f "$MQCLI" ]; then
    MQ_TOOL="perl"
else
    log "Kein MQTT-Werkzeug: mosquitto_sub/mosquitto_pub nicht gefunden und Perl bzw. mqtt_cli.pl fehlt neben dem Skript. mqtt_cli.pl kopieren oder MQTT=0 setzen / no MQTT tool: mosquitto_sub/mosquitto_pub not found and Perl or mqtt_cli.pl missing next to the script. Copy mqtt_cli.pl or set MQTT=0"
    exit 3
fi

msub() { if [ "$MQ_TOOL" = "mosquitto" ]; then "$MSUB" "$@"; else "$PERL" "$MQCLI" sub "$@"; fi; }
mpub_raw() { if [ "$MQ_TOOL" = "mosquitto" ]; then "$MPUB" "$@"; else "$PERL" "$MQCLI" pub "$@"; fi; }
mpub() { mpub_raw -h "$MQTT_HOST" -p "$MQTT_PORT" -t "$1" -m "$2" ${3:+-r} >/dev/null 2>&1; }

STATEDIR="$TMPDIR/zufallsbild_mqtt.$$"
mkdir -p "$STATEDIR"
PINGF="$STATEDIR/ping"
CMDF="$STATEDIR/cmd"
LPID=""; LPID2=""
SELFILE="$STATEDIR/select"
ORDERFILE="$STATEDIR/order"
INTFILE="$STATEDIR/interval"
NEXTF="$STATEDIR/next"
QUEUEF="$STATEDIR/queue"
trap 'rm -f "$IN" "$OUT" "$OUT2" "$LIST" "$LIST2" "$TXT" "$ERRF"; [ -n "$LPID" ] && { pkill -P "$LPID" 2>/dev/null; kill "$LPID" 2>/dev/null; }; [ -n "$LPID2" ] && { pkill -P "$LPID2" 2>/dev/null; kill "$LPID2" 2>/dev/null; }; rm -rf "$STATEDIR"' EXIT

# Unterordner eines Ordners (relativ zum Fotoordner) an die Webseite des Rahmens melden: erste Zeile der Ordner, danach je Zeile
# ein Unterordner (ohne @eaDir, #recycle und versteckte), hoechstens etwa 3,4 KB
# Report the subfolders of a folder (relative to the photo folder) to the frame's web page: first line the folder, then one
# subfolder per line (without @eaDir, #recycle and hidden ones), at most about 3.4 KB
browse_reply() {
    BREL="$1"
    case "$BREL" in *..*) BREL="" ;; esac
    BDIR="${FOLDER%/}${BREL:+/$BREL}"
    BLIST=$(ls -1 "$BDIR" 2>/dev/null | while IFS= read -r N; do
        [ -d "$BDIR/$N" ] || continue
        case "$N" in @eaDir|'#recycle'|.*) continue ;; esac
        printf '%s\n' "$N"
    done | head -c 3400)
    mpub "$CTL/browse/reply" "$(printf '%s\n%s' "$BREL" "$BLIST")"
}

# Hoerer 1 (nur frische Meldungen): Ping-Zeit, Befehle und Ordneranfragen; bricht die Verbindung ab, wird sie nach 10 s neu
# aufgebaut. Hoerer 2 (auch gespeicherte Meldungen): Ordnerauswahl und Reihenfolge der Webseite.
# Listener 1 (fresh messages only): ping time, commands and folder requests; if the connection breaks it is re-established
# after 10 s. Listener 2 (also stored messages): folder selection and order from the web page.
listener() {
    while true; do
        msub -h "$MQTT_HOST" -p "$MQTT_PORT" -t "$CTL/cmd" -t "$CTL/ping" -t "$MQTT_BASE/state" -t "$CTL/browse" -t "$CTL/next" -v -R 2>/dev/null | while IFS= read -r LINE; do
            TOPIC="${LINE%% *}"
            case "$LINE" in *" "*) PAYLOAD="${LINE#* }" ;; *) PAYLOAD="" ;; esac
            PAYLOAD=$(printf '%s' "$PAYLOAD" | tr -d '\r')
            case "$TOPIC" in
                "$CTL/ping") date +%s > "$PINGF" ;;
                "$MQTT_BASE/state") [ "$(echo "$PAYLOAD" | tr a-z A-Z)" = "ON" ] && date +%s > "$PINGF" ;;
                "$CTL/cmd") echo "$PAYLOAD" | tr 'A-Z' 'a-z' > "$CMDF.new"; mv "$CMDF.new" "$CMDF" ;;
                "$CTL/browse") browse_reply "$PAYLOAD" ;;
                "$CTL/next") : > "$NEXTF" ;;
            esac
        done
        sleep 10
    done
}

listener_cfg() {
    while true; do
        msub -h "$MQTT_HOST" -p "$MQTT_PORT" -t "$CTL/select" -t "$CTL/order" -t "$CTL/interval" -t "$CTL/queue" -v 2>/dev/null | while IFS= read -r LINE; do
            TOPIC="${LINE%% *}"
            case "$LINE" in *" "*) PAYLOAD="${LINE#* }" ;; *) PAYLOAD="" ;; esac
            PAYLOAD=$(printf '%s' "$PAYLOAD" | tr -d '\r')
            case "$TOPIC" in
                "$CTL/select")
                    # Aendert sich die Auswahl, beginnt die Runde neu (Liste der gezeigten Bilder und Position) / if the selection changes the round starts again
                    OLD=$(cat "$SELFILE" 2>/dev/null)
                    printf '%s\n' "$PAYLOAD" > "$SELFILE"
                    if [ -n "$OLD" ] && [ "$OLD" != "$PAYLOAD" ]; then : > "$SEEN"; rm -f "$POSFILE"; fi
                    ;;
                "$CTL/order") printf '%s\n' "$PAYLOAD" > "$ORDERFILE" ;;
                "$CTL/interval") printf '%s\n' "$PAYLOAD" > "$INTFILE" ;;
                "$CTL/queue") printf '%s\n' "$PAYLOAD" > "$QUEUEF" ;;
            esac
        done
        sleep 10
    done
}

# Thema run lesen (retained): ON oder leer/OFF / read the topic run (retained): ON or empty/OFF
read_run() {
    msub -h "$MQTT_HOST" -p "$MQTT_PORT" -t "$CTL/run" -C 1 -W 5 2>/dev/null | tr 'a-z' 'A-Z' | head -n 1
}

# Verweildauer eines Bildes: von der Webseite des Rahmens (Tab Anzeige, "Wechsel alle ... Sekunden", per MQTT gemeldet), sonst
# INTERVAL. Gueltig sind 3 bis 3600 Sekunden.
# Dwell time of a picture: from the frame's web page (tab Anzeige, "Wechsel alle ... Sekunden", reported via MQTT), otherwise
# INTERVAL. Valid are 3 to 3600 seconds.
cur_interval() {
    IV=$(cat "$INTFILE" 2>/dev/null | tr -d '\r ')
    case "$IV" in
        ''|*[!0-9]*) echo "$INTERVAL" ;;
        *) if [ "$IV" -ge 3 ] && [ "$IV" -le 3600 ]; then echo "$IV"; else echo "$INTERVAL"; fi ;;
    esac
}

STATE="idle"
set_state() {
    STATE="$1"
    mpub "$CTL/status" "$STATE" retain
    log "Zustand / state: $STATE"
}

now() { date +%s; }
frame_on() { mpub "$MQTT_BASE/cmd" "ON $LEASE"; LAST_LEASE=$(now); }
frame_off() { mpub "$MQTT_BASE/cmd" "OFF"; }

log "Start (MQTT $MQTT_HOST:$MQTT_PORT, Basis $MQTT_BASE): Ordner $FOLDER, Rahmen $FRAME, alle $INTERVAL s, Ping-Zeitlimit $PING_TIMEOUT s, Pruefung alle $CHECK_INTERVAL s"
: > "$CMDF"
listener &
LPID=$!
listener_cfg &
LPID2=$!
set_state idle

NEXT_SEND=0
PREP=""
LAST_LEASE=0
LAST_CHECK=0
while true; do
    T=$(now)
    BUSY=""

    # "Naechstes Bild" vom Rahmen (Tipp auf den Bildschirm): sofort das naechste Bild senden, wenn das Skript arbeitet
    # "Next picture" from the frame (tap on the screen): send the next picture right away if the script is working
    if [ -e "$NEXTF" ]; then
        rm -f "$NEXTF"
        [ "$STATE" != "idle" ] && NEXT_SEND=0
    fi

    # Befehle von aussen / commands from outside
    if [ -s "$CMDF" ]; then
        CMD=$(cat "$CMDF"); : > "$CMDF"
        case "$CMD" in
            start*)
                echo "$T" > "$PINGF"
                if [ "$STATE" = "idle" ]; then NEXT_SEND=0; frame_on; fi
                [ "$STATE" != "working" ] && set_state working
                ;;
            stop*)
                [ "$STATE" != "idle" ] && frame_off
                set_state idle
                ;;
        esac
    fi

    if [ "$STATE" != "idle" ]; then
        LASTPING=$(cat "$PINGF" 2>/dev/null); LASTPING="${LASTPING:-0}"

        # Ping da: Normalbetrieb / ping there: normal operation
        if [ $((T - LASTPING)) -le "$PING_TIMEOUT" ]; then
            [ "$STATE" = "check" ] && set_state working
        else
            # Ping weg: Pruefmodus, sofort und dann alle CHECK_INTERVAL Sekunden nachsehen / ping gone: check mode, look right away and then every CHECK_INTERVAL seconds
            if [ "$STATE" = "working" ]; then set_state check; LAST_CHECK=0; fi
            if [ $((T - LAST_CHECK)) -ge "$CHECK_INTERVAL" ]; then
                LAST_CHECK=$T
                RUN=$(read_run)
                if [ "$RUN" = "ON" ]; then
                    log "Pruefung: run=ON, es wird weitergearbeitet / check: run=ON, carrying on"
                else
                    log "Pruefung: run=${RUN:-leer}, Arbeit beendet / check: run=${RUN:-empty}, work ended"
                    frame_off
                    set_state idle
                fi
            fi
        fi
    fi

    if [ "$STATE" != "idle" ]; then
        # Rahmen wach halten / keep the frame awake
        [ $((T - LAST_LEASE)) -ge "$LEASE_REFRESH" ] && frame_on
        # Bilder senden. Mit Vorab-Speicher (der Rahmen meldet ueber <Basis>/synology/queue, wie viele Bilder er haelt): solange
        # er weniger als PREFETCH Bilder haelt, sofort das naechste schicken; die Verweildauer steuert der Rahmen selbst, ein Tipp
        # am Rahmen schaltet ohne Wartezeit um. Meldet der Rahmen nichts (aeltere Firmware), gilt der feste Takt der Verweildauer.
        # Send pictures. With prefetch (the frame reports via <base>/synology/queue how many pictures it holds): as long as it
        # holds fewer than PREFETCH pictures, send the next one at once; the frame controls the dwell time itself, a tap on the
        # frame switches without waiting. If the frame reports nothing (older firmware), the fixed cadence of the dwell time applies.
        QRAW=$(cat "$QUEUEF" 2>/dev/null | tr -d '\r')
        DEPTH="${QRAW%% *}"
        case "$DEPTH" in
            ''|*[!0-9]*) DEPTH="" ;;
        esac
        if [ -n "$DEPTH" ]; then
            # Das naechste Bild schon vorbereiten (Auswahl, Unterschrift, Umrechnen), solange der Rahmen noch genug hat: beim
            # Nachliefern bleibt dann nur der Versand. / Prepare the next picture in advance (selection, caption, converting)
            # while the frame still has enough: when refilling, only the sending is left.
            if [ -z "$PREP" ] && prepare_one; then PREP=1; BUSY=1; fi
            if [ "$DEPTH" -lt "$PREFETCH" ] && [ -n "$PREP" ]; then
                if send_prepared; then PREP=""; else log "Versand wird wiederholt / the sending is retried"; sleep 2; fi
                PREP=""
                BUSY=1
                # Gleich das naechste vorbereiten, waehrend der Rahmen seine neue Anzahl meldet / prepare the next one right away
                # while the frame reports its new count
                if prepare_one; then PREP=1; fi
                # Hat der Rahmen noch nichts gemeldet, kurz warten (hoechstens 4 s; Meldung "<Anzahl> <laufende Nummer>", jede ist
                # neu), damit nicht doppelt gesendet wird / if the frame has reported nothing yet, wait briefly (at most 4 s;
                # message "<count> <running number>", every one is new) so that nothing is sent twice
                W=0
                while [ "$W" -lt 4 ] && [ "$(cat "$QUEUEF" 2>/dev/null | tr -d '\r')" = "$QRAW" ]; do sleep 1; W=$((W + 1)); done
            fi
        elif [ "$T" -ge "$NEXT_SEND" ]; then
            # Takt ab dem Beginn des Durchlaufs, damit die Rechen- und Sendezeit die Verweildauer nicht verlaengert
            # Cadence from the start of the run, so that the conversion and sending time does not lengthen the dwell time
            SEND_T0=$(now)
            run_once
            NEXT_SEND=$(( SEND_T0 + $(cur_interval) ))
        fi
    fi
    [ -n "$BUSY" ] || sleep 1
done
