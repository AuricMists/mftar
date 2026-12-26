//============================================================================//
// File: CRO_DSK_IMG.H
//
// Function: Defines the Cromemco Disk Image Class.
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

#ifndef	__MM_CRO_DSK_IMG_H
#define	__MM_CRO_DSK_IMG_H
// #includes {{{

#include <libmm++/Monitor.h>

#include "dsk_img.h"

using namespace std;

//----------------------------------------------------------------------------//
// }}}
// CromemcoDiskImage Class Definition {{{

//============================================================================//
//
// Class
//	CromemcoDiskImage
//
// Responsibilities
//  Handle buffered block i/o on the source file.
//  Operations are performed in blocks, not bytes, so any parameters supplied
//  to the functions should be blocks, unless otherwise specified.
//
//============================================================================//

class CromemcoDiskImage : public DiskImage {
public:
			CromemcoDiskImage ( DiskType dt );
			~CromemcoDiskImage ();
	vChar *	readLogicalBlock ( int block_number );
	vChar *	read ( size_t pos, size_t num_bytes );
private:
	int		calcPhysicalBlock ( int block_number );
	int		dp_index;
};

//============================================================================//
// }}}
#endif	// __MM_CRO_DSK_IMG_H
//============================================================================//
// vi: sw=4 ts=4 noexpandtab foldmethod=marker
//============================================================================//
