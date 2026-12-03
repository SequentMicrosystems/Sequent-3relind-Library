#include "SM_3RELIND.h"

#define SM_3RELIND_OK 0

SM_3RELIND::SM_3RELIND(uint8_t stack, TwoWire *wire)
{
	if (stack > 7)
		stack = 7;
	_stack = stack;
	_hwAdd = SM_3RELIND_HW_I2C_BASE_ADD + stack;
	_detected = false;
	_wire = wire;
}

bool SM_3RELIND::begin(bool initWire)
{
	uint8_t value = 0;

	if (initWire)
		_wire->begin();
	_detected = false;
	_hwAdd = SM_3RELIND_HW_I2C_BASE_ADD + _stack;
	if (SM_3RELIND_OK != readByte(SM_3RELIND_I2C_MEM_RELAY_VAL, &value))
		return false;
	_detected = true;
	return true;
}

bool SM_3RELIND::isAlive()
{
	return _detected;
}

bool SM_3RELIND::writeRelay(uint8_t relay, bool val)
{
	uint8_t rVal = 0;

	if (relay > SM_3RELIND_RELAY_CH_NO || relay == 0)
		return false;
	if (SM_3RELIND_OK != readByte(SM_3RELIND_I2C_MEM_RELAY_VAL, &rVal))
		return false;
	if (val)
		rVal |= 1 << (relay - 1);
	else
		rVal &= ~(1 << (relay - 1));
	return SM_3RELIND_OK == writeByte(SM_3RELIND_I2C_MEM_RELAY_VAL, rVal);
}

bool SM_3RELIND::writeRelay(uint8_t val)
{
	return SM_3RELIND_OK == writeByte(SM_3RELIND_I2C_MEM_RELAY_VAL, val);
}

bool SM_3RELIND::readRelay(uint8_t relay)
{
	uint8_t rVal = 0;

	if (relay > SM_3RELIND_RELAY_CH_NO || relay == 0)
		return false;
	if (SM_3RELIND_OK != readByte(SM_3RELIND_I2C_MEM_RELAY_VAL, &rVal))
		return false;
	return (rVal & (1 << (relay - 1))) != 0;
}

int SM_3RELIND::readRelay()
{
	uint8_t rVal = 0;

	if (SM_3RELIND_OK != readByte(SM_3RELIND_I2C_MEM_RELAY_VAL, &rVal))
		return -1;
	return rVal;
}

bool SM_3RELIND::readFirmwareVersion(uint8_t *major, uint8_t *minor)
{
	uint8_t buff[2];

	if (major == NULL || minor == NULL)
		return false;
	if (SM_3RELIND_OK != readBuff(SM_3RELIND_I2C_MEM_REVISION_MAJOR, buff, 2))
		return false;
	*major = buff[0];
	*minor = buff[1];
	return true;
}

/*
 * The card stores the settings as a packed 5 byte bit-field structure:
 * baud:24, mode:4, parity:2, stopBits:2, address:8 (LSB first).
 * It is packed by hand so it does not depend on the compiler bit-field layout.
 * The range checks and substitutions are the ones in 3relind-rpi rs485Set().
 */
bool SM_3RELIND::writeRS485Config(uint8_t mode, uint32_t baud, uint8_t stopBits,
	uint8_t parity, uint8_t address)
{
	uint8_t buff[5];

	if (baud > SM_3RELIND_RS485_BAUD_MAX || baud < SM_3RELIND_RS485_BAUD_MIN)
	{
		if (mode == 0)
			baud = 9600;
		else
			return false;
	}
	if (mode > 1)
		return false;
	if (stopBits < 1 || stopBits > 2)
	{
		if (mode == 0)
			stopBits = 1;
		else
			return false;
	}
	if (parity > 2)
		parity = 0;
	if (address < 1)
		address = 1;
	buff[0] = (uint8_t)(baud & 0xff);
	buff[1] = (uint8_t)((baud >> 8) & 0xff);
	buff[2] = (uint8_t)((baud >> 16) & 0xff);
	buff[3] = (mode & 0x0f) | ((parity & 0x03) << 4) | ((stopBits & 0x03) << 6);
	buff[4] = address;
	return SM_3RELIND_OK == writeBuff(SM_3RELIND_I2C_MODBUS_SETINGS_ADD, buff, 5);
}

bool SM_3RELIND::readRS485Config(uint8_t *mode, uint32_t *baud,
	uint8_t *stopBits, uint8_t *parity, uint8_t *address)
{
	uint8_t buff[5];

	if (mode == NULL || baud == NULL || stopBits == NULL || parity == NULL
		|| address == NULL)
		return false;
	if (SM_3RELIND_OK != readBuff(SM_3RELIND_I2C_MODBUS_SETINGS_ADD, buff, 5))
		return false;
	*baud = (uint32_t)buff[0] | ((uint32_t)buff[1] << 8)
		| ((uint32_t)buff[2] << 16);
	*mode = buff[3] & 0x0f;
	*parity = (buff[3] >> 4) & 0x03;
	*stopBits = (buff[3] >> 6) & 0x03;
	*address = buff[4];
	return true;
}

/*
 ***************** I2C access functions ****************************
 * Multi-byte values are little endian, as on the card.
 */
int SM_3RELIND::writeBuff(uint8_t add, uint8_t *buff, uint8_t size)
{
	_wire->beginTransmission(_hwAdd);
	_wire->write(add);
	for (uint8_t i = 0; i < size; i++)
		_wire->write(buff[i]);
	return _wire->endTransmission();
}

int SM_3RELIND::readBuff(uint8_t add, uint8_t *buff, uint8_t size)
{
	if (buff == NULL)
		return -1;
	_wire->beginTransmission(_hwAdd);
	_wire->write(add);
	if (_wire->endTransmission() != 0)
		return -1;
	_wire->requestFrom(_hwAdd, size);
	if (_wire->available() < size)
		return -1;
	for (uint8_t i = 0; i < size; i++)
		buff[i] = _wire->read();
	return 0;
}

int SM_3RELIND::writeByte(uint8_t add, uint8_t value)
{
	return writeBuff(add, &value, 1);
}

int SM_3RELIND::readByte(uint8_t add, uint8_t *value)
{
	return readBuff(add, value, 1);
}
