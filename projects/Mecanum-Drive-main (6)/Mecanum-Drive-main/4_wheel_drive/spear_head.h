
void SpearOff() {
  digitalWrite(GripPin, LOW);
  digitalWrite(ReleasePin, LOW);
  digitalWrite(ExtendPin, LOW);
  digitalWrite(RetractPin, LOW);
}

void grip() {
  digitalWrite(GripPin, HIGH);
  // wait_ms(30);+
  // digitalWrite(GripPin, LOW);
}

void extend() {
  digitalWrite(ExtendPin, HIGH);
  digitalWrite(RetractPin, LOW);
  // wait_ms(500);
  // digitalWrite(ExtendPin, LOW);
  SpearGripper.write(57);
}

void ungrip() {
  digitalWrite(ReleasePin, HIGH);
  // wait_ms(30);
  // digitalWrite(ReleasePin, LOW);
}

void retract() {
  digitalWrite(RetractPin, HIGH);
  digitalWrite(ExtendPin, LOW);
  // wait_ms(500);
  // digitalWrite(RetractPin, LOW);      
  SpearGripper.write(152);

}


