//============================================================================//
//
// File: APP.CPP
//
// Function: Implements the main Application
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
// #includes {{{
//----------------------------------------------------------------------------//

// It is important to keep these system headers before the Cromemco headers
// and the local/mmlib ones after.
//
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// So that Cromemco's macros.h will work properly
//#undef min
//#undef max
#undef isdigit
#undef islower
#undef isupper
#undef isspace
#undef isalpha
#undef toupper
#undef tolower
#undef devnum
#undef major
#undef minor
#undef port
#undef setlev
#undef ERR
#undef EOF
#undef NULL
#undef vtop

#include "macros.h"
#include "jsysequ.h"

#include <libmm++/String.h>

#include "app.h"

//----------------------------------------------------------------------------//
//}}}
// Globals {{{*/
//----------------------------------------------------------------------------//

const char	cmd[] = STRINGIFY ( PROGRAM );

//----------------------------------------------------------------------------//
//}}}
// Manual Entry {{{
//----------------------------------------------------------------------------//
/*
3.44 The Ftar Utility

utility:		FTAR
purpose:		Creates and retrieves file archives.

user access :	all users

summary:		ftar options archive [file-list]

arguments:		archive name
				optional filenames

options:		exactly one of the following per command:

				-c create files on new archive
				-t list files on archive
				-x extract files from archive
				-y compare files from archive

				other options

				-d update the time dumped for each processed file
				-i get list of files from stdin
				-u use Unix compatible Tar format
				-v list the names of files processed
				-w wait for confirmation before processing
				-r turn on Read-after-write on block device
				-n turn off Read-after-write on block device
				-k # archive size in kilobytes
				-b # buffer size in kilobytes
				-s # number of volumes to skip

Description

The Ftar utility can create a file archive, retrieve files from an archive, or list the contents of an archive. An archive can be written to, or read from, any device or file. Before using Ftar to back up files onto a device, the device must be initialized.

The first argument is the archive file (or device) name. If the first argument is "-", the standard input (or standard output) can be used to "pipe" data to and from an archive. The remaining arguments are the names of files and directories to be read or written. If a directory name is specified, all the files in the directory are transferred (recursively).

Archives created by the Tar utility cannot be restored with Ftar.

Options

One of the following for each Ftar command:

-c	Creates a new archive of the named files, device files, and/or
	directories. Any existing data in the archive is overwritten.

-t	Lists the named files, device files, and/or directories in the
	archive. If no names are specified, the entire archive is listed.

-x	Copies the named files, device files, and/or directories in
	the archive to the current directory ( unless the extracted files
	are governed by absolute pathnames). The owner, modification time,
	and access privileges are restored. If no file arguments are given,
	the entire archive is extracted. If there are multiple files of the
	same name, the last one overwrites all of the previous.

-y	Similar to the -x option, except that the named files,
	device files, and/or directories are compared with the identically
	named files in the current directory. Any differences are reported.

Other options

The -d option updates the time dumped for each file written by Ftar; the dump time is useful for selective Ftar operations (refer to the last example).

The -i option accepts filenames from the standard input (until a CONTROL-Z is encountered) and writes the files to an Ftar archive. The explicitly listed files are processed first.

The -u option prevents writing of device files and directories to an archive (to conform to the UNIX Tar utility). During restore, directories are generated as needed.

The -v option lists each file as it is processed . When used with the -t option , a fuller description of the file is given.

The -w option prompts for confirmation before processing each file. Enter "y" or "Y" to confirm the action ; any other response cancels the action.

The -r option can be used on a block device to turn the Read-after-write mode ON for the duration of Ftar. The mode is restored to old value when Ftar terminates . If neither the -r or -n option is used, the current mode setting is used.

The -n option can be used on a block device to turn the Read-after-write mode OFF for the duration of Ftar. The mode is restored to the old value when Ftar terminates . If neither the -r or -n option is used, the current mode setting is used.

The -k option, followed by a number expressed in 1-kilobyte units, limits the archive to the specified size. The -k option works in all cases, but is necessary only for nine track tapes (sizes of standard peripherals are known to Ftar).

The -b option, followed by a number expressed in 1-kilobyte units, defines the size of the Ftar buffer.  The -b option is ignored unless the buffer size specified is larger than the one calculated by Ftar.

The -s option can be used to restart an Ftar -c run in case Ftar was aborted due to a malfunction (e.g.  the tenth floppy turned out to be uninitialized). With the -s option, Ftar will pretend it is writing information to a multi-volume device, but no actual writing will take place. After the specified number of volumes has been skipped, normal writing will resume. Note that the results will be incorrect if the source files have changed in between.

Notes

With the -t, -x, or -y options, directories are extracted, listed, or compared with all their descendent directories. When extracting a subtree, all directories above the one being extracted must exist prior to calling Ftar.

The Ftar utility permits multiple-volume archives if the archive is written to (or read from) a block device. On Cflop devices (non-uniform floppy disks), archives start at block 1; on Stdc devices (hard disks), archives start at block 20. On all other devices, archives start at block 0. There is no Ftar label, so there is no need to first create an empty archive. The only requirement is that the device must be initialized.

Except for Cflop and Stdc devices, archives written directly to a device are the same as archives piped into the Rcopy utility. For Cflop and Stdc devices, Rcopy must be told where to start writing.  However, pipes cannot be used with multiple-volume archives.

Some filenames in archives created by UNIX may be illegal under Cromix-Plus. Cromix-Plus truncates filenames over 24 characters, and may create duplicate filenames in the process. To prevent Ftar from overwriting such files, each file must be extracted separately (using its full name) and renamed. The Ftar utility also converts upper case characters to lower case, and all illegal characters (e.g. -, [, ], etc.) to the "$" character.

Examples

To view the progress of directory backups to a new archive of one or more small floppy disks:

	ftar -cv /dev/sfdc directory_names

To view the progress of file backup to a new archive on floppy tape:

	ftar -cv /dev/ftcd filel file2 ...

To extract all files from the archive on a floppy tape:

	ftar -xv /dev/ftcd

To compare files in the archive on a floppy tape with existing files:

	ftar -yv /dev/ftcd

To list the contents of a tape archive in long form:

	ftar -tv /dev/tpl

To write a floppy tape with the file names entered from standard input (or from a pipe):

	ftar -cvi /dev/ftcd

To create a new archive on cartridge tape of all the ordinary files in the "my" directory that have been modified since being transferred (refer to the Scan utility):

	scan my 'type == is_ordin && tmodify >
	tdumped && print(path)' | ftar -divc /dev/ftcd

The example above will not work (all "my" directory files will be copied) unless the -d option was set when the files were first transferred by Ftar.
*/
//----------------------------------------------------------------------------//
//}}}
// App::App (int, char **) {{{
//----------------------------------------------------------------------------//

