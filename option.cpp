//============================================================================//
//
// File: OPTION.CPP
//
// Function: Encapsulate Program Options.
//
// Copyright (C) 2024, M. McLean. All Rights Reserved
//
//============================================================================//
//
// History Log
// 
// Ver    Date       What
// 1.1    2024-06-28 Initial version.
//
//============================================================================//

#include <iostream>

#include <libmm++/Object.h>

#include "option.h"

//----------------------------------------------------------------------------//

static char Empty[1] = { '\0' };

//----------------------------------------------------------------------------//

Option::Option ( int argc, char * argv[] )
{
	Argc		= argc;
	Argv		= argv;
}

//----------------------------------------------------------------------------//

Option::~Option ()
{
}

//----------------------------------------------------------------------------//

void Option::Parse ()
{
	DebugLevel	= 0;
	Silent		= false;
	Operation	= OP_LIST;
	FilePtr		= 0;

	if ( Argc < 2 ) {
		// No arguements so print out the help text.
		Operation = OP_HELP;
		Status = FAIL;
		return;
	}

	int	Pos = 1;

	while ( Argv[Pos] ) {
		if ( *Argv[Pos] != '-' && *Argv[Pos] != '/' ) {
			if ( FilePtr >= MAXFILES ) {
				//SetError ( ARG_ERROR, string("Too many filenames present.") );
				throw std::runtime_error("Too many filenames present.");
				break;
			}
			FilePos[FilePtr++] = Pos;
		} else {
			char * pVal = Argv[Pos] + 1;

			switch ( *pVal | 0x20 ) {
			case 'c':		// create the archive
				Operation = OP_CREATE;
				break;

			case 'f':		// Set file format
				Format = OptPos ( ++pVal, &Pos, Argv );
				break;

			case 'h':		// Print helpful message and exit
			case '?':
				Operation = OP_HELP;
				return;

			case 'm':		// Enable monitoring.
				DebugLevel = atoi ( OptPos ( ++pVal, &Pos, Argv ) );
				break;

			case 's':		// Set default number of lines.
				Silent = true;
				break;

			case 't':		// list the archive contents
				Operation = OP_LIST;
				break;

			case 'u':		// List in UNIX style
				Uopt = true;
				break;

			case 'v':		// Print version number and exit.
				extern char	ProgName[];
				printf ( "%s\n", ProgName );
				exit ( 0 );
				break;

			case 'x':		// extract the archive
				Operation = OP_EXTRACT;
				break;

			case '#':		// Place holder for more complex options
				pVal = OptPos ( ++pVal, &Pos, Argv );
				switch ( *pVal | 0x20 ) {
				case 'm':	// Set m
					Rubbage = OP_COMPARE;
					break;
				default:
					Rubbage = OP_HELP;
				}
				break;

			default:
				printf ( "Unknown option -%c.\n", *pVal );
				break;
			}
		}
		Pos++;
//		if ( ErrorOccurred ) {
//			break;
//		}
	}
	if ( FilePtr == 0 ) {
		//SetError ( ARG_ERROR, string("Filename not present.") );
		throw std::runtime_error("Filename not present.");
	}
	if ( DebugLevel > 1 ) {
		printf ( "DebugLevel = %d - hit key to continue.\n", DebugLevel );
//		GetKey ();
	}
	return;
}

//----------------------------------------------------------------------------//

char * Option::FileName ( int Pos )
{
	if ( Pos >= FilePtr ) return (char *)Empty;
	return Argv[FilePos[Pos]];
}

//----------------------------------------------------------------------------//

char * Option::OptPos ( char * Param, int * Pos, char * argv[] )
{
	if ( *Param ) return Param;
	return argv[++(*Pos)];
}

//============================================================================//
// vi: sw=4 ts=4 noexpandtab foldmethod=marker
//============================================================================//

