//============================================================================//
//
// File: OPTION.H - Header for Option class.
//
// Function: Defines the Program Options object.
//
// Copyright (C) 2024, M. McLean.  All Rights Reserved
//
//============================================================================//
//
// History Log
// 
// Ver    Date       What
// 1.1    2024-06-28 Initial version.
// 
//============================================================================//

#ifndef __MM_OPTION_H
#define __MM_OPTION_H

//----------------------------------------------------------------------------//

#include <string.h>
#include <libmm++/libmm++.h>
#include <libmm++/Object.h>
#include <libmm++/Monitor.h>

using namespace std;

//----------------------------------------------------------------------------//
//
// Possible values for Operation.
//
enum OP_Type {
	OP_CREATE,		// Create a new archive [not implemented]
	OP_LIST,		// List contents of archive
	OP_EXTRACT,		// Extract archive
	OP_COMPARE,		// Compare archive to filesystem
	OP_HELP,		// Provide help about program usage
};

#define	MAXFILES	128

//----------------------------------------------------------------------------//

class Option : public Object {
public:
				Option ( int argc, char * argv[] );
				~Option ();
	void		Parse ();
	int			DebugLevel = 0;
	bool		Silent = false;
	bool		Uopt = false;
	bool		Usage = false;
	OP_Type		Operation = OP_HELP;
	char *		Format;
	char *		FileName ( int Pos );
	int			NumFiles () { return FilePtr; };
private:
	int			Argc;
	char **		Argv;
	short		FilePos[MAXFILES];
	short		FilePtr;
	char *		OptPos ( char * Param, int * Pos, char * argv[] );
//	void		ProcessProfile ( char * FileName );

//	static constexpr char Empty[1] = "";
	int			Rubbage;
};

//----------------------------------------------------------------------------//

extern Option * pOption;

//============================================================================//
// vi: sw=4 ts=4 noexpandtab foldmethod=marker
#endif	// __MM_OPTION_H
//============================================================================//
