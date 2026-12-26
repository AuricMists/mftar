//============================================================================//
//
// File: DSK_IMG.CPP
//
// Function: Implements the Disk Image Class.
//
// Copyright (C) 2024, Malcolm McLean. All rights reserved.
//
//============================================================================//
//
// History Log
//
// Ver    Date       What
// 1.1    2024-07-09 Initial version.
//
//============================================================================//
// #includes {{{

#include <string>
#include <libmm++/String.h>
#include "dsk_img.h"

//}}}
// Globals {{{
//----------------------------------------------------------------------------//

// Keep synch'd with DiskType
static const char disk_d[][9] = {
	"DT_UNI",
	"DT_CL_SD",
	"DT_CL_DD",
	"DT_CS_SD",
	"DT_CS_DD",
	"DT_LG_SD",
	"DT_LG_DD",
	"DT_SM_SD",
	"DT_SM_DD",
};

#define TAG_POS 0x78

//----------------------------------------------------------------------------//
//}}}
// DiskImage::DiskImage ( DiskType dt ) {{{

//----------------------------------------------------------------------------//
// Constructor
//----------------------------------------------------------------------------//
DiskImage::DiskImage ( DiskType dt ) {
#ifdef DEBUG
	Monitor M ( "DiskImage::DiskImage", SF ( "(%s)\n", getDiskDescr ( dt ) ) );
#endif
	setType ( dt );
}

//}}}
// DiskImage::~DiskImage () {{{

//----------------------------------------------------------------------------//
// Destructor
//----------------------------------------------------------------------------//
DiskImage::~DiskImage () {
#ifdef DEBUG
	Monitor M ( "DiskImage::~DiskImage", "()\n" );
#endif
	close ();
}

//}}}
// DiskImage::open ( const std::string& filename, std::ios_base::openmode mode ) {{{
//----------------------------------------------------------------------------//
// Member function to open the file
//----------------------------------------------------------------------------//
void DiskImage::open ( const std::string& filename, std::ios_base::openmode mode ) {
#ifdef DEBUG
	Monitor M ( "DiskImage::open", SF ( "(%s, 0x%x)\n", filename.c_str(), mode ) );
#endif
	File.open(filename, mode);
	if (!File.is_open()) {
		throw std::runtime_error("DiskImage::open - Unable to open file \"" + filename + "\"" );
	}
}

//}}}
// DiskImage::close () {{{
//----------------------------------------------------------------------------//
// Member function to open the file
//----------------------------------------------------------------------------//
void DiskImage::close () {
#ifdef DEBUG
	Monitor M ( "DiskImage::close", "()\n" );
#endif
	if (File.is_open()) {
		File.close();
	}
}

//}}}
// DiskImage::getBuffer () {{{
//----------------------------------------------------------------------------//
// Get the data buffer
//----------------------------------------------------------------------------//
vChar * DiskImage::getBuffer ( void )
{
	return &buffer;
}

//}}}
// DiskImage::findDiskType () {{{
//----------------------------------------------------------------------------//
// Determine the type of disk we are dealing with.
//----------------------------------------------------------------------------//
DiskType DiskImage::findDiskType (const std::string& filename)
{
#ifdef DEBUG
	Monitor M ( "DiskImage::findDiskType", SF ( "(%s)\n", filename.c_str() ) );
#endif
	DiskType result = DT_UNI;
	char s0[TAG_POS+8];
	ifstream File;

	File.open(filename, std::ios::in | std::ios::binary);
	if (!File.is_open()) {
		throw std::runtime_error("DiskImage::findDiskType - Unable to open file \"" + filename + "\"" );
	}
	// Read the very first sector to establish the disk format.
	File.seekg ( 0, std::ios::beg );
	File.read ( s0, TAG_POS+8 );
	if ( s0[TAG_POS] == 'C' && s0[TAG_POS+1] == 'L' ) {
		if (s0[TAG_POS+4] == 'S') {
			result = DT_CL_SD;
		} else if (s0[TAG_POS+4] == 'D') {
			result = DT_CL_DD;
		}
	} else if ( s0[TAG_POS] == 'C' && s0[TAG_POS+1] == 'S' ) {
		if (s0[TAG_POS+4] == 'S') {
			result = DT_CS_SD;
		} else if (s0[TAG_POS+4] == 'D') {
			result = DT_CS_DD;
		}
	} else if ( s0[TAG_POS] == 'S' && s0[TAG_POS+1] == 'M') {
		if (s0[TAG_POS+4] == 'S') {
			result = DT_SM_SD;
		} else if (s0[TAG_POS+4] == 'D') {
			result = DT_SM_DD;
		}
	} else if ( s0[TAG_POS] == 'L' && s0[TAG_POS+1] == 'G') {
		if (s0[TAG_POS+4] == 'S') {
			result = DT_LG_SD;
		} else if (s0[TAG_POS+4] == 'D') {
			result = DT_LG_DD;
		}
	}
	if (File.is_open()) {
		File.close();
	}
#ifdef DEBUG
	M.setResult ( disk_d[result] );
#endif
	return result;
};

//}}}
// DiskImage::getDiskDescr () {{{
//----------------------------------------------------------------------------//
// Get the disk type descriptor
//----------------------------------------------------------------------------//
const char * DiskImage::getDiskDescr ( DiskType dt )
{
	return disk_d[dt];
}

//}}}
//============================================================================//
// vi: sw=4 ts=4 noexpandtab foldmethod=marker
//============================================================================//
