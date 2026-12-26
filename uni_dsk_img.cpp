//============================================================================//
//
// File: UNI_DSK_IMG.CPP
//
// Function: Implements the Uniform Disk Image Class.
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

//#include <libmm++/String.h>
#include "uni_dsk_img.h"

//}}}
// Globals {{{
//----------------------------------------------------------------------------//

//----------------------------------------------------------------------------//
//}}}
// UniformDiskImage::UniformDiskImage ( DiskType dt ) {{{

//----------------------------------------------------------------------------//
// Constructor
//----------------------------------------------------------------------------//
UniformDiskImage::UniformDiskImage ( DiskType dt ) : DiskImage ( dt ) {
}

//}}}
// UniformDiskImage::~UniformDiskImage () {{{

//----------------------------------------------------------------------------//
// Destructor
//----------------------------------------------------------------------------//
UniformDiskImage::~UniformDiskImage () {
}

//}}}
// UniformDiskImage::readLogicalBlock ( int block_number ) {{{
//----------------------------------------------------------------------------//
// Function to read a block of 512 characters from a specific starting point
//----------------------------------------------------------------------------//
vChar * UniformDiskImage::readLogicalBlock ( int block_number ) {
#ifdef DEBUG
	Monitor M ( "UniformDiskImage::readLogicalBlock", SF ( "(%d)\n", block_number ) );
#endif
	size_t pos = block_number * blocksize;
	return read ( pos, blocksize );
}

//}}}//============================================================================//
// UniformDiskImage::read ( size_t pos, size_t num_bytes ) () {{{

//----------------------------------------------------------------------------//
// Read sequence of bytes from arbitrary position.
//----------------------------------------------------------------------------//
vChar *	UniformDiskImage::read ( size_t pos, size_t num_bytes ) {
#ifdef DEBUG
	Monitor M ( "UniformDiskImage::read", SF ( "(0x%x, %d)\n", pos, num_bytes ) );
#endif
	buffer.resize(num_bytes);
	File.seekg(pos, std::ios::beg);
	File.read(buffer.data(), num_bytes);

	// Check how many characters were actually read
	size_t bytes_read = File.gcount();
	if (bytes_read < num_bytes) {
#ifdef DEBUG
		M.log ( SF ( "resizing buff to %d\n", bytes_read ) );
#endif
		buffer.resize(bytes_read);
	}

	return &buffer;
}

//}}}
// vi: sw=4 ts=4 noexpandtab foldmethod=marker
//============================================================================//
