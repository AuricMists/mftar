//============================================================================//
//
// File: DSK_SEL.CPP
//
// Function: Implements the Disk Selector Class.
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
// #includes {{{
//----------------------------------------------------------------------------//

#include <libmm++/String.h>
#include "dsk_sel.h"

//----------------------------------------------------------------------------//
//}}}
// Globals {{{
//----------------------------------------------------------------------------//

//----------------------------------------------------------------------------//
//}}}
// DiskSelector::DiskSelector ( const std::string& filename ) {{{
//----------------------------------------------------------------------------//
// Constructor
//----------------------------------------------------------------------------//
DiskSelector::DiskSelector ( const std::string& filename ) {
#ifdef DEBUG
	Monitor M ( "DiskSelector::DiskSelector", SF ( "(%s)\n", filename.c_str() ) );
#endif
	DiskType dt = DiskImage::findDiskType(filename);

	switch (dt) {
	case DT_UNI:
		// Create a Uniform disk handler
		pDiskImage = new UniformDiskImage( dt );
		pDiskImage->setFamily ( DF_UNIFORM );
		pDiskImage->setTribe ( DR_UNIFORM );
		break;
	case DT_CL_SD:
	case DT_CL_DD:
	case DT_CS_SD:
	case DT_CS_DD:
		// Create a Cromix disk handler
		pDiskImage = new CromemcoDiskImage( dt );
		pDiskImage->setFamily ( DF_CROMEMCO );
		pDiskImage->setTribe ( DR_CROMIX );
		break;
	case DT_LG_SD:
	case DT_LG_DD:
	case DT_SM_SD:
	case DT_SM_DD:
		// CDOS disks are not handled
		//pDiskImage->setFamily ( DF_CROMEMCO );
		//pDiskImage->setTribe ( DR_CDOS );
		throw std::runtime_error("Can't use CDOS disks.");
		break;
	default:
		throw std::runtime_error("Unknown disk format.");
		break;
	}
}

//----------------------------------------------------------------------------//
//}}}
//============================================================================//
// vi: sw=4 ts=4 noexpandtab foldmethod=marker
//============================================================================//
