# 🚗 Radar de recul – ESP32-S3

Simule le radar de recul d'une voiture : plus l'obstacle est proche,
plus le buzzer bipe vite et la LED passe du vert au rouge.

IMAGE: montage.jpg

## Matériel
- Carte Freenove ESP32-S3 WROOM
- Capteur ultrason HC-SR04
- Buzzer actif
- LED (ou LED RGB) + résistances 220 Ω
- Breadboard et câbles

## Câblage
| Composant | Broche ESP32-S3 |
|---|---|
| HC-SR04 Trig | GPIO 13 |
| HC-SR04 Echo | GPIO 14 |
| Buzzer | GPIO 21 |
| LED | GPIO 2 |

IMAGE: schema_cablage.png

## Fonctionnement
| Distance | Réaction |
|---|---|
| > 50 cm | Silence, LED verte |
| 20 à 50 cm | Bips lents, LED orange |
| < 20 cm | Bip continu, LED rouge |

## Installation
1. Installer l'IDE Arduino et le paquet ESP32 (Espressif).
2. Carte : ESP32S3 Dev Module, USB CDC On Boot : Enabled.
3. Ouvrir src/radar_de_recul/radar_de_recul.ino et téléverser.
4. Moniteur série à 115200 bauds pour voir les distances.

## Démo
IMAGE: demo.gif

## Compétences mobilisées (BTS SIO)
- Travailler en mode projet
- Mettre à disposition un service (prototype fonctionnel)
- Développer la présence en ligne (publication GitHub)

## Améliorations possibles
- Afficher la distance sur l'écran LCD1602
- Envoyer la distance sur le téléphone en Bluetooth

## Auteur
Martin – BTS SIO
