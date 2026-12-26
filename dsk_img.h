//============================================================================//
// File: DSK_IMG.H
//
// Function: Defines the Disk Image Class.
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

#ifndef	__MM_DSK_IMG_H
#define	__MM_DSK_IMG_H
// #includes {{{

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include <libmm++/libmm++.h>
#include <libmm++/Monitor.h>

using namespace std;

//----------------------------------------------------------------------------//
// }}}
// DiskImage data {{{

typedef vector<char> vChar;

static const int blocksize = 512;

#define	BLOCKS(x)	(((x) + (blocksize-1)) / blocksize)

typedef enum __DiskType {
	DT_UNI,			// Uniform disk
	DT_CL_SD,		// Cromix Large Single Density
	DT_CL_DD,		// Cromix Large Double Density
	DT_CS_SD,		// Cromix Small Single Density
	DT_CS_DD,		// Cromix Small Double Density
	DT_LG_SD,		// CDOS Large SD - should never happen
	DT_LG_DD,		// CDOS Large DD - should never happen
	DT_SM_SD,		// CDOS Small SD - should never happen
	DT_SM_DD,		// CDOS Small DD - should never happen
} DiskType;

typedef enum __DiskFamily {
	DF_UNKNOWN,
	DF_UNIFORM,
	DF_CROMEMCO,
} DiskFamily;

typedef enum __DiskTribe {
	DR_UNKNOWN,
	DR_UNIFORM,
	DR_CROMIX,
	DR_CDOS,
} DiskTribe;

//----------------------------------------------------------------------------//
// }}}
// DiskImage Class Definition {{{

//============================================================================//
//
// Class : DiskImage
//
// Responsibilities :
//  Handle the disk image file.
//  Includes the opening and closing of the file, allocating a buffer
//  and determining the type of disk image we are looking at
//  (via a static function).
//
//============================================================================//

class DiskImage {
public:
					DiskImage ( DiskType dt );
	virtual			~DiskImage ();
	void			open ( const string& filename, ios_base::openmode mode );
	void			close ();
	virtual vChar *	readLogicalBlock ( int blockNumber ) = 0;
//	virtual vChar *	read ( size_t pos, size_t num_bytes ) = 0;
	vChar *			getBuffer ();

	// We need to discover the disk type before we create the object
	// to handle it.
	static DiskType	findDiskType ( const string& filename );
	const char *	getDiskDescr ( DiskType dt );

	DiskType		getType () { return disk_t; };
	DiskFamily		getFamily () { return disk_f; };
	DiskTribe		getTribe () { return disk_r; };
	void			setType ( DiskType dt ) { disk_t = dt; };
	void			setFamily ( DiskFamily df ) { disk_f = df; };
	void			setTribe ( DiskTribe dr ) { disk_r = dr; };
protected:
	ifstream		File;
	vChar			buffer;
	DiskType		disk_t;
	DiskFamily		disk_f;
	DiskTribe		disk_r;
};

//============================================================================//
// }}}
#endif	// __MM_DSK_IMG_H
//============================================================================//
// vi: sw=4 ts=4 noexpandtab foldmethod=marker
//============================================================================//