App::App (int argc, char *argv[])
{
	Argc = argc;
	Argv = argv;

	//throw std::runtime_error("Because I'm worth it!");
	// Create the command line parser.
	pOption = new Option ( argc, argv );
	//throw std::runtime_error("Because It's worth it!");
}

//----------------------------------------------------------------------------//
// }}}
// App::~App () {{{
//----------------------------------------------------------------------------//

App::~App ()
{
#ifdef DEBUG
	Monitor M ( "App::~App", "()\n" );
#endif
	if ( pOption ) {
#ifdef DEBUG
		M.log ( SF ( "About to delete pOption %08x\n", pOption ) );
#endif
		delete pOption;
	}
	// Check for & delete pArchive here since its scope went outside
	// its constructor (DiskSelector).
	if ( pArchive ) {
#ifdef DEBUG
		M.log ( SF ( "About to delete pArchive %08x\n", pArchive ) );
#endif
		delete pArchive;
	}
#ifdef DEBUG
	M.log ( "Done\n" );
#endif
}

//----------------------------------------------------------------------------//
// }}}
// App::Run () {{{
//----------------------------------------------------------------------------//

void App::Run ()
{
#ifdef DEBUG
	Monitor M ( "App::Run", "()\n" );
	list_args();
#endif
	//throw std::runtime_error("Because she's worth it!");

	pOption->Parse();
	Status = pOption->Status;

	// open each image in turn and concatenate them
	switch ( pOption->Operation ) {
	case OP_HELP:
		fprintf ( stderr,"Usage: %s -t|-x [-svh?] disk-image\n", cmd );
		break;

	case OP_CREATE:
	case OP_COMPARE:
		std::cout << "Not yet implemented." << std::endl;
		break;

	case OP_EXTRACT:
	case OP_LIST:
		open_archive ();
		read_archive ( pOption->Operation );
		break;

	}
}
//----------------------------------------------------------------------------//
// }}}
// App::open_archive () {{{
//----------------------------------------------------------------------------//

