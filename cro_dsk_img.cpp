//============================================================================//
//
// File: CRO_DSK_IMG.CPP
//
// Function: Implements the Cromemco Disk Image Class.
//
// Copyright (C) 2024, Malcolm McLean. All rights reserved.
//
//============================================================================//
//
// History Log
//
// Ver		Date		What
// 1.1		2024-07-09	Initial version.
//
//============================================================================//
// #includes {{{

#include <string>
#include <libmm++/String.h>
#include "cro_dsk_img.h"

//}}}
// Globals {{{
//----------------------------------------------------------------------------//

/*
	Interleave tables for Cromemco disks
*/

static unsigned char x8d[] =                            /* Cromix 8" DD */
    {0,6,12,2,8,14,4,10,1,7,13,3,9,15,5,11};
static unsigned char c8d[] =                            /* Cdos   8" DD */
    {0,11,6,1,12,7,2,13,8,3,14,9,4,15,10,5};
static unsigned char a5d[] =                            /* All    5" DD */
    {0,4,8,2,6,1,5,9,3,7};
static unsigned char x8s[] =                            /* Cromix 8" SD */
    {0,3,6,1,4,7,2,5};
static unsigned char c8s[] =                            /* Cdos   8" SD */
    {0,6,12,18,24,4,10,16,22,2,8,14,20,
     1,7,13,19,25,5,11,17,23,3,9,15,21};
static unsigned char x5s[] =                            /* Cromix 5" SD */
    {0,2,4,1,3};
static unsigned char c5s[] =                            /* Cdos   5" SD */
    {0,5,10,15,2,7,12,17,4,9,14,1,6,11,16,3,8,13};

typedef struct {
	DiskType		disk_t;		// Disk type.
	int				t0_numsecs;	// # of sectors on trk 0.
	int				t0_secsize;	// size of sectors on trk 0.
	int				t0_blks;	// # of 512 byte blocks on trk 0.
	int				tn_numsecs;	// # of sectors on remaining tracks.
	int				tn_secsize;	// size of sectors on remaining tracks.
	size_t			hole_size;	// Size of the hole at end of trk 0.
	unsigned char *	intrlv;		// Interleave table to use for trk != 0.
} DiskParams;

// Keep synch'd with DiskType
static DiskParams disk_p[] = {
	{ DT_CL_SD, 26, 128, 6,  8, 512, 0x100, x8s  },
	{ DT_CL_DD, 26, 128, 6, 16, 512, 0x100, x8d  },
	{ DT_CS_SD, 18, 128, 4,  5, 512, 0x100, x5s  },
	{ DT_CS_DD, 18, 128, 4, 10, 512, 0x100, a5d  },
	{ DT_LG_SD, 26, 128, 6, 26, 238, 0x100, c8s  },	// Ftar can't use CDOS
	{ DT_LG_DD, 26, 128, 6, 16, 512, 0x100, c8d  },	// disks so these
	{ DT_SM_SD, 18, 128, 4, 18, 238, 0x100, c5s  },	// entries will
	{ DT_SM_DD, 18, 128, 4, 10, 512, 0x100, a5d  },	// never get used.
};

static const DiskType DT_BIAS = DT_CL_SD;

#define TAG_POS 0x78

//----------------------------------------------------------------------------//
//}}}
// CromemcoDiskImage::CromemcoDiskImage ( DiskType dt ) {{{

//----------------------------------------------------------------------------//
// Constructor
//----------------------------------------------------------------------------//
CromemcoDiskImage::CromemcoDiskImage ( DiskType dt ) : DiskImage ( dt ) {
#ifdef DEBUG
	Monitor M ( "CromemcoDiskImage::CromemcoDiskImage", SF ( "(%s)\n", getDiskDescr ( dt ) ) );
#endif
	dp_index = dt - DT_BIAS;	// For indexing into the disk_p array.
}

//}}}
// CromemcoDiskImage::~CromemcoDiskImage () {{{

//----------------------------------------------------------------------------//
// Destructor
//----------------------------------------------------------------------------//
CromemcoDiskImage::~CromemcoDiskImage () {
}

