void setup_init() {
  begin();
  locomotion(0, 0, 'S', 0);
  now = millis();
  dt = 1;

  pinMode(F_pin_L, OUTPUT);
  pinMode(F_pin_H, OUTPUT);
  pinMode(R_pin_L, OUTPUT);
  pinMode(R_pin_H, OUTPUT);

  digitalWrite(F_pin_L, LOW);
  digitalWrite(R_pin_L, LOW);
  digitalWrite(R_pin_H, HIGH);
  digitalWrite(F_pin_H, HIGH);


 //Spearhead Init 
  pinMode(GripPin, OUTPUT);
  pinMode(ReleasePin, OUTPUT);
  pinMode(ExtendPin, OUTPUT);
  pinMode(RetractPin, OUTPUT);

  digitalWrite(GripPin, LOW);
  digitalWrite(ReleasePin, LOW);
  digitalWrite(ExtendPin, LOW);
  digitalWrite(RetractPin, LOW);

  ungrip();
  retract();
  SpearGripper.attach(ServoPin);
  SpearGripper.write(152);

  delay(2000);

  digitalWrite(R_pin_H, LOW);
  digitalWrite(F_pin_H, LOW);


  if (!bno.begin()) {
    /* There was a problem detecting the BNO055 ... check your connections */
    Serial.print("Ooops, no BNO055 detected ... Check your wiring or I2C ADDR!");
  }
  Serial.print(F("BNO status: "));
  Serial.print("wait for BNO to callibirate");

  delay(2000);
  Serial.println("BNO done setting up!");

}


