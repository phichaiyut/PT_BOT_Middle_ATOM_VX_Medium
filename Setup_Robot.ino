void setup_robot() {


  delayT = 600;

  slowspeed = 25;  //ความเร็วช้าเดินชนเส้น

  set_line_value_track(50);  //ค่าที่ไว้จับเส้นได้ตั้งแต่ 0 ถึง 100

  set_line_value(50);  //ค่าที่ไว้จับเส้นได้ตั้งแต่ 0 ถึง 100

  set_slow_motor_f(15, 15);  //ความเร็วเดินหน้าตั้งลำหุ่นยนต์ set_f(2);
  set_slow_motor_b(15, 15);  //ความเร็วถอยหลังตั้งลำหุ่นยนต์ set_b(2);

  EEPROM.begin(128);  // ← ต้องมาก่อน load / save
  loadSensorFromEEPROM();
}




void set_line_value_track(int x) {
  refT = x;
  if (refT < 0) refT = 0;
  else if (refT > 100) refT = 100;
}
void set_line_value(int x) {
  ref = x;
  if (ref < 0) ref = 0;
  else if (ref > 100) ref = 100;
}

void sw() {
  motorStop();
  lcdClear();

  while (1) {

    int num_sensor = 8;
    int sensor_values[num_sensor];

    for (int i = 0; i < num_sensor; i++) {
      sensor_values[i] = adcRead(i);
    }

    // แสดงกราฟบน LCD
    lcdDrawChart(sensor_values, num_sensor);

    // 🔹 แสดงค่าผ่าน Serial
    Serial.print("Sensor: ");
    for (int i = 0; i < num_sensor; i++) {
      Serial.print("S");
      Serial.print(i);
      Serial.print(": ");
      Serial.print(sensor_values[i]);
      Serial.print("  ");
    }
    Serial.println();

    delay(50);  // หน่วงเล็กน้อยกัน Serial ล้น
    if (sw_a_push()) {
      caribatesensor();
    } else if (sw_b_push()) {

      break;
    }
  }

  delay(500);
}

int sw_a_push() {
  if (switchRead(A)) {
    return 1;
  } else {
    return 0;
  }
}

int sw_b_push() {
  if (switchRead(B)) {
    return 1;
  } else {
    return 0;
  }
}

void sw_a() {
  while (!switchRead(A)) {
    delay(100);
  }
  beep(200);
}
void sw_b() {
  while (!switchRead(B)) {
    delay(100);
  }
  beep(200);
}


void loadSensorFromEEPROM() {
  int addr = 0;
  uint16_t magic;

  EEPROM.get(addr, magic);
  addr += sizeof(uint16_t);

  if (magic != MAGIC) {
    Serial.println("EEPROM NOT INITIALIZED");
    return;
  }

  Serial.print("Sensor MIN: ");
  for (int i = 0; i < NUM_SENSOR; i++) {
    EEPROM.get(addr, sensor_min[i]);
    Serial.print(sensor_min[i]);
    Serial.print(" ");
    addr += sizeof(int);
  }
  Serial.println();

  Serial.print("Sensor MAX: ");
  for (int i = 0; i < NUM_SENSOR; i++) {
    EEPROM.get(addr, sensor_max[i]);
    Serial.print(sensor_max[i]);
    Serial.print(" ");
    addr += sizeof(int);
  }
  Serial.println();
}



void saveSensorToEEPROM() {
  int addr = 0;
  EEPROM.put(addr, MAGIC);
  addr += sizeof(uint16_t);

  for (int i = 0; i < NUM_SENSOR; i++) {
    EEPROM.put(addr, sensor_min[i]);
    addr += sizeof(int);
  }
  for (int i = 0; i < NUM_SENSOR; i++) {
    EEPROM.put(addr, sensor_max[i]);
    addr += sizeof(int);
  }
  EEPROM.commit();
}




