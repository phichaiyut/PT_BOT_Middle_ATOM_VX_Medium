#include <PTBOTAtomVX.h>
#include <EEPROM.h>
#define EEPROM_SIZE 128  // ต้องมากกว่าขนาดข้อมูลที่ใช้
#define NUM_SENSOR 8
#define MAGIC 0xA5A5
int slowspeed = 25, slow_motor_l_f = 15, slow_motor_r_f = 15, slow_motor_l_b = 15, slow_motor_r_b = 15;
int refT,ref;

//                    S0   S1   S2   S3   S4   S5   S6   S7
// int sensor_min[] = { 270, 140, 130, 470, 420, 310, 390, 380 };  // ค่าสีเขียว
// int sensor_max[] = { 950, 730, 760, 960, 970, 910, 960, 950 };  // ค่าสีขาว
int sensor_min[NUM_SENSOR];
int sensor_max[NUM_SENSOR];
float power_factor = 1.0;

int line_value[] = { 0, 0, 0, 0, 0, 0, 0, 0 };
int current_degree = 0;
float previous_error_forward = 0;

//----------ค่าเซอร์โว 1 ด้านหน้า----------//
#define CH_SERVO_FRONT 1   // ช่องที่เสียบเซอร์โว ชุดปล่อยหน้า
int ServoFront_Lock = 5;   // ล็อคลูกบาศก์หน้า S1
int ServoFront_Drop = 100;  // ปล่อยลูกบาศก์หน้า S1

//----------ค่าเซอร์โว 0 ด้านหลัง----------//
#define CH_SERVO_BACK 0   // ช่องที่เสียบเซอร์โว ชุดปล่อยหลัง
int ServoBack_Lock = 0;   // ล็อคลูกบาศก์หลัง S0
int ServoBack_Drop = 100;  // ปล่อยลูกบาศก์หลัง S0

long delayALL = 25;

void setup() {
  Serial.begin(115200);
  initialize();
  config();

  setup_robot();
  // ShowValue_Sensor();  // โชว์ค่าเซ็นเซอร์
}

void loop() {
  // STOP();
  sw();
  setAngleOffset();
  current_degree = 0;
  Box1();  // ออกจากจุดสตาร์ท ไปวางลูกบาศก์ที่ 1
  Box2();  // ไปวางลูกบาศก์ที่ 2
  Box3();  // ไปวางลูกบาศก์ที่ 3
  // Box4();        // ไปวางลูกบาศก์ที่ 4
  // EndMission();  // เสร็จแล้ววิ่งไปจุดจบ
}
