
enum Etat {
  CLIGNOTEMENT,
  VARIATION,
  ALLUME_ETEINT
};

const int LED_PIN = 13;
const String STUDENT_NUMBER = "2305204";
Etat currentState = CLIGNOTEMENT;

void setup() {

  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {

  // put your main code here, to run repeatedly:
  switch(currentState) {
    case CLIGNOTEMENT:
      modeClignotement();
      currentState = VARIATION;
      break;
      
    case VARIATION:
      modeVariation();
      currentState = ALLUME_ETEINT;
      break;
      
    case ALLUME_ETEINT:
      modeAllumeEteint();
      currentState = CLIGNOTEMENT;
      break;
  }
}

void modeClignotement() {
  Serial.println("Clignotement - " + STUDENT_NUMBER);
  
  // (avant-dernier chiffre 0 -> 10, Resultat de la formule = 5)
  for(int i = 0; i < 5; i++) 
  {
    digitalWrite(LED_PIN, HIGH);
    delay(250);

    digitalWrite(LED_PIN, LOW);
    delay(250);
  }
}

void modeVariation() {
  Serial.println("Variation - " + STUDENT_NUMBER);
  
  for(int intensite = 0; intensite <= 255; intensite++) {
    analogWrite(LED_PIN, intensite);
    delay(2048 / 255); // 8.0313 ~ 8 ms by step
  }
}

void modeAllumeEteint() {
  Serial.println("Allumé - " + STUDENT_NUMBER);
  
  digitalWrite(LED_PIN, LOW);
  delay(250);

  digitalWrite(LED_PIN, HIGH);
  delay(1000);
  
  digitalWrite(LED_PIN, LOW);
  delay(1000);
}