void caribatesensor() {
  beep(300);
  lcdClear();
  lcdSetTextSize(1);
  lcdPrintText(10, 10, "White VALUE", 0xf800);
  lcdSetTextSize(1);
  lcdPrintText(15, 20, "S0:", 0xffff);
  lcdPrintText(15, 30, "S1:", 0xffff);
  lcdPrintText(15, 40, "S2:", 0xffff);
  lcdPrintText(15, 50, "S3:", 0xffff);
  delay(200);
  sw_a();
  lcdPrintText(35, 20, String(adcRead(0)), 0xffff);
  lcdPrintText(35, 30, String(adcRead(1)), 0xffff);
  lcdPrintText(35, 40, String(adcRead(2)), 0xffff);
  lcdPrintText(35, 50, String(adcRead(3)), 0xffff);
  sensor_max[0] = adcRead(0);
  sensor_max[1] = adcRead(1);
  sensor_max[2] = adcRead(2);
  sensor_max[3] = adcRead(3);

  lcdPrintText(15, 60, "S4:", 0xffff);
  lcdPrintText(15, 70, "S5:", 0xffff);
  lcdPrintText(15, 80, "S6:", 0xffff);
  lcdPrintText(15, 90, "S7:", 0xffff);
  delay(200);
  sw_a();
  lcdPrintText(35, 60, String(adcRead(4)), 0xffff);
  lcdPrintText(35, 70, String(adcRead(5)), 0xffff);
  lcdPrintText(35, 80, String(adcRead(6)), 0xffff);
  lcdPrintText(35, 90, String(adcRead(7)), 0xffff);
  sensor_max[4] = adcRead(4);
  sensor_max[5] = adcRead(5);
  sensor_max[6] = adcRead(6);
  sensor_max[7] = adcRead(7);

  lcdPrintText(80, 10, "Green VALUE", 0xf800);


  lcdPrintText(80, 20, "S0:", 0xffff);
  lcdPrintText(80, 30, "S1:", 0xffff);
  lcdPrintText(80, 40, "S2:", 0xffff);
  lcdPrintText(80, 50, "S3:", 0xffff);
  delay(200);
  sw_a();
  lcdPrintText(105, 20, String(adcRead(0)), 0xffff);
  lcdPrintText(105, 30, String(adcRead(1)), 0xffff);
  lcdPrintText(105, 40, String(adcRead(2)), 0xffff);
  lcdPrintText(105, 50, String(adcRead(3)), 0xffff);
  sensor_min[0] = adcRead(0);
  sensor_min[1] = adcRead(1);
  sensor_min[2] = adcRead(2);
  sensor_min[3] = adcRead(3);

  lcdPrintText(80, 60, "S4:", 0xffff);
  lcdPrintText(80, 70, "S5:", 0xffff);
  lcdPrintText(80, 80, "S6:", 0xffff);
  lcdPrintText(80, 90, "S7:", 0xffff);
  delay(200);
  sw_a();
  lcdPrintText(105, 60, String(adcRead(4)), 0xffff);
  lcdPrintText(105, 70, String(adcRead(5)), 0xffff);
  lcdPrintText(105, 80, String(adcRead(6)), 0xffff);
  lcdPrintText(105, 90, String(adcRead(7)), 0xffff);
  sensor_min[4] = adcRead(4);
  sensor_min[5] = adcRead(5);
  sensor_min[6] = adcRead(6);
  sensor_min[7] = adcRead(7);
  delay(200);
  saveSensorToEEPROM();
  beep(100);
  delay(50);
  beep(100);
  delay(50);
  beep(200);
  sw_a();
  lcdClear();
}
void set_f(int num) {
  previous_error_forward = 0;
  for (int i = 0; i < num; i++) {
    while (1) {
      readLine();
      delay(5);
      if (line_value[0] <= refT && line_value[3] >= refT) {
        Motor(-5, 20);
        current_degree = angleRead(YAW);
      } else if (line_value[0] >= refT && line_value[3] <= refT) {
        Motor(20, -5);
        current_degree = angleRead(YAW);
      } else if (line_value[0] >= refT && line_value[3] >= refT) {
        // Motor(15, 15);
        ff(slowspeed);
      } else {
        Motor(-1, -1);
        current_degree = angleRead(YAW);
        break;
      }
    }
    if (i < num - 1) {
      while (1) {
        bb(15);
        readLine();
        if (line_value[1] >= refT && line_value[2] >= refT) {
          break;
        }
      }
      while (1) {
        bb(15);
        readLine();
        if (line_value[0] >= refT && line_value[3] >= refT) {
          break;
        }
      }
    }
  }
}

