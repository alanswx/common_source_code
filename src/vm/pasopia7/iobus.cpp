/*
	TOSHIBA PASOPIA 7 Emulator 'EmuPIA7'

	Author : Takeda.Toshiya
	Date   : 2006.09.20 -

	[ 8bit i/o bus ]
*/

#include "iobus.h"

void (*pasopia7_cli_io_hook)(bool, uint16_t, uint8_t) = nullptr;	// headless mode (cli/headless.cpp --trace-io)

void IOBUS::reset()
{
	mio = false;
}

void IOBUS::write_io8(uint32_t addr, uint32_t data)
{
	if(pasopia7_cli_io_hook) pasopia7_cli_io_hook(true, uint16_t(addr), uint8_t(data));
	if(mio) {
		mio = false;
		ram[addr & 0xffff] = data;
	} else {
		d_io->write_io8(addr, data);
	}
}

uint32_t IOBUS::read_io8(uint32_t addr)
{
	uint32_t val;
	if(mio) {
		mio = false;
		val = ram[addr & 0xffff];
	} else {
		val = d_io->read_io8(addr);
	}
	if(pasopia7_cli_io_hook) pasopia7_cli_io_hook(false, uint16_t(addr), uint8_t(val));
	return val;
}

void IOBUS::write_signal(int id, uint32_t data, uint32_t mask)
{
	if(id == SIG_IOBUS_MIO) {
		mio = ((data & mask) != 0);
	}
}

#define STATE_VERSION	1

bool IOBUS::process_state(FILEIO* state_fio, bool loading)
{
	if(!state_fio->StateCheckUint32(STATE_VERSION)) {
		return false;
	}
	if(!state_fio->StateCheckInt32(this_device_id)) {
		return false;
	}
	state_fio->StateValue(mio);
	return true;
}