void App::open_archive ()
{
#ifdef DEBUG
	Monitor M ( "App::open_archive", "()\n" );
#endif
	// FileName(0) is the archive, the rest are the [file-list] arguments
	// Find out what type of disk we are using and select it
	DiskSelector disk ( pOption->FileName(0) );

	// then bind it to the app before the selector goes out of scope
	pArchive = disk.getDiskImage ();

	// Now we can open it and proceed
	pArchive->open ( pOption->FileName(0), std::ios::in | std::ios::binary );
}
//----------------------------------------------------------------------------//
// }}}
// App::read_archive ( enum OP_Type op ) {{{
//----------------------------------------------------------------------------//

void App::read_archive ( enum OP_Type op )
{
#ifdef DEBUG
	Monitor M ( "App::read_archive", SF ( "(%d)\n", op ) );
#endif
	thead	t_head;
	thead *	th = &t_head;
	tbuf *	tb;
	unsigned long csum;

	size_t blockNumber = 0;
	if ( pArchive->getFamily () == DF_CROMEMCO ) {
		// Skip over the label block on Cromemco disks,  But should this
		// go into the DiskImage class?  That would make it less generic
		// and more specific to this app, possibly.
		blockNumber++;
	}
	vChar * buff;

	buff = pArchive->readLogicalBlock ( blockNumber );

	while ( buff->size() > 0 ) {

		tb = reinterpret_cast<tbuf*>(buff->data());
		if ( !tb->name[0] ) break;

		csum = otol ( tb->chksum );
#ifdef DEBUG
		M.log ( SF ( "Stored checksum = %d\n", csum ) );
#endif
		if ( csum != checksum ( tb ) ) {
#ifdef DEBUG
			M.log ( "Checksum error\n" );
#endif
			throw std::runtime_error("Checksum error");
		}

		decode ( tb, th );

		if ( op == OP_LIST || !pOption->Silent ) {
			list_entry ( th );
		}

		switch ( pOption->Operation ) {
		case OP_LIST:
			if (th->link) {
				blockNumber++;
			} else {
				blockNumber += BLOCKS ( th->size ) + 1;
			}
			break;

		case OP_EXTRACT:
			if (th->link) {
				filesystem::create_symlink ( th->name, th->link );
				blockNumber++;
			} else {
				extract_entry ( th, ++blockNumber );
				blockNumber += BLOCKS ( th->size );
			}
			break;

		default:
			throw std::runtime_error("Illegal operation for read_archive()");
		}
		buff = pArchive->readLogicalBlock ( blockNumber );
	}
}

//----------------------------------------------------------------------------//
//}}}
// App::list_entry ( thead * th ) {{{
//----------------------------------------------------------------------------//

void App::list_entry ( thead * th )
{
	static char sf1[] = "%11ld %c ";
	static char sf2[] = "%5ld:%-5ld %c ";
	switch (th->flag) {
	case FTAR(is_ordin):
		cout << SF (sf1, th->size, ' ');
		break;
	case FTAR(is_direct):
		cout << SF (sf1, th->size, 'D');
		break;
	case FTAR(is_char):
		cout << SF (sf2, major(th->devno), minor(th->devno), 'C');
		break;
	case FTAR(is_block):
		cout << SF (sf2, major(th->devno), minor(th->devno), 'B');
		break;
	}
	cout << th->name;
	if (th->link)
		cout << " --> " << th->link;
	cout << "\n";
	if (false) {
		std::cout << (th->owner & 04 ? 'r' : '-');
		std::cout << (th->owner & 02 ? 'w' : '-');
		std::cout << (th->owner & 01 ? 'x' : '-');
		std::cout << (th->group & 04 ? 'r' : '-');
		std::cout << (th->group & 02 ? 'w' : '-');
		std::cout << (th->group & 01 ? 'x' : '-');
		std::cout << (th->other & 04 ? 'r' : '-');
		std::cout << (th->other & 02 ? 'w' : '-');
		std::cout << (th->other & 01 ? 'x' : '-');
		std::cout << ' ';
	}

}

//----------------------------------------------------------------------------//
//}}}
// App::extract_entry ( thead * th, int blockNumber ) {{{
//----------------------------------------------------------------------------//

