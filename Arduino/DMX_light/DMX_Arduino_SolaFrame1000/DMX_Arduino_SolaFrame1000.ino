/* ARDUINO UNO R3 + DMX SHIELD CTC-DRA-10-R2  + SolarFrame 1000
  ----------------------------------------------------------
  DMX SHIELD CTC-DRA-10-R2
  jumpers config:
  EN(run) <==  EN¯ (updt fw) ! Please For update firmware disconect battery 7-12v only usb 3.5v or arduino can dead !
  Slave   ==>  DE  (master)
  TX-io   <==  TX-uart
  RX-io   <==  RX-uart
  Pins 2,3,4 are used to transmit DMX signals
  xlr output to xlr input rgb


    Welcome to DmxSimple. This library allows you to control DMX stage and
** architectural lighting and visual effects easily from Arduino. DmxSimple
** is compatible with the Tinker.it! DMX shield and all known DIY Arduino
** DMX control circuits.
**
** DmxSimple is available from: http://code.google.com/p/tinkerit/
** Help and support: http://groups.google.com/group/dmxsimple       */

/* To use DmxSimple, you will need the following line. Arduino will
** auto-insert it if you select Sketch > Import Library > DmxSimple. */

// 52 bytes of packet  
//255, DMX_address, n_channel,  control_1, control_2, control_3, control_4,........... 254


#include <DmxSimple.h>

byte data[256];

byte end_byte, DMX_address, n_channel = 0;

void setup() {
  Serial.begin(57600);
  pinMode(2, OUTPUT);
  digitalWrite(2, HIGH);
  /* The most common pin for DMX output is pin 3, which DmxSimple
  ** uses by default. If you need to change that, do it here. */
  DmxSimple.usePin(4);

  /* DMX devices typically need to receive a complete set of channels
  ** even if you only need to adjust the first channel. You can
  ** easily change the number of channels sent here. If you don't
  ** do this, DmxSimple will set the maximum channel number to the
  ** highest channel you DmxSimple.write() to. */
  DmxSimple.maxChannel(256);
}

void loop() {
  int brightness;

  // 255 DMX_address n_channel data1~data17 254 --> 21 bytes (Light5~7)
  if (Serial.available() > 51) { 
    if (Serial.read() == 255) {
      DMX_address = Serial.read();
      n_channel = Serial.read(); // number of channels 

      for (int i = 0; i < n_channel; i++) {
        data[i + DMX_address - 1] = Serial.read();
       // Serial.write(data[i+(index_multiplier*32)]);
      }


      end_byte = Serial.read();
      //Serial.write(end_byte);


    } else {
       while(Serial.available())Serial.read();
      // Serial.write(1);
    }


    if (end_byte == 254) {
     // Serial.write(2);
      for (int i = 0; i < n_channel; i++) {

        DmxSimple.write((i + DMX_address) , data[i + DMX_address -1 ]);

      }
      end_byte = 0;
    }

  }





}
