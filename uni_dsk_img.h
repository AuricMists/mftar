//============================================================================//
// File: UNI_DSK_IMG.H
//
// Function: Defines the Uniform Disk Image Class.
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

#ifndef	__MM_UNI_DSK_IMG_H
#define	__MM_UNI_DSK_IMG_H
// #includes {{{

#include <libmm++/Monitor.h>

#include "dsk_img.h"

using namespace std;

//----------------------------------------------------------------------------//
// }}}
// UniformDiskImage Class Definition {{{

//============================================================================//
//
// Class
//	UniformDiskImage
//
// Responsibilities
//  Handle buffered i/o on a uniform formatted disk image file.
//  The uniform format has the same density and sector size on all tracks
//  and there is no skewing of the sectors in a track so reading is very
//  straightforward.
//
//============================================================================//

class UniformDiskImage : public DiskImage {
public:
			UniformDiskImage ( DiskType dt );
			~UniformDiskImage ();
	vChar *	readLogicalBlock ( int block_number );
	vChar *	read ( size_t pos, size_t num_bytes );
private:
};

//============================================================================//
// }}}
#endif	// __MM_UNI_DSK_IMG_H
//============================================================================//
// vi: sw=4 ts=4 noexpandtab foldmethod=marker
//============================================================================//