//}}}
// CromemcoDiskImage::readLogicalBlock (int block_number) {{{
//----------------------------------------------------------------------------//
// Function to read a block of 512 characters from a specific starting point.
// block_number is referenced from 0. This function maps the given logical
// block to the physical disk block by translating through the interleave
// table for the disk type that gets found.
//----------------------------------------------------------------------------//
vChar * CromemcoDiskImage::readLogicalBlock(int block_number) {

	buffer.resize(blocksize);
#ifdef DEBUG
	Monitor M ( "CromemcoDiskImage::readLogicalBlock", SF ( "(%d)\n", block_number ) );
#endif

	// Work out the real block to read
	block_number = calcPhysicalBlock ( block_number );

	// Work out the physical location of the block
	size_t pos = block_number * blocksize;

	// Do we need to skip over the unused sectors at end of Tk0?
	if ( block_number >= disk_p[dp_index].t0_blks ) {
#ifdef DEBUG
		M.log ( "skipping hidden sector.\n" );
#endif
		pos += disk_p[dp_index].hole_size;
	}

	// Move to the starting position
	File.seekg(pos, std::ios::beg);
#ifdef DEBUG
	M.log ( SF ( "reading from pos 0x%x.\n", pos ) );
#endif

	// Read the block
	File.read(buffer.data(), blocksize);

	// Check how many characters were actually read
	size_t bytes_read = File.gcount();
	if (bytes_read < blocksize) {
#ifdef DEBUG
	M.log ( SF ( "resizing buff to 0x%x.\n", bytes_read ) );
#endif
		buffer.resize(bytes_read);
	}

	return &buffer;
}

//}}}
// CromemcoDiskImage::read ( size_t pos, size_t num_bytes ) () {{{

//----------------------------------------------------------------------------//
// Read sequence of bytes from arbitrary position.
//----------------------------------------------------------------------------//
vChar *	CromemcoDiskImage::read ( size_t pos, size_t num_bytes ) {
#ifdef DEBUG
	Monitor M ( "CromemcoDiskImage::read", SF ( "(0x%x, %d)\n", pos, num_bytes ) );
#endif
	return &buffer;
}

//}}}
// CromemcoDiskImage::calcPhysicalBlock (int block_number) {{{
//----------------------------------------------------------------------------//
// Calculate the physical block of the disk to operate on.
//  *** This only works if the sector size is the same as the block size = 512
//----------------------------------------------------------------------------//
int CromemcoDiskImage::calcPhysicalBlock(int block_number) {

#ifdef DEBUG
	Monitor M ( "CromemcoDiskImage::calcPhysicalBlock", SF ( "(%d)\n", block_number ) );
	M.log ( SF ( "About to map sector for type %s\n", getDiskDescr ( disk_t ) ) );
#endif
	if ( block_number >= disk_p[dp_index].t0_blks ) {
		// Now map the sector through the interleave table

		// First - subtract the blocks on track 0 to normalise to start of full trk
		block_number -= disk_p[dp_index].t0_blks;
#ifdef DEBUG
		M.log ( SF ( "subtract T0 blks (%d) = %d", disk_p[dp_index].t0_blks, block_number ) );
#endif

		// Now, calc how many full tracks we are using
		int full_trks = block_number / disk_p[dp_index].tn_numsecs;
#ifdef DEBUG
		M.append ( SF ( ", uses %d full trks", full_trks ) );
#endif

		// Now calc the sector on the track we are reading
		int sec = block_number % disk_p[dp_index].tn_numsecs;
#ifdef DEBUG
		M.append ( SF ( " and sec %d", sec ) );
#endif

		// Translate that sector through the interleave table
		sec = disk_p[dp_index].intrlv[sec];
#ifdef DEBUG
		M.append ( SF ( " -> %d", sec ) );
#endif

		// and finally, calc the target block number
		block_number = full_trks * disk_p[dp_index].tn_numsecs + sec;
#ifdef DEBUG
		M.append ( SF ( ", giving blk %d", block_number ) );
#endif

		// Add back the blocks on track 0 we took off at the beginning.
		block_number += disk_p[dp_index].t0_blks;
#ifdef DEBUG
		M.append ( SF ( ", add back T0 blks = %d\n", block_number ) );
#endif
	}
#ifdef DEBUG
	M.setResult ( SF ( "%d", block_number ) );
#endif
	return block_number;
}

//}}}
//============================================================================//
// vi: sw=4 ts=4 noexpandtab foldmethod=marker
//============================================================================//
