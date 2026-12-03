/*
  RS485 settings example for Sequent Microsystems Three 40A/240V Relays RS485 HAT
    -->https://github.com/SequentMicrosystems/Sequent-3relind-Library

  The card can also be controlled as a Modbus RTU slave over its RS485 port.
  This example prints the RS485 settings stored on the card, then writes the
  factory defaults: Modbus RTU, 38400 bps, 1 stop bit, no parity, address base 1
  (the card adds the address switches offset to the base).
  Use mode 0 to disable Modbus on a card that is controlled over I2C only.
  See the relays example for the wiring options.
*/
#include <SM_3RELIND.h>

SM_3RELIND card(0);

void printSettings() {
  uint8_t mode, stopBits, parity, address;
  uint32_t baud;

  if (card.readRS485Config(&mode, &baud, &stopBits, &parity, &address)) {
    Serial.print("mode ");
    Serial.print(mode);
    Serial.print(", baud ");
    Serial.print(baud);
    Serial.print(", stop bits ");
    Serial.print(stopBits);
    Serial.print(", parity ");
    Serial.print(parity);
    Serial.print(", address ");
    Serial.println(address);
  } else {
    Serial.println("Fail to read the RS485 settings");
  }
}

void setup() {
  Serial.begin(115200);
  delay(2000);

  if (!card.begin()) {
    Serial.println("Three Relays card NOT detected!");
    return;
  }
  Serial.print("Current settings: ");
  printSettings();

  if (card.writeRS485Config(1, 38400, 1, 0, 1)) {
    Serial.print("New settings: ");
    printSettings();
  } else {
    Serial.println("Fail to write the RS485 settings");
  }
}

void loop() {
}