void set_b(int num) {
  previous_error_forward = 0;
  for (int i = 0; i < num; i++) {
    while (1) {
      readLine();
      delay(5);
      if (line_value[7] >= refT && line_value[4] <= refT) {
        Motor(-20, 5);
        current_degree = angleRead(YAW);
      } else if (line_value[7] <= refT && line_value[4] >= refT) {
        Motor(5, -20);
        current_degree = angleRead(YAW);
      } else if (line_value[7] >= refT && line_value[4] >= refT) {
        bb(slowspeed);
        // Motor(-15, -15);
      } else {
        Motor(1, 1);
        current_degree = angleRead(YAW);
        break;
      }
    }
    if (i < num - 1) {
      while (1) {
        ff(15);
        readLine();
        if (line_value[6] >= refT && line_value[5] >= refT) {
          break;
        }
      }
      while (1) {
        ff(15);
        readLine();
        if (line_value[7] >= refT && line_value[4] >= refT) {
          break;
        }
      }
    }
  }
}
void TrackSelectF(char select, int time_b, int dim) {

  if (dim > 0) {

    if (select == 'S' || select == 's') {
      set_f(dim);
      motorStop(time_b / 3);

    } else if (select == 'L') {
      set_f(dim);
      BB(slowspeed, time_b);
      spinDegree(-90);

    } else if (select == 'R') {
      set_f(dim);
      BB(slowspeed, time_b);
      spinDegree(90);

    } else if (select == 'l') {
      turnDegreeFront(-90);

    } else if (select == 'r') {
      turnDegreeFront(90);

    } else if (select == 'B') {
      BB(slowspeed, time_b);

    } else if (select == 'D' || select == 'd') {
      set_f(dim + 1);
      DropF();
    }

  } else {  // ⭐ dim == 0

    if (select == 'S' || select == 's') {
      motorStop(time_b / 3);

    } else if (select == 'L') {
      motorStop();
      spinDegree(-90);

    } else if (select == 'R') {
      motorStop();
      spinDegree(90);

    } else if (select == 'l') {
      turnDegreeFront(-90);

    } else if (select == 'r') {
      turnDegreeFront(90);

    } else if (select == 'B') {
      BB(slowspeed, time_b);

    } else if (select == 'D' || select == 'd') {
      DropF();
    }
  }
}

void TrackSelectB(char select, int time_b, int dim) {

  if (dim > 0) {

    if (select == 'S' || select == 's') {
      set_b(dim);
      motorStop(time_b / 3);

    } else if (select == 'L') {
      set_b(dim);
      FF(slowspeed, time_b);
      spinDegree(-90);

    } else if (select == 'R') {
      set_b(dim);
      FF(slowspeed, time_b);
      spinDegree(90);

    } else if (select == 'l') {
      turnDegreeBack(-90);

    } else if (select == 'r') {
      turnDegreeBack(90);

    } else if (select == 'B') {
      FF(slowspeed, time_b);

    } else if (select == 'D' || select == 'd') {
      set_b(dim);
      DropB();
    }

  } else {  // ⭐ dim == 0

    if (select == 'S' || select == 's') {
      motorStop(time_b / 3);

    } else if (select == 'L') {
      motorStop();
      spinDegree(-90);

    } else if (select == 'R') {
      motorStop();
      spinDegree(90);

    } else if (select == 'l') {
      turnDegreeBack(-90);

    } else if (select == 'r') {
      turnDegreeBack(90);

    } else if (select == 'B') {
      FF(slowspeed, time_b);

    } else if (select == 'D' || select == 'd') {
      DropB();
    }
  }
}


