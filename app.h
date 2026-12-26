//============================================================================//
// File: APP.H
//
// Function: Defines the Application class.
//
// Copyright (C) 2024, Malcolm McLean. All rights reserved.
//
//============================================================================//
//
// History Log
//
// Ver		Date		What
// 1.1		2024-06-25	Initial version.
//
//============================================================================//

#ifndef	__MM_APP_H
#define	__MM_APP_H
// #includes {{{

#include <filesystem>
#include <libmm++/libmm++.h>
#include <libmm++/Object.h>
#include <libmm++/Monitor.h>

#include "dsk_sel.h"
#include "dsk_img.h"
#include "cro_dsk_img.h"
#include "uni_dsk_img.h"
#include "option.h"

using namespace std;

//----------------------------------------------------------------------------//
// }}}
// Definitions and declarations {{{

#define	BIT(x)		(1<<(x))
#define	OPMASK		(BIT(op_read)|BIT(op_write)|BIT(op_append)|BIT(op_rdwr))

#define	NAMSIZ	100                 // Length of Ftar name
#define	FTAR(x)	((x) + '0')         // Value of link[NAMSIZ+1]

//----------------------------------------------------------------------------//
typedef struct _tbuf {
	char		name[NAMSIZ];   // Path name
	char		mode[8];        // Unix-like access
	char		uid[8];         // User ID
	char		gid[8];         // Group ID
	char		size[12];       // File size
	char		mtime[12];      // Time modified
	char		chksum[8];      // Checksum
	char		link[NAMSIZ+2]; // Link flag + Link name + File type
	char		devno[8];       // Device number for device files
	char		unused[246];	// To bring the size up to 512 bytes
} tbuf;

typedef struct _thead {
	int				flag;           // Record type
	int				stext;          // Shared text
	int				owner;          // Owner access
	int				group;          // Group access
	int				other;          // Other access
	int				uid;            // User ID
	int				gid;            // User ID
	long			size;           // File size
	unsigned long	mtime;          // Modify time
	char			name[NAMSIZ];   // File path name
	char			*link;          // Link name
	unsigned		devno;          // Device number
} thead;

//----------------------------------------------------------------------------//
// }}}
// Class Definition {{{

//============================================================================//
//
// Class: App
//
// Responsibilities:
//  Perform the main tasks of the app.
//
//============================================================================//

class App : public Object {
public:
					App ( int argc, char * argv[] );
					~App ();
	void			Run ();

private:
	void			open_archive ();
	void			read_archive ( enum OP_Type op );
	void			list_entry ( thead * th );
	void			extract_entry ( thead * th, int blockNumber );
	void			extract_file ( thead * th, int blockNumber );
	void			list_args ( void );
	char *			cvbin ( char * p, int * num );
	void			fill ( char *dest, size_t length, char c );
	void			zap ( char *dest, int length );
	void			decode ( tbuf * tb, thead * th );

	unsigned long	checksum ( tbuf * tb );
	char *			catloct ( char *dst, unsigned long val, int len );
	unsigned long	otol ( char *src );
	unsigned long	actomode ( int stext, int owner, int group, int other );
	void			modetoac ( unsigned long mode,int *stext, int *owner, int *group, int *other );
	int				ctou ( int cacc );
	int				utoc ( int uacc );

	Option *		pOption = 0;
	DiskImage *		pArchive = 0;
	int				Argc;
	char **			Argv;
	bool			remove_slash = false;
};

// }}}
#endif	// __MM_APP_H
//============================================================================//
// vi: sw=4 ts=4 noexpandtab foldmethod=marker
//============================================================================//
