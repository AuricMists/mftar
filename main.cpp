//============================================================================//
//
// File: MAIN.CPP
//
// Function: Create and manage instance of the application object.
//
// Copyright (C) 2024, Malcolm McLean. All rights reserved.
//
//============================================================================//
//
// Ver    Date       What
// 1.1    2024-06-25 Initial version.
//
//============================================================================//

#include	"app.h"
#include	<cstdio>

char	ProgName[] = STRINGIFY ( PROGRAM ) " Version 1.1 Release 1";
int		Version = 1;
int		Release = 1;
int		Revision = 1;
char	CopyRight[] = {
	"Copyright (C) 2024, Malcolm McLean. All rights reserved." };

//----------------------------------------------------------------------------//

//extern unsigned _stklen = 10192U;

//----------------------------------------------------------------------------//
//
// Run the App
//
//----------------------------------------------------------------------------//

int main ( int argc, char ** argv )
{
	int Status = SUCCESS;
#ifdef DEBUG
	string p("command line = [");
	for ( int i=0; i<argc; i++ ) {
		if (i) {
			p += " ";
		}
		p += argv[i];
	}
	p += "]\n";
	Monitor M ( ProgName, p );
#endif
	try {
		App mftar ( argc, argv );
		//std::cerr << "About to throw exception" << std::endl;
		//throw std::runtime_error("Because you're worth it!");
		mftar.Run ( );
		Status = mftar.Status;
	}
	catch (const exception & e) {
		std::cerr << "Exception: " << e.what() << std::endl;
		Status = FAIL;
	}
#ifdef DEBUG
	M.setResult ( SF ( "%s", (Status == SUCCESS ? "SUCCESS" : "FAIL")) );
#endif
	return Status;
}

//============================================================================//
// vi: sw=4 ts=4 noexpandtab foldmethod=marker
//============================================================================//
