#include <Currency_Counting_Project_inferencing.h>
#include <eloquent_esp32cam.h>
#include <eloquent_esp32cam/edgeimpulse/fomo.h>
#define FLASHLIGHT 4
using eloq::camera;
using eloq::ei::fomo;



void setup() {
  delay(3000);
  Serial.begin(115200);
  pinMode(FLASHLIGHT, OUTPUT);
  digitalWrite(FLASHLIGHT, LOW);
  //Serial.println("__EDGE IMPULSE FOMO (NO-PSRAM)__");

  // camera settings
  // replace with your own model!
  camera.pinout.aithinker();
  camera.brownout.disable();
  // NON-PSRAM FOMO only works on 96x96 (yolo) RGB565 images
  camera.resolution.yolo();
  camera.pixformat.rgb565();



  // init camera
  while (!camera.begin().isOk()) {}
  // Serial.println(camera.exception.toString());

  Serial.println("K");
}


void loop() {
  // capture picture
  if (Serial.available() && Serial.read() == 'C') {
    //Serial.println("Gotten here");
    //digitalWrite(FLASHLIGHT, HIGH);
    //delay(100);

    if (!camera.capture().isOk()) {
      return;
    }
    //Serial.println("then here");

    // run FOMO
    if (!fomo.run().isOk()) {
      return;
    }
    //digitalWrite(FLASHLIGHT, LOW);

    // if no object is detected, return
    if (!fomo.foundAnyObject()) {
      Serial.println("no_object_detected");
      return;
    }
    //Serial.println("Will soon ");
    //digitalWrite(FLASHLIGHT, LOW);

    // if you expect to find a single object, use fomo.first
    Serial.println(fomo.first.label);
  }
}