void fw(int speed, char select, int time_b) {
  int base_speed = speed;
  int max_speed = 100;

  float kp = 2.8;
  float kd = 10.0;

  previous_error_forward = 0;

  while (1) {
    float yaw = angleRead(YAW);
    float error = current_degree - yaw;
    if (error > 180) error -= 360;
    else if (error < -180) error += 360;
    float derivative = error - previous_error_forward;
    int pd_value = (error * kp) + (derivative * kd);
    pd_value = constrain(pd_value, -max_speed, max_speed);

    int speed_left = base_speed + pd_value;
    int speed_right = base_speed - pd_value;

    speed_left = constrain(speed_left, -max_speed, max_speed);
    speed_right = constrain(speed_right, -max_speed, max_speed);

    motorWrite(speed_left, speed_left, speed_right, speed_right);

    readLine();
    if (line_value[1] <= refT || line_value[2] <= refT) {
      motorStop(200);
      break;
    } else if (line_value[0] <= refT && line_value[3] >= refT) {
      Motor(speed, speed / 2);
      delay(delayT / speed);
      current_degree = angleRead(YAW);


    } else if (line_value[0] >= refT && line_value[3] <= refT) {
      Motor(speed / 2, speed);
      delay(delayT / speed);

      current_degree = angleRead(YAW);
    }
    previous_error_forward = error;
  }


  if (select == 'S' || select == 's') {
    motorStop(time_b);
  } else if (select == 'L') {
    BB(slowspeed, time_b);
    spinDegree(-90);
  } else if (select == 'R') {
    BB(slowspeed, time_b);
    spinDegree(90);
  } else if (select == 'l') {
    turnDegreeBack(-90);
  } else if (select == 'r') {
    turnDegreeBack(90);
  } else if (select == 'B') {
    BB(slowspeed, time_b);
  } else if (select == 'D' || select == 'd') {
    set_f(3);
    DropF();
  }
}

void fw(int speed, float timer, char select, int time_b, int dim) {

  // ===== Parameter =====
  int min_speed = 10;
  int max_speed = speed;

  int ramp_up = 50;
  int ramp_down = 0;  // ⭐ เก็บไว้ตามที่ต้องการ

  float kp = 2.8;
  float kd = 10.0;

  int current_speed = min_speed;
  unsigned long timer_forward = millis();

  float previous_error = 0;
  bool time_up = false;  // ⭐ แยกเฟส

  // ===== Main loop =====
  while (1) {

    unsigned long elapsed_time = millis() - timer_forward;
    unsigned long remaining_time =
      (timer > elapsed_time) ? (timer - elapsed_time) : 0;

    // ===== Ramp speed =====
    if (!time_up) {  // ⭐ เฟสวิ่งปกติ
      if (elapsed_time <= ramp_up) {
        current_speed = min_speed
                        + (float)elapsed_time / ramp_up
                            * (max_speed - min_speed);
      } else if (remaining_time <= ramp_down && ramp_down > 0) {
        current_speed = min_speed
                        + (float)remaining_time / ramp_down
                            * (max_speed - min_speed);

        if (current_speed < min_speed)
          current_speed = min_speed;
      } else {
        current_speed = max_speed;
      }
    } else {                      // ⭐ หมดเวลาแล้ว
      current_speed = slowspeed;  // 🔒 ล็อกความเร็ว
    }

    // ===== PD control =====
    float error = current_degree - angleRead(YAW);
    if (error > 180) error -= 360;
    else if (error < -180) error += 360;

    float derivative = error - previous_error;
    int pd_value = (error * kp) + (derivative * kd);

    if (pd_value > max_speed) pd_value = max_speed;
    else if (pd_value < -max_speed) pd_value = -max_speed;

    int speed_left = current_speed + pd_value;
    int speed_right = current_speed - pd_value;

    motorWrite(speed_left, speed_left,
               speed_right, speed_right);

    readLine();

    // ===== ตรวจเวลา =====
    if (!time_up && elapsed_time >= timer * power_factor) {
      time_up = true;  // ⭐ เข้าสู่เฟส slowspeed
      if (dim < 1) break;
    }

    // ===== ยังไม่หมดเวลา → ห้ามเช็กเส้น =====
    if (!time_up) {
      previous_error = error;
      continue;
    }

    // ===== หมดเวลาแล้ว → เช็กเส้น =====
    if (line_value[1] <= refT || line_value[2] <= refT) {
      motorStop(200);
      break;
    } else if (line_value[0] <= refT && line_value[3] >= refT) {
      Motor(speed, speed / 4);
      delay(delayT / speed);
      current_degree = angleRead(YAW);
    } else if (line_value[0] >= refT && line_value[3] <= refT) {
      Motor(speed / 4, speed);
      delay(delayT / speed);
      current_degree = angleRead(YAW);
    }

    previous_error = error;
  }

  beep(delayALL);
  TrackSelectF(select, time_b, dim);
}






