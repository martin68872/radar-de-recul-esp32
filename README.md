# Radar de recul – ESP32-S3

Prototype de radar de recul comme sur une voiture : un capteur à ultrasons
mesure en continu la distance d'un obstacle, un afficheur 7 segments
indique cette distance en dizaines de centimètres, une LED RGB change de
couleur et un buzzer bipe de plus en plus vite quand l'obstacle approche.

IMAGE: montage.jpg

## Ce que fait le projet

### 1. Mesure de la distance
Le capteur HC-SR04 envoie une impulsion ultrason et mesure le temps que met
l'écho à revenir. L'ESP32 convertit ce temps en distance :

distance (cm) = durée de l'écho (µs) × 0,0343 / 2

La mesure est refaite plusieurs fois par seconde. Si aucun écho ne revient
en 30 ms (rien devant le capteur), la distance vaut 0 et elle est traitée
comme « loin ».

### 2. Affichage de la distance
L'afficheur 7 segments n'a qu'un chiffre : il montre donc les dizaines de
centimètres (la partie décimale est coupée).

| Distance mesurée | Chiffre affiché |
|---|---|
| 0 à 9 cm | 0 |
| 10 à 19 cm | 1 |
| 20 à 29 cm | 2 |
| ... | ... |
| 90 cm et plus | 9 |

Chaque segment (A à G) est branché sur sa propre broche de l'ESP32.
Une fonction allume les bons segments pour dessiner chaque chiffre de 0 à 9.

### 3. Alerte visuelle et sonore
| Distance | LED RGB | Buzzer |
|---|---|---|
| Plus de 100 cm (ou rien détecté) | Verte | Silence |
| 10 à 100 cm | Jaune | Bips qui accélèrent quand on approche |
| Moins de 10 cm | Rouge | Bips très rapides |

Entre 10 et 100 cm, la pause entre deux bips est calculée avec map() :
elle passe de 800 ms à 100 cm jusqu'à 80 ms à 10 cm.

### 4. Suivi sur le PC
Chaque mesure est envoyée sur le moniteur série (115200 bauds), ce qui
permet de vérifier la précision du capteur.

## Matériel
- Carte Freenove ESP32-S3 WROOM
- Capteur à ultrasons HC-SR04
- Afficheur 7 segments 1 chiffre (anode commune)
- LED RGB
- Buzzer actif
- Résistances 220 Ω
- Breadboard et câbles

## Câblage
| Composant | Broche ESP32-S3 |
|---|---|
| HC-SR04 Trig | GPIO 13 |
| HC-SR04 Echo | GPIO 14 |
| Buzzer | GPIO 21 |
| LED RGB rouge | GPIO 2 |
| LED RGB verte | GPIO 1 |
| LED RGB bleue | GPIO 42 |
| Segment A | GPIO 4 |
| Segment B | GPIO 5 |
| Segment C | GPIO 6 |
| Segment D | GPIO 7 |
| Segment E | GPIO 8 |
| Segment F | GPIO 9 |
| Segment G | GPIO 10 |

IMAGE: schema_cablage.png

## Installation
1. Installer l'IDE Arduino et le paquet de cartes ESP32 (Espressif).
2. Carte : ESP32S3 Dev Module, USB CDC On Boot : Enabled.
3. Ouvrir src/radar_de_recul/radar_de_recul.ino et téléverser.
4. Ouvrir le moniteur série à 115200 bauds pour voir les mesures.

## Démo
IMAGE: demo.gif

## Limites
- Portée fiable du HC-SR04 : environ 2 cm à 4 m.
- Les surfaces molles ou inclinées renvoient mal les ultrasons.
- L'afficheur 1 chiffre ne donne qu'une précision à 10 cm près.

## Améliorations possibles
- Afficheur 4 chiffres pour la distance au centimètre
- Écran LCD1602 avec une jauge
- Envoi de la distance sur le téléphone en Bluetooth

## Auteur
Martin Massé