void App::extract_entry ( thead * th, int blockNumber )
{
	switch (th->flag) {
	case FTAR(is_ordin):
		//cout << "Creating file '" << th->name << "' " << BLOCKS ( th->size ) << " blocks.\n";
		extract_file ( th, blockNumber );
		break;
	case FTAR(is_direct):
		//cout << "Creating directory '" << th->name << "' " << BLOCKS ( th->size ) << " blocks.\n";
		filesystem::create_directory ( th->name );
		break;
	case FTAR(is_char):
		cout << "Creating character device '" << th->name << "' " << major(th->devno) << ":" << minor(th->devno) << "\n";
		break;
	case FTAR(is_block):
		cout << "Creating block device '" << th->name << "' " << major(th->devno) << ":" << minor(th->devno) << "\n";
		break;
	}
}

//----------------------------------------------------------------------------//
//}}}
// App::extract_file ( thead * th, int blockNumber ) {{{
//----------------------------------------------------------------------------//

void App::extract_file ( thead * th, int blockNumber )
{
	ofstream File;
	vChar * buff;
	int numBlocks = BLOCKS ( th->size );
	size_t charsRemaining = th->size;
	int charsToWrite;

	File.open ( th->name, std::ios::out | std::ios::binary );
	for ( int i = 0; i < numBlocks; i++ ) {
		buff = pArchive->readLogicalBlock ( blockNumber );
		if ( charsRemaining < blocksize ) {
			charsToWrite = charsRemaining;
		} else {
			charsToWrite = blocksize;
		}
		File.write ( buff->data(), charsToWrite );
		charsRemaining -= blocksize;
		blockNumber++;
	}
	File.close();
}

//----------------------------------------------------------------------------//
//}}}
// App::list_args () {{{
//----------------------------------------------------------------------------//

void App::list_args(void)
{
#ifdef XDEBUG
	// FileName[0] is the archive, the rest are the [file-list] arguments
	int	i = 0;
	printf ("Archive:    %s\n", pOption->FileName(i));
	int nf = pOption->NumFiles();
	while ( ++i < nf ) {
		printf ("File %2d     \"%s\"\n", i, pOption->FileName(i)); 
	}
	printf ("Format:     %s\n", pOption->Format);
	printf ("Operation:  %d\n", pOption->Operation); 
	printf ("Debug:      %d\n", pOption->DebugLevel); 
	printf ("Silent:     %s\n", pOption->Silent?"true":"false"); 
#endif
}

//----------------------------------------------------------------------------//
//}}}
// App::cvbin () {{{
//----------------------------------------------------------------------------//

/************************/
/*						*/
/*	cvbin				*/
/*						*/
/************************/

/*
	Convert given numeric string to an integer.
	Return pointer to the terminating character.
	In case of illegal number return NULL.
*/

char * App::cvbin ( char * p, int * num )
{
	int d = 0, h = 0, neg = 0, hex = 0;
	int c, dig;

	while (isspace(*p)) p++;
	if (*p == '+') p++;
	else if (*p == '-') neg = 1, p++;
	for (dig = 0; ; dig++) {
	    c = tolower(*p);
	    if (isdigit(c)) c -= '0';
	    else if (c >= 'a' && c <= 'f')
		c -= 'a' - 10, hex = 1;
	    else break;
	    d = 10 * d + c;
	    h = 16 * h + c;
	    p++;
	}
	if (dig == 0) return(0);
	if (tolower(*p) == 'h') d = h, p++;
	else if (hex) return(0);
	*num = neg ? -d : d;
	return(p);
}



//----------------------------------------------------------------------------//
//}}}
// App::fill () {{{
//----------------------------------------------------------------------------//

// Cromemco ulib functions missing from C
//
void App::fill (char *dest, size_t length, char c)
{
	while (length-- > 0) *dest++ = c;
}

//----------------------------------------------------------------------------//
//}}}
// App::zap () {{{
//----------------------------------------------------------------------------//

// Cromemco ulib functions missing from C
//
void App::zap (char *dest, int length)
{
	while (length-- > 0) *dest++ = 0;
}

//----------------------------------------------------------------------------//
//}}}
// App::decode () {{{
//----------------------------------------------------------------------------//

/*
	Transform the buffer data to usable information in a thead structure
*/

