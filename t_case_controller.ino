// #include <Arduino.h>
//Authors, Ryan Tavares Sean Evpak
/* START VARIABLE DECLARATIONS & INITIALIZATIONS */

// speeds for motor
int SPEED_FAST = 100;
int SPEED_SLOW = 60;

// pins for control buttons
const int mot_for_pin = 10;
const int mot_rev_pin = 11;

// rotary wire pins
const int pin[] = {2, 3, 4, 5, 6};
int pin_val[] = {0, 0, 0, 0, 0};

// pins from dash buttons
const int dpin1 = 24;
const int dpin2 = 28;
const int dpin3 = 30;

// 4x4 high side
int hi_prev = LOW;
int hi_state = LOW;
int hi_but = LOW;

// 4x4 low side
int lo_prev = LOW;
int lo_state = LOW;
int lo_but = LOW;

// Positional variables
int dpos = 0;
int apos = 0;
bool read_loop = true;
int lc_at_press;
bool keep_override = false;

//tracking/debugging variables
unsigned long loop_count = 0;
int fake_digital_read_hi = LOW;
int fake_digital_read_lo = LOW;

//button press loop time_ and debounce vars
unsigned long time_ = 0;
unsigned long debounce = 200UL;

/* END VARIABLE DECLARATIONS & INITIALIZATIONS */

/* START FUNCTION DEFINITIONS */

int wire_pos (int tw2, int tw3, int tw4, int tw5) {
  if (tw2 == 1 && tw3 == 0 && tw4 == 1 && tw5 == 0){
    return -3;
  }
  if (tw2 == 1 && tw3 == 0 && tw4 == 1 && tw5 == 1){
    return -2;
  }
  if (tw2 == 0 && tw3 == 0 && tw4 == 1 && tw5 == 1){
    return 0;
  }
  if (tw2 == 0 && tw3 == 1 && tw4 == 1 && tw5 == 1){
    return 1;
  }
  if (tw2 == 1 && tw3 == 1 && tw4 == 1 && tw5 == 0){
    return 2;
  }
  if (tw2 == 1 && tw3 == 1 && tw4 == 0 && tw5 == 0){
    return  3;
  }
}

int switch_func(int hi_but, int lo_but) {
  
  // Toggle hi_state when highrange button (hi_but) is pressed
  if (hi_but == HIGH && hi_prev == LOW && millis() - time_ > debounce) {
    if (hi_state == HIGH) {
      hi_state = LOW;
    } else {
      hi_state = HIGH;
    }
    time_ = millis();
    hi_but = digitalRead(dpin2);
  }

  // Toggle lo_state when lowrange button (low_but) is pressed
  if (lo_but == HIGH && lo_prev == LOW && millis() - time_ > debounce){
    if (lo_state == HIGH) {
      lo_state = LOW;
    } else {
      lo_state = HIGH;
    }
    time_ = millis();
    lo_but = digitalRead(dpin3);
  }
  
  hi_prev = hi_but;
  lo_prev = lo_but;

  //if dpos = 2hi & 4lo button press, 4lo & 4hi state = high
  if (lo_state == HIGH && hi_state == LOW){
    hi_state = HIGH;
  }
  
  if (lo_state == LOW && hi_state == LOW){
    return -3;
  }
  
  if (lo_state == LOW && hi_state == HIGH){
    return 0;
  }
  if (lo_state == HIGH && hi_state == HIGH){
    return 3;
  }
}

void motor_ctrl (int dpos, int apos) {
  // motor_val tells us how far (# of states) and which direction (+-)
  int motor_val = 0;
  motor_val = dpos - apos;

  int mot_for_val = 0;
  int mot_rev_val = 0;

  // Set motorspeed for this iteration of the loop
  int motor_speed = SPEED_FAST;
  if (dpos != 3 && (apos < 1)) {
    motor_speed = SPEED_SLOW;
  } else if (motor_val == 1 || motor_val == -1) {
    motor_speed = SPEED_SLOW;
  }


  // Send motor in forward or reverse direction based on motor_val
  if (motor_val == 0) {
    analogWrite(mot_for_pin, 0);
    analogWrite(mot_rev_pin, 0);
  } else if (motor_val > 0) {
    analogWrite(mot_rev_pin, 0);
    analogWrite(mot_for_pin, motor_speed);
  } else if (motor_val < 0) {
    analogWrite(mot_for_pin, 0);
    analogWrite(mot_rev_pin, motor_speed);
  }

}

