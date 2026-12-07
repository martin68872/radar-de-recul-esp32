# Radar de recul – ESP32-S3

Prototype de radar de recul comme sur une voiture : un capteur à ultrasons
mesure en continu la distance d'un obstacle, un afficheur 7 segments
indique cette distance en dizaines de centimètres, et un buzzer bipe de plus
en plus vite à mesure que l'obstacle se rapproche.

IMAGE: montage.jpg

## Ce que fait le projet

### 1. Mesure de la distance
Le capteur HC-SR04 envoie une impulsion ultrason et mesure le temps que met
l'écho à revenir. L'ESP32 convertit ce temps en distance :

distance (cm) = durée de l'écho (µs) × 0,0343 / 2

La mesure est répétée plusieurs fois par seconde pour suivre l'obstacle
en temps réel.

### 2. Affichage de la distance
La distance est affichée sur un afficheur 7 segments, arrondie à la dizaine
de centimètres inférieure :

| Distance mesurée | Chiffre affiché |
|---|---|
| 0 à 9 cm | 0 |
| 10 à 19 cm | 1 |
| 20 à 29 cm | 2 |
| ... | ... |
| 90 cm et plus | 9 |

L'afficheur est piloté par un registre à décalage 74HC595, ce qui permet de
commander les 8 segments avec seulement 3 broches de l'ESP32.

### 3. Alerte sonore
Le buzzer change de rythme selon la distance, comme un vrai radar de recul :

| Distance | Comportement du buzzer |
|---|---|
| Plus de 50 cm | Silence |
| 30 à 50 cm | Bips lents |
| 10 à 30 cm | Bips rapides |
| Moins de 10 cm | Son continu : stop ! |

### 4. Suivi sur le PC
Chaque mesure est aussi envoyée sur le moniteur série (115200 bauds),
ce qui permet de vérifier la précision du capteur.

## Matériel
- Carte Freenove ESP32-S3 WROOM
- Capteur à ultrasons HC-SR04
- Afficheur 7 segments 1 chiffre
- Registre à décalage 74HC595
- Buzzer actif
- Résistances 220 Ω
- Breadboard et câbles

## Câblage
| Composant | Broche ESP32-S3 |
|---|---|
| HC-SR04 Trig | GPIO ? |
| HC-SR04 Echo | GPIO ? |
| 74HC595 DS (data) | GPIO ? |
| 74HC595 ST_CP (latch) | GPIO ? |
| 74HC595 SH_CP (clock) | GPIO ? |
| Buzzer | GPIO ? |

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
- L'afficheur 1 chiffre limite l'affichage à 90 cm et plus.

## Améliorations possibles
- Afficheur 4 chiffres pour la distance exacte au centimètre
- Écran LCD1602 avec une jauge
- Envoi de la distance sur le téléphone en Bluetooth

## Auteur
Martin