void bw(int speed, int time_b, char select) {
  int base_speed = speed;
  int max_speed = 80;

  float kp = 2.0;
  float kd = 3.0;

  previous_error_forward = 0;
  while (1) {

    float yaw = angleRead(YAW);
    float error = current_degree - yaw;

    if (error > 180) error -= 360;
    else if (error < -180) error += 360;

    float derivative = error - previous_error_forward;
    int pd_value = (error * kp) + (derivative * kd);
    pd_value = constrain(pd_value, -max_speed, max_speed);

    int speed_left = base_speed - pd_value;
    int speed_right = base_speed + pd_value;

    speed_left = constrain(speed_left, -max_speed, max_speed);
    speed_right = constrain(speed_right, -max_speed, max_speed);

    motorWrite(-speed_left, -speed_left, -speed_right, -speed_right);
    readLine();
    if (line_value[6] <= refT || line_value[5] <= refT) {
      motorStop(200);
      break;
    } else if (line_value[7] <= refT && line_value[4] >= refT) {
      Motor(-speed, -speed / 4);
      delay(delayT / speed);
      current_degree = angleRead(YAW);


    } else if (line_value[7] >= refT && line_value[4] <= refT) {
      Motor(-speed / 4, -speed);
      delay(delayT / speed);
      current_degree = angleRead(YAW);
    }
    previous_error_forward = error;
    delay(5);
  }

  if (select == 'S' || select == 's') {
    motorStop(time_b);
  }
  if (select == 'L') {
    FF(slowspeed, time_b);
    spinDegree(-90);
  }
  if (select == 'R') {
    FF(slowspeed, time_b);
    spinDegree(90);
  }
  if (select == 'l') {
    turnDegreeBack(-90);
  }
  if (select == 'r') {
    turnDegreeBack(90);
  }

  if (select == 'd' || select == 'D') {
    set_b(3);
    DropB();
  }
}


