/*!
 * @file SM_3RELIND.h
 *
 * Designed specifically to work with the Sequent Microsystems
 * Three 40A/240V Relays RS485 Daisy-chainable HAT for Raspberry Pi
 *
 * ----> https://sequentmicrosystems.com/collections/all-io-cards/products/three-40a-240v-relays-rs485-for-raspberry-pi
 *
 *   This card uses I2C to communicate.
 *   Register map and behaviour ported from the 3relind-rpi driver:
 *   https://github.com/SequentMicrosystems/3relind-rpi
 *
 *   Written for Sequent Microsystems
 *
 *   Software License Agreement (MIT License)
 *
 *  Copyright (c) 2026, Sequent Microsystems
 *
 */
#ifndef __SM_3RELIND__
#define __SM_3RELIND__

#include <Arduino.h>
#include <Wire.h>

#define SM_3RELIND_RELAY_CH_NO 3

#define SM_3RELIND_HW_I2C_BASE_ADD 0x60

// RS485 baud rate limits, as checked by 3relind-rpi rs485.c
#define SM_3RELIND_RS485_BAUD_MIN 1200
#define SM_3RELIND_RS485_BAUD_MAX 920600

enum
{
	SM_3RELIND_I2C_MEM_RELAY_VAL = 0, //reserved 4 bits for open-drain and 4 bits for leds
	SM_3RELIND_I2C_MEM_RELAY_SET,
	SM_3RELIND_I2C_MEM_RELAY_CLR,

	SM_3RELIND_I2C_MEM_DIAG_3V,
	SM_3RELIND_I2C_MEM_DIAG_3V_1,
	SM_3RELIND_I2C_MEM_TEMP,
	SM_3RELIND_I2C_MODBUS_SETINGS_ADD, //5 bytes
	SM_3RELIND_I2C_NBS1,
	SM_3RELIND_I2C_MBS2,
	SM_3RELIND_I2C_MBS3,
	SM_3RELIND_I2C_MODBUS_ID_OFFSET_ADD,
	SM_3RELIND_I2C_MEM_REVISION_MAJOR = 0x78,
	SM_3RELIND_I2C_MEM_REVISION_MINOR,

	SM_3RELIND_I2C_MEM_CPU_RESET = 0xaa,

	SM_3RELIND_SLAVE_BUFF_SIZE = 255
};

/*!
 * @brief SM_3RELIND class
 */
class SM_3RELIND
{
public:
	/*!
	 * @brief Class constructor.
	 * @param stack - stack level set from the address switches on the card [0..7]
	 * @param wire - I2C bus to use (default Wire)
	 */
	SM_3RELIND(uint8_t stack = 0, TwoWire *wire = &Wire);

	/*!
	 * @brief Check card presence by reading the relay register.
	 * @param initWire - call wire->begin() first; pass false if you already
	 *        started the bus yourself (e.g. Wire.begin(sda, scl) on ESP32)
	 * @return Returns true if the card is detected
	 */
	bool begin(bool initWire = true);

	/*!
	 * @brief Return card existence status
	 * @return Returns true if the card is present
	 */
	bool isAlive();

	/*!
	 * @brief Set one relay state
	 * @param relay - relay number 1..3 as printed on the card
	 * @param val - the new state of the relay, true: energised
	 * @return Returns true if successful
	 */
	bool writeRelay(uint8_t relay, bool val);

	/*!
	 * @brief Write the relay register as a bitmap (bit0 = relay 1 .. bit2 = relay 3).
	 *        The whole byte is written, as the RPi driver does.
	 * @param val - the bitmap of the relays states
	 * @return Returns true if successful
	 */
	bool writeRelay(uint8_t val);

	/*!
	 * @brief Read one relay state
	 * @param relay - relay number 1..3
	 * @return true if the relay is energised, false if off or on error
	 */
	bool readRelay(uint8_t relay);

	/*!
	 * @brief Read the relay register (bit0 = relay 1 .. bit2 = relay 3)
	 * @return the register value [0..255] or -1 on error
	 */
	int readRelay();

	/*!
	 * @brief Read the card firmware version.
	 *        The RPi driver defines these registers but has no command that reads them.
	 * @param major - pointer to store the major version
	 * @param minor - pointer to store the minor version
	 * @return Returns true if successful
	 */
	bool readFirmwareVersion(uint8_t *major, uint8_t *minor);

	/*!
	 * @brief Write the RS485 port settings (the card works as a Modbus RTU slave).
	 *        As in the RPi driver: with mode 0 an invalid baud rate is replaced by 9600
	 *        and invalid stop bits by 1; an invalid parity is replaced by 0 (none) and
	 *        address 0 by 1.
	 * @param mode - 0: disabled, 1: Modbus RTU
	 * @param baud - [1200..920600]
	 * @param stopBits - 1 or 2
	 * @param parity - 0: none, 1: even, 2: odd
	 * @param address - Modbus slave address base [1..255]; the card adds the address switches offset
	 * @return Returns true if successful
	 */
	bool writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits,
		uint8_t parity, uint8_t address);

	/*!
	 * @brief Read the RS485 port settings
	 * @return Returns true if successful
	 */
	bool readRS485Config(uint8_t *mode, uint32_t *baud, uint8_t *stopBits,
		uint8_t *parity, uint8_t *address);

private:
	uint8_t _stack;
	uint8_t _hwAdd;
	bool _detected;
	TwoWire *_wire;
	int writeBuff(uint8_t add, uint8_t *buff, uint8_t size);
	int readBuff(uint8_t add, uint8_t *buff, uint8_t size);
	int writeByte(uint8_t add, uint8_t value);
	int readByte(uint8_t add, uint8_t *value);
};

#endif //__SM_3RELIND__
