//============================================================================//
// File: DSK_SEL.H
//
// Function: Defines the Logical Disk Class.
//
// Copyright (C) 2024, Malcolm McLean. All rights reserved.
//
//============================================================================//
//
// History Log
//
// Ver		Date		What
// 1.1		2024-08-01	Initial version.
//
//============================================================================//

#ifndef	__MM_DSK_SEL_H
#define	__MM_DSK_SEL_H
// #includes {{{
//----------------------------------------------------------------------------//

#include <string>
#include <libmm++/Monitor.h>
#include "dsk_img.h"
#include "cro_dsk_img.h"
#include "uni_dsk_img.h"

using namespace std;

//----------------------------------------------------------------------------//
// }}}
// DiskSelector data {{{
//----------------------------------------------------------------------------//


//----------------------------------------------------------------------------//
// }}}
// DiskSelector Class Definition {{{
//----------------------------------------------------------------------------//

//============================================================================//
//
// Class : DiskSelector
//
// Responsibilities :
//  Determine what type of disk the image is and spawn the appropriate
//  object to handle it.
//
//============================================================================//

class DiskSelector {
public:
					DiskSelector ( const string& filename );
	DiskImage *		getDiskImage () { return pDiskImage; };

protected:
	DiskImage *		pDiskImage = 0;
};

//----------------------------------------------------------------------------//
// }}}
#endif	// __MM_DSK_SEL_H
//============================================================================//
// vi: sw=4 ts=4 noexpandtab foldmethod=marker
//============================================================================//