/* END FUNCTION DEFINITIONS */

void setup() {
  Serial.begin(9600);

  pinMode(pin[0], OUTPUT);
  for (int i = 1; i < 5; i++) {
    pinMode(pin[i], INPUT);
  }
  
  pinMode(dpin1, OUTPUT);
  pinMode(dpin2, INPUT);
  pinMode(dpin3, INPUT);
  pinMode(mot_for_pin, OUTPUT);
  pinMode(mot_rev_pin, OUTPUT);

  digitalWrite(pin[0], HIGH);
  digitalWrite(dpin1, HIGH);
}

void loop() {
  // Set fake digital read values for testing without buttons
  // Simulates a 4x4 button hold from loop 200 to loop 400
  if (loop_count >= 200 && loop_count <= 210) {
    // 2H -> 4H
    fake_digital_read_hi = HIGH;
    fake_digital_read_lo = LOW;
  } else if (loop_count >= 600 && loop_count <= 610) {
    // 4H -> 4L
    fake_digital_read_hi = LOW;
    fake_digital_read_lo = HIGH;
  } else if (loop_count >= 1000 && loop_count <= 1010) {
    // 4L -> 4H
    fake_digital_read_hi = LOW;
    fake_digital_read_lo = HIGH;
  } else if (loop_count >= 1400 && loop_count <= 1410) {
    // 4H -> 2H
    fake_digital_read_hi = HIGH;
    fake_digital_read_lo = LOW;
  } else if (loop_count >= 2000 && loop_count <= 2010) {
     // 2H -> 4L
    fake_digital_read_hi = LOW;
    fake_digital_read_lo = HIGH;
  } else if (loop_count >= 2400 && loop_count <= 2410) {
     // 4L -> 4H
    fake_digital_read_hi = LOW;
    fake_digital_read_lo = HIGH;
  } else if (loop_count >= 2800 && loop_count <= 2810) {
     // 4H -> 2H
    fake_digital_read_hi = HIGH;
    fake_digital_read_lo = LOW;
  } else if (loop_count >= 3200 && loop_count <= 3210) {
     // 2H -> 4L
    fake_digital_read_hi = LOW;
    fake_digital_read_lo = HIGH;
  } else if (loop_count >= 3600 && loop_count <= 3610) {
     // Quick test to make sure invalid input doesnt change dpos
     // 4L -> press Lowrange again...
    fake_digital_read_hi = HIGH;
    fake_digital_read_lo = LOW;
  } else {
    fake_digital_read_hi = LOW;
    fake_digital_read_lo = LOW;
  }

  loop_count++;
  // Read the state of the buttons and the rotary sensor
  
  for (int i = 0; i < 5; i++) {
    pin_val[i] = digitalRead(pin[i]);
  }
  
  apos = wire_pos(pin_val[1], pin_val[2], pin_val[3], pin_val[4]);
  
  // Read the state of the dash buttons

  // Override button states if buttons have been held for more than 20 loops to prevent runaway motor
  if (((loop_count - lc_at_press) > 20) && keep_override == true) {
    hi_but = 0;
    lo_but = 0;
    keep_override = true;
  } else {
    hi_but = fake_digital_read_hi;
    lo_but = fake_digital_read_lo;
  }

  // If either button is pressed and we're ready to track time, start tracking time
  if ( (hi_but == HIGH || lo_but == HIGH) && read_loop == true ) {
    // Track start time
    lc_at_press = loop_count;
    // Stop reading start time for futher iterations while buttons are held
    read_loop = false;
  }

  // Stop override if buttons are released
  if (fake_digital_read_hi == 0 && fake_digital_read_hi  == 0) {
    keep_override = false;
    lc_at_press = 0;
    read_loop = true;
  }

  // Dpos should be determined by button states, 
  // but if buttons have been held for more than 20 loops, 
  //override button states to prevent runaway motor
  dpos = switch_func(hi_but, lo_but);

  motor_ctrl(dpos, apos);

  Serial.print("loop: ");
  Serial.print(loop_count);
  Serial.print("\t\t");
  Serial.print("dpos: ");
  Serial.print(dpos);
  Serial.print("\t");
  Serial.print("apos: ");
  Serial.print(apos);
  Serial.print("\t");
  Serial.print("bits: ");
  Serial.print(pin_val[1]);
  Serial.print(pin_val[2]);
  Serial.print(pin_val[3]);
  Serial.println(pin_val[4]);
  Serial.print("\t");
  
}
