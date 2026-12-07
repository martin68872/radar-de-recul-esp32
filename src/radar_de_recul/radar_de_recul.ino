// Broches de l'afficheur
#define SEG_A 4
#define SEG_B 5
#define SEG_C 6
#define SEG_D 7
#define SEG_E 8
#define SEG_F 9
#define SEG_G 10

#define capteurE 14
#define capteurS 13
#define buzzerS 21

int rouge = 2;
int vert = 1;
int bleu = 42;
long duree;
float distance;
int dizaines;
int attente;

void afficher0() {
  digitalWrite(SEG_A, LOW);
  digitalWrite(SEG_B, LOW);
  digitalWrite(SEG_C, LOW);
  digitalWrite(SEG_D, LOW);
  digitalWrite(SEG_E, LOW);
  digitalWrite(SEG_F, LOW);
  digitalWrite(SEG_G, HIGH);
}
void afficher1() {
  digitalWrite(SEG_A, HIGH);
  digitalWrite(SEG_B, LOW);
  digitalWrite(SEG_C, LOW);
  digitalWrite(SEG_D, HIGH);
  digitalWrite(SEG_E, HIGH);
  digitalWrite(SEG_F, HIGH);
  digitalWrite(SEG_G, HIGH);
}
void afficher2() {
  digitalWrite(SEG_A, LOW);
  digitalWrite(SEG_B, LOW);
  digitalWrite(SEG_C, HIGH);
  digitalWrite(SEG_D, LOW);
  digitalWrite(SEG_E, LOW);
  digitalWrite(SEG_F, HIGH);
  digitalWrite(SEG_G, LOW);
}
void afficher3() {
  digitalWrite(SEG_A, LOW);
  digitalWrite(SEG_B, LOW);
  digitalWrite(SEG_C, LOW);
  digitalWrite(SEG_D, LOW);
  digitalWrite(SEG_E, HIGH);
  digitalWrite(SEG_F, HIGH);
  digitalWrite(SEG_G, LOW);
}
void afficher4() {
  digitalWrite(SEG_A, HIGH);
  digitalWrite(SEG_B, LOW);
  digitalWrite(SEG_C, LOW);
  digitalWrite(SEG_D, HIGH);
  digitalWrite(SEG_E, HIGH);
  digitalWrite(SEG_F, LOW);
  digitalWrite(SEG_G, LOW);
}
void afficher5() {
  digitalWrite(SEG_A, LOW);
  digitalWrite(SEG_B, HIGH);
  digitalWrite(SEG_C, LOW);
  digitalWrite(SEG_D, LOW);
  digitalWrite(SEG_E, HIGH);
  digitalWrite(SEG_F, LOW);
  digitalWrite(SEG_G, LOW);
}
void afficher6() {
  digitalWrite(SEG_A, LOW);
  digitalWrite(SEG_B, HIGH);
  digitalWrite(SEG_C, LOW);
  digitalWrite(SEG_D, LOW);
  digitalWrite(SEG_E, LOW);
  digitalWrite(SEG_F, LOW);
  digitalWrite(SEG_G, LOW);
}
void afficher7() {
  digitalWrite(SEG_A, LOW);
  digitalWrite(SEG_B, LOW);
  digitalWrite(SEG_C, LOW);
  digitalWrite(SEG_D, HIGH);
  digitalWrite(SEG_E, HIGH);
  digitalWrite(SEG_F, HIGH);
  digitalWrite(SEG_G, HIGH);
}
void afficher8() {
  digitalWrite(SEG_A, LOW);
  digitalWrite(SEG_B, LOW);
  digitalWrite(SEG_C, LOW);
  digitalWrite(SEG_D, LOW);
  digitalWrite(SEG_E, LOW);
  digitalWrite(SEG_F, LOW);
  digitalWrite(SEG_G, LOW);
}
void afficher9() {
  digitalWrite(SEG_A, LOW);
  digitalWrite(SEG_B, LOW);
  digitalWrite(SEG_C, LOW);
  digitalWrite(SEG_D, LOW);
  digitalWrite(SEG_E, HIGH);
  digitalWrite(SEG_F, LOW);
  digitalWrite(SEG_G, LOW);
}
void afficherNB(int x){
  switch (x) {
    case 0:
      afficher0();
      break;
    case 1:
      afficher1();
      break;
    case 2:
      afficher2();
      break;
    case 3:
      afficher3();
      break;
    case 4:
      afficher4();
      break;
    case 5:
      afficher5();
      break;
    case 6:
      afficher6();
      break;
    case 7:
      afficher7();
      break;
    case 8:
      afficher8();
      break;
    case 9:
      afficher9();
      break;
  }
}

void setup() {
  pinMode(SEG_A, OUTPUT);
  pinMode(SEG_B, OUTPUT);
  pinMode(SEG_C, OUTPUT);
  pinMode(SEG_D, OUTPUT);
  pinMode(SEG_E, OUTPUT);
  pinMode(SEG_F, OUTPUT);
  pinMode(SEG_G, OUTPUT);

  pinMode(rouge, OUTPUT);
  pinMode(vert, OUTPUT);
  pinMode(bleu, OUTPUT);

  pinMode(capteurE, INPUT);
  pinMode(capteurS, OUTPUT);
  pinMode(buzzerS, OUTPUT);

  Serial.begin(115200);
}

void loop() {
  // 1. Mesure de la distance
  digitalWrite(capteurS, LOW);
  delayMicroseconds(2);
  digitalWrite(capteurS, HIGH);
  delayMicroseconds(10);
  digitalWrite(capteurS, LOW);
  duree = pulseIn(capteurE, HIGH, 30000);
  distance = duree * 0.0343 / 2;
  Serial.println(distance);
  dizaines = distance / 10;
  if (dizaines > 9) {
    dizaines = 9;
  }
  afficherNB(dizaines);

  // 2. Réaction selon la distance
  if (distance == 0 || distance > 100) {
    // Loin : vert, silence
    digitalWrite(vert, LOW);
    digitalWrite(rouge, HIGH);
    digitalWrite(bleu, HIGH);
    digitalWrite(buzzerS, LOW);
    delay(100);
  }
  else if (distance < 10) {
    // Très proche : rouge, bips rapides
    digitalWrite(vert, HIGH);
    digitalWrite(rouge, LOW);
    digitalWrite(bleu, HIGH);
    digitalWrite(buzzerS, HIGH);
    delay(50);
    digitalWrite(buzzerS, LOW);
    delay(50);
  }
  else {
    // Entre 10 et 100 cm : jaune, bips qui accélèrent
    digitalWrite(vert, LOW);
    digitalWrite(rouge, LOW);
    digitalWrite(bleu, HIGH);
    digitalWrite(buzzerS, HIGH);
    delay(50);
    digitalWrite(buzzerS, LOW);
    // une distance entre 10 et 100 cm devient une pause entre 80 et 800 ms, proportionnellement
    attente = map(distance, 10, 100, 80, 800);
    delay(attente);
  }
}