void App::decode ( tbuf * tb, thead * th )
{
#ifdef DEBUG
	Monitor M ( "App::decode", SF ( "(%08x, %08x)\n", tb, th ) );
	M.align ( "TBuff:\n" );
	M.dump ( (char *)tb, sizeof(tbuf) );
#endif
	zap((char *)th,sizeof(thead));
	modetoac ( otol(tb->mode), &th->stext, &th->owner, &th->group, &th->other );
	th->uid   = otol(tb->uid);
	th->gid   = otol(tb->gid);
	th->size  = otol(tb->size);
	th->mtime = otol(tb->mtime); // + utime(&basetime);

	char * name = tb->name;
	if ( *name == '/' ) {
		name++;
		if (!remove_slash && !pOption->Silent ) {
			cerr << "Warning - Removing leading '/'\n";
		}
		remove_slash = true;
	}
	memcpy(th->name,name,sizeof(th->name));
	if (tb->link[0] == '1')
	    th->link = &tb->link[1];
	if (tb->link[1] == '/')
	    th->link = &tb->link[2];
	if (pOption->Uopt) th->flag = FTAR(is_ordin);
	else switch (th->flag = tb->link[NAMSIZ+1]) {
	case FTAR(is_char):
	case FTAR(is_block):
	    th->devno = otol(tb->devno);
	    break;
	}
#ifdef DEBUG
	M.align ( "THead:\n" );
	M.dump ( (char *)th, sizeof(thead) );
	M.align ( SF ( " Mode: '%s' - (0d%d)\n", tb->mode, otol(tb->mode) ) );
	M.align ( SF ( " Flag: '%d'\n", th->flag ) );
	M.align ( SF ( " stxt: '%d'\n", th->stext ) );
	M.align ( SF ( "  own: '%d'\n", th->owner ) );
	M.align ( SF ( "  grp: '%d'\n", th->group ) );
	M.align ( SF ( "  oth: '%d'\n", th->other ) );
	M.align ( SF ( " Size: '%d' (%d blocks)\n", th->size, BLOCKS(th->size) ) );
	M.align ( SF ( "  UID: '%d' - '%d'\n", otol ( tb->uid ), th->uid ) );
	M.align ( SF ( "  GID: '%d' - '%d'\n", otol ( tb->gid ), th->gid ) );
	M.align ( SF ( "MTime: '%d' - '%d'\n", otol ( tb->mtime ), th->mtime ) );
	M.align ( SF ( "  CRC: '%d'\n", otol ( tb->chksum ) ) );
	M.align ( SF ( " Name: '%s'\n", th->name ) );
	if (th->link)
		M.align ( SF ( " Link: '%s'\n", th->link ) );
#endif
}

//----------------------------------------------------------------------------//
//}}}
// App::checksum ( tbuf * tb ) {{{
//----------------------------------------------------------------------------//

unsigned long App::checksum ( tbuf * tb )
{
	unsigned long i;
	char *p, *q;

	fill(tb->chksum,sizeof(tb->chksum),' ');
	p = (char *) tb, q = p + sizeof(tbuf), i = 0;
	while (p < q) i += *p++;
	return(i);
}

//----------------------------------------------------------------------------//
//}}}
// App::catloct () {{{
//----------------------------------------------------------------------------//

/************************/
/*                      */
/*      catloct         */
/*                      */
/************************/

/*
	Append octal string. Return pointer to zero terminator.
*/

char * App::catloct ( char *dst, unsigned long val, int len )
{
	char *p = (dst += len);

	*p = '\0';
	if (val == 0) *--p = '0', --len;
	while (len && val) {
		*--p = ( val & 07 ) | '0';
		val >>= 3;
		--len;
	}
	while (len) {
		*--p = ' ';
		--len;
	}
	return(dst);
}

//----------------------------------------------------------------------------//
//}}}
// App::otol () {{{
//----------------------------------------------------------------------------//

/************************/
/*                      */
/*      otol            */
/*                      */
/************************/

/*
	Octal string to long conversion
*/

unsigned long App::otol(char *src)
{
	unsigned long result = 0L;

	while (isspace(*src)) ++src;
	while (*src >= '0' && *src < '8') {
	    result = (result << 3) | (*src++ - '0');
	}
	return(result);
}
/*
char * stos(char *src)
{
	char * result;

	while (isspace(*src)) ++src;
	result = src;
	while (*src >= '0' && *src < '8') {
	    *src++;
	}
	*src = '\0'; // Ouch!
	return(result);
}
*/

//----------------------------------------------------------------------------//
//}}}
// App::actomode () {{{
//----------------------------------------------------------------------------//