void bw(int speed, float timer, char select, int time_b, int dim) {

  // ===== Parameter =====
  int min_speed = 15;
  int max_speed = speed;

  int ramp_up = 50;
  int ramp_down = 0;  // ⭐ เก็บไว้ตามที่ต้องการ

  float kp = 2.8;
  float kd = 10.0;

  int current_speed = min_speed;
  unsigned long timer_backward = millis();

  float previous_error = 0;
  bool time_up = false;  // ⭐ แยกเฟสเวลา

  // ===== Main loop =====
  while (1) {

    unsigned long elapsed_time = millis() - timer_backward;
    unsigned long remaining_time =
      (timer > elapsed_time) ? (timer - elapsed_time) : 0;

    // ===== Ramp / Speed Control =====
    if (!time_up) {  // ⭐ เฟสถอยปกติ
      if (elapsed_time <= ramp_up) {
        current_speed = min_speed
                        + (float)elapsed_time / ramp_up
                            * (max_speed - min_speed);
      } else if (remaining_time <= ramp_down && ramp_down > 0) {
        current_speed = min_speed
                        + (float)remaining_time / ramp_down
                            * (max_speed - min_speed);

        if (current_speed < min_speed)
          current_speed = min_speed;
      } else {
        current_speed = max_speed;
      }
    } else {                      // ⭐ หมดเวลาแล้ว
      current_speed = slowspeed;  // 🔒 ล็อกความเร็ว
    }

    // ===== PD control (ถอย) =====
    float error = current_degree - angleRead(YAW);
    if (error > 180) error -= 360;
    else if (error < -180) error += 360;

    float derivative = error - previous_error;
    int pd_value = (error * kp) + (derivative * kd);

    if (pd_value > max_speed) pd_value = max_speed;
    else if (pd_value < -max_speed) pd_value = -max_speed;

    // ⭐ สลับเครื่องหมายให้ถูกกับการถอย
    int speed_left = current_speed - pd_value;
    int speed_right = current_speed + pd_value;

    motorWrite(-speed_left, -speed_left,
               -speed_right, -speed_right);

    readLine();

    // ===== ตรวจเวลา =====
    if (!time_up && elapsed_time >= timer * power_factor) {
      time_up = true;  // ⭐ เข้าสู่เฟส slowspeed
      if (dim < 1) break;
    }

    // ===== ยังไม่หมดเวลา → ห้ามเช็กเส้น =====
    if (!time_up) {
      previous_error = error;
      continue;
    }

    // ===== หมดเวลาแล้ว → เช็กเส้นด้านหลัง =====
    if (line_value[6] <= refT || line_value[5] <= refT) {
      motorStop(200);
      break;
    } else if (line_value[7] <= refT && line_value[4] >= refT) {
      Motor(-speed, -speed / 4);
      delay(delayT / speed);
      current_degree = angleRead(YAW);
    } else if (line_value[7] >= refT && line_value[4] <= refT) {
      Motor(-speed / 4, -speed);
      delay(delayT / speed);
      current_degree = angleRead(YAW);
    }

    previous_error = error;
  }

  beep(delayALL);
  TrackSelectB(select, time_b, dim);
}



void set_slow_motor_f(int l, int r) {
  slow_motor_l_f = l;
  slow_motor_r_f = r;
}

void set_slow_motor_b(int l, int r) {
  slow_motor_l_b = l;
  slow_motor_r_b = r;
}

void ff(int speed) {
  int base_speed = speed;
  int max_speed = 100;

  float kp = 2.8;
  float kd = 10.0;

  // previous_error_forward = 0;
  float yaw = angleRead(YAW);
  float error = current_degree - yaw;
  if (error > 180) error -= 360;
  else if (error < -180) error += 360;
  float derivative = error - previous_error_forward;
  int pd_value = (error * kp) + (derivative * kd);
  pd_value = constrain(pd_value, -max_speed, max_speed);

  int speed_left = base_speed + pd_value;
  int speed_right = base_speed - pd_value;

  speed_left = constrain(speed_left, -max_speed, max_speed);
  speed_right = constrain(speed_right, -max_speed, max_speed);

  motorWrite(speed_left, speed_left, speed_right, speed_right);

  previous_error_forward = error;
}

void bb(int speed) {
  int base_speed = speed;
  int max_speed = 100;

  float kp = 2.8;
  float kd = 10.0;

  // previous_error_forward = 0;


  float yaw = angleRead(YAW);
  float error = current_degree - yaw;

  if (error > 180) error -= 360;
  else if (error < -180) error += 360;

  float derivative = error - previous_error_forward;
  int pd_value = (error * kp) + (derivative * kd);
  pd_value = constrain(pd_value, -max_speed, max_speed);

  int speed_left = base_speed - pd_value;
  int speed_right = base_speed + pd_value;

  speed_left = constrain(speed_left, -max_speed, max_speed);
  speed_right = constrain(speed_right, -max_speed, max_speed);

  motorWrite(-speed_left, -speed_left, -speed_right, -speed_right);

  previous_error_forward = error;
  delay(5);
}
