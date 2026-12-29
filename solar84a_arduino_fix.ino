#define bt Serial   // HC-05 TXD -> D0, HC-05 RXD -> D1 (upload karte waqt dono taar nikaalein)

// Apni wiring ke hisaab se pins badlein
const int IN1 = 4, IN2 = 5, IN3 = 6, IN4 = 7, PUMP = 8, SPONGE = 9;
const int RELAY_ON = LOW, RELAY_OFF = HIGH;  // active-low relay
unsigned long lastRx = 0;
char moving = 0;

void drive(int a, int b, int c, int d) {
  digitalWrite(IN1, a); digitalWrite(IN2, b);
  digitalWrite(IN3, c); digitalWrite(IN4, d);
}

void stopAll() {
  moving = 0;
  drive(0, 0, 0, 0);
  digitalWrite(PUMP, RELAY_OFF);
  digitalWrite(SPONGE, RELAY_OFF);
}

void setup() {
  stopAll();                               // pehle OFF value, phir OUTPUT (boot par jhatka nahi)
  for (int p = IN1; p <= SPONGE; p++) pinMode(p, OUTPUT);
  stopAll();
  bt.begin(9600);
}

void loop() {
  while (bt.available()) {
    char c = bt.read();
    lastRx = millis();
    if (c == 'F' || c == 'B' || c == 'L' || c == 'R') {
      // Chalte waqt direction nahi badlegi: kharab signal ignore
      if (moving == 0) {
        moving = c;
        if (c == 'F') drive(1, 0, 1, 0);
        else if (c == 'B') drive(0, 1, 0, 1);
        else if (c == 'L') drive(0, 1, 1, 0);
        else drive(1, 0, 0, 1);
      }
    }
    else if (c == 'S' || c == 'H') { moving = 0; drive(0, 0, 0, 0); }  // H = koi button dabaa nahi
    else if (c == 'P') digitalWrite(PUMP, RELAY_ON);
    else if (c == 'p') digitalWrite(PUMP, RELAY_OFF);
    else if (c == 'W') digitalWrite(SPONGE, RELAY_ON);
    else if (c == 'w') digitalWrite(SPONGE, RELAY_OFF);
    else if (c == 'X') stopAll();
  }
  if (millis() - lastRx > 1000) stopAll();   // signal gaya to sab band
}
