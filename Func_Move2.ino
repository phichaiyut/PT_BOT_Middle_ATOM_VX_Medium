
int delayT = 500;

void Motor(int spdL, int spdR) {
  motorWrite(spdL, spdL, spdR, spdR);
}
void motorStop(int delayt1) {
  Motor(-5, -5);
  delay(5);
  Motor(0, 0);
  beep(delayt1);
}