/************************/
/*                      */
/*      actomode        */
/*                      */
/************************/

/*
	Convert access privileges to mode number
*/

unsigned long App::actomode ( int stext, int owner, int group, int other )
{
	unsigned long mode;

	if (pOption->Uopt)
	    mode = stext<<9 | ctou(owner)<<6 | ctou(group)<<3 | ctou(other);
	else
	    mode = stext<<12 | owner<<8 | group<<4 | other;
	return(mode);
}

//----------------------------------------------------------------------------//
//}}}
// App::modetoac () {{{
//----------------------------------------------------------------------------//

/************************/
/*                      */
/*      modetoac        */
/*                      */
/************************/

/*
	Convert mode number to access privileges
*/

void App::modetoac( unsigned long mode,int *stext, int *owner, int *group, int *other)
{
	// mode = '  bbb bbb bbb bbb'
	if (pOption->Uopt) {
		//std::cout << "+Uopt:\n";
	    *stext =      mode>>9 & 01;
	    *owner = utoc(mode>>6 & 07);
	    *group = utoc(mode>>3 & 07);
	    *other = utoc(mode    & 07);
	}
	else {
		//std::cout << "-Uopt:\n";
	    *stext = mode>>12& 0x1;
	    *owner = mode>>8 & 0xf;
	    *group = mode>>4 & 0xf;
	    *other = mode    & 0xf;
	}
}


//----------------------------------------------------------------------------//
//}}}
// App::ctou () {{{
//----------------------------------------------------------------------------//

/************************/
/*                      */
/*      ctou            */
/*                      */
/************************/

/*
	Cromix to Unix access conversion
*/

int App::ctou ( int cacc )
{
	int result;

	result = 0;
	if (cacc & ac_read) result |= 04;
	if (cacc & (ac_writ|ac_apnd)) result |= 02;
	if (cacc & ac_exec) result |= 01;
	return(result);
}


//----------------------------------------------------------------------------//
//}}}
// App::utoc () {{{
//----------------------------------------------------------------------------//

/************************/
/*                      */
/*      utoc            */
/*                      */
/************************/

/*
	Unix to Cromix access conversion
*/

int App::utoc ( int uacc )
{
	static char _utoc[] = {
		/* --- */       0                              ,
		/* --x */                               ac_exec,
		/* -w- */               ac_writ|ac_apnd        ,
		/* -wx */               ac_writ|ac_apnd|ac_exec,
		/* r-- */       ac_read                        ,
		/* r-x */       ac_read|                ac_exec,
		/* rw- */       ac_read|ac_writ|ac_apnd        ,
		/* rwx */       ac_read|ac_writ|ac_apnd|ac_exec,
	};

	return(_utoc[uacc]);
}


//----------------------------------------------------------------------------//
//}}}
// redundant code to avoid compiler warnings {{{
//----------------------------------------------------------------------------//

// Avoid compiler warnings
/*
static void t ( void )
{
	char c[8];
	tbuf tb;
	thead th;
	int i;

	App::decode ( &tb, &th );
	catloct ( c, 22, 7 );
	i = actomode ( i, i, i, i );
	t(); // Recurse to infinity...........

}
*/
//----------------------------------------------------------------------------//
//}}}
// VA List Example {{{
//----------------------------------------------------------------------------//

/*
// Example of how to use va_lists
#include <stdarg.h>

// minprintf: minimal printf with variable argument list
void minprintf(char *fmt, ...)
{
	va_list ap; // points to each unnamed arg in turn
	char *p, *sval;
	int ival;
	double dval;

	va_start(ap, fmt); // make ap point to 1st unnamed arg
	for (p = fmt; *p; p++) {
		if (*p != '%') {
			putchar(*p);
			continue;
		}
		switch (*++p) {
		case 'd':
			ival = va_arg(ap, int);
			printf("%d", ival);
			break;
		case 'f':
			dval = va_arg(ap, double);
			printf("%f", dval);
			break;
		case 's':
			for (sval = va_arg(ap, char *); *sval; sval++)
				putchar(*sval);
			break;
		default:
			putchar(*p);
			break;
		}
	}
	va_end(ap); // clean up when done
}
*/
//----------------------------------------------------------------------------//
//}}}
//============================================================================//
// vi: sw=4 ts=4 noexpandtab foldmethod=marker
//============================================================================//
