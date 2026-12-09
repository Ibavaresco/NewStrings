/*============================================================================*/
/*  -
    Copyright (c) 1990 The Regents of the University of California.
    All rights reserved.

    Redistribution and use in source and binary forms are permitted
    provided that the above copyright notice and this paragraph are
    duplicated in all such forms and that any documentation,
    advertising materials, and other materials related to such
    distribution and use acknowledge that the software was developed
    by the University of California, Berkeley.  The name of the
    University may not be used to endorse or promote products derived
    from this software without specific prior written permission.
    THIS SOFTWARE IS PROVIDED ``AS IS'' AND WITHOUT ANY EXPRESS OR
    IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
    WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
*/

/*
    FUNCTION
    <<vfscanf>>, <<vscanf>>, <<vsscanf>>---format argument list

    INDEX
	vfscanf
    INDEX
	_vfscanf_r
    INDEX
	vscanf
    INDEX
	_vscanf_r
    INDEX
	vsscanf
    INDEX
	_vsscanf_r

    SYNOPSIS
	#include <stdio.h>
	#include <stdarg.h>
	int vscanf(const char *<[fmt]>, va_list <[list]>);
	int vfscanf(FILE *<[fp]>, const char *<[fmt]>, va_list <[list]>);
	int vsscanf(const char *<[str]>, const char *<[fmt]>, va_list <[list]>);

	int _vscanf_r(struct _reent *<[reent]>, const char *<[fmt]>,
                       va_list <[list]>);
	int _vfscanf_r(struct _reent *<[reent]>, FILE *<[fp]>, const char *<[fmt]>,
                       va_list <[list]>);
	int _vsscanf_r(struct _reent *<[reent]>, const char *<[str]>,
                       const char *<[fmt]>, va_list <[list]>);

    DESCRIPTION
    <<vscanf>>, <<vfscanf>>, and <<vsscanf>> are (respectively) variants
    of <<scanf>>, <<fscanf>>, and <<sscanf>>.  They differ only in
    allowing their caller to pass the variable argument list as a
    <<va_list>> object (initialized by <<va_start>>) rather than
    directly accepting a variable number of arguments.

    RETURNS
    The return values are consistent with the corresponding functions:
    <<vscanf>> returns the number of input fields successfully scanned,
    converted, and stored; the return value does not include scanned
    fields which were not stored.

    If <<vscanf>> attempts to read at end-of-file, the return value
    is <<EOF>>.

    If no fields were stored, the return value is <<0>>.

    The routines <<_vscanf_r>>, <<_vfscanf_f>>, and <<_vsscanf_r>> are
    reentrant versions which take an additional first parameter which points to the
    reentrancy structure.

    PORTABILITY
    These are GNU extensions.

    Supporting OS subroutines required:
*/
/*============================================================================*/
#include "s_string.h"
/*============================================================================*/
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <string.h>
#include <stdarg.h>
#include <errno.h>
/*============================================================================*/
#define FLOATING_POINT

#define _LONG_DOUBLE long double
/*============================================================================*/
#ifdef FLOATING_POINT
#include <math.h>
#include <float.h>
#include <locale.h>

/*  Currently a test is made to see if long double processing is warranted.
    This could be changed in the future should the _ldtoa_r code be
    preferred over _dtoa_r.  */
#define _NO_LONGDBL
#if defined _WANT_IO_LONG_DOUBLE && (LDBL_MANT_DIG > DBL_MANT_DIG)
#undef _NO_LONGDBL
#endif
/*============================================================================*/
/*#include "floatio.h"*/
/*============================================================================*/
/*
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms are permitted
 * provided that the above copyright notice and this paragraph are
 * duplicated in all such forms and that any documentation,
 * advertising materials, and other materials related to such
 * distribution and use acknowledge that the software was developed
 * by the University of California, Berkeley.  The name of the
 * University may not be used to endorse or promote products derived
 * from this software without specific prior written permission.
 * THIS SOFTWARE IS PROVIDED ``AS IS'' AND WITHOUT ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
 *
 *	%W% (Berkeley) %G%
 */

/*
 * Floating point scanf/printf (input/output) definitions.
 */

#ifdef _NO_LONGDBL
/* 11-bit exponent (VAX G floating point) is 308 decimal digits */
#define	MAXEXP	   308
#else  /* !_NO_LONGDBL */
/* 15-bit exponent (Intel extended floating point) is 4932 decimal digits */
#define MAXEXP    4932
#endif /* !_NO_LONGDBL */
/* 128 bit fraction takes up 39 decimal digits; max reasonable precision */
#define	MAXFRACT	39
/*============================================================================*/
#define BUF (MAXEXP+MAXFRACT+MB_LEN_MAX+2) /* decimal point + sign + NUL */

/*  An upper bound for how long a long prints in decimal.  4 / 13 approximates
    log (2).  Add one char for roundoff compensation and one for the sign.  */
#define MAX_LONG_LEN ((CHAR_BIT * sizeof (long)  - 1) * 4 / 13 + 2)
#else
#define	BUF	40
#endif
/*============================================================================*/
#define _NO_LONGLONG
#if defined _WANT_IO_LONG_LONG \
	&& (defined __GNUC__ || __STDC_VERSION__ >= 199901L)
# undef _NO_LONGLONG
#endif
/*============================================================================*/
/*
	Flags used during conversion.
*/
/*============================================================================*/
#define	LONG		0x01	/* l: long or double */
#define	LONGDBL		0x02	/* L/ll: long double or long long */
#define	SHORT		0x04	/* h: short */
#define CHAR		0x08	/* hh: 8 bit integer */
#define	SUPPRESS	0x10	/* suppress assignment */
#define	POINTER		0x20	/* weird %p pointer (`fake hex') */
#define	NOSKIP		0x40	/* do not skip blanks */
#define	MALLOC 		0x80	/* handle 'm' modifier */

/*
    The following are used in numeric conversions only:
    SIGNOK, NDIGITS, DPTOK, and EXPOK are for floating point;
    SIGNOK, NDIGITS, PFXOK, and NZDIGITS are for integral.
*/

#define	SIGNOK		0x80	/* +/- is (still) legal */
#define	NDIGITS		0x100	/* no digits detected */

#define	DPTOK		0x200	/* (float) decimal point is still legal */
#define	EXPOK		0x400	/* (float) exponent (e+3, etc) still legal */

#define	PFXOK		0x200	/* 0x prefix is (still) legal */
#define	NZDIGITS	0x400	/* no zero digits detected */
#define	NNZDIGITS	0x800	/* no non-zero digits detected */

/*
    Conversion types.
*/

#define	CT_CHAR		0	/* %c conversion */
#define	CT_CCL		1	/* %[...] conversion */
#define	CT_STRING	2	/* %s conversion */
#define	CT_INT		3	/* integer, i.e., strtol or strtoul */
#define	CT_FLOAT	4	/* floating, i.e., strtod */
#define CT_S_STRING	5	/* %S conversion (s_string) */
#define	CT_S_CCL	6	/* %{...} conversion (s_string) */

#define u_char unsigned char
#define u_long unsigned long

#ifndef _NO_LONGLONG
typedef unsigned long long u_long_long;
#endif
/*============================================================================*/
/*
	vfscanf
*/
/*============================================================================*/
typedef struct
	{
	unsigned char	*_p;		/* current position in (some) buffer */
	ssize_t			_r;			/* read space left for getc() */
	ssize_t			_nread;
	} fake_file_t;
/*============================================================================*/
#define BufferEmpty ( fp->_r <= 0 )
/*============================================================================*/
#if 0
/*============================================================================*/
/*  When dealing with the sscanf family, we don't want to use the
    regular ungetc which will drag in file I/O items we don't need.
    So, we create our own trimmed-down version.  */
/*============================================================================*/
/*
    Fill in the given table from the scanset at the given format
    (just after `[').  Return a pointer to the character past the
    closing `]'.  The table has a 1 wherever characters should be
    considered part of the scanset.
*/
/*============================================================================*/
u_char *__sccl( char *tab, u_char *fmt, char open, char close )
	{
	register int c, n, v;

	/* first `clear' the whole table */
	c = *fmt++;			/* first char hat => negated scanset */
	if( c == '^' )
		{
		v = 1;			/* default => accept */
		c = *fmt++;		/* get new first char */
		}
	else
		v = 0;			/* default => reject */
	/* should probably use memset here */
	for( n = 0; n < 256; n++ )
		tab[n] = v;
	if( c == 0 )
		return fmt - 1;		/* format ended before closing ] */

	/*
	    Now set the entries corresponding to the actual scanset to the
	    opposite of the above.

	    The first character may be ']' (or '-') without being special; the
	    last character may be '-'.
	*/

	v = 1 - v;
	for( ;; )
		{
		tab[c] = v;		/* take character c */
doswitch:
		n = *fmt++;		/* and examine the next */
		switch( n )
			{

			case 0:		/* format ended too soon */
				return fmt - 1;

			case '-':
				/*
				    A scanset of the form [01+-] is defined as `the digit 0, the
				    digit 1, the character +, the character -', but the effect of a
				    scanset such as [a-zA-Z0-9] is implementation defined.  The V7
				    Unix scanf treats `a-z' as `the letters a through z', but treats
				    `a-a' as `the letter a, the character -, and the letter a'.

				    For compatibility, the `-' is not considerd to define a range if
				    the character following it is either a close bracket (required by
				    ANSI) or is not numerically greater than the character we just
				    stored in the table (c).
				*/
				n = *fmt;
				if( n == close || n < c )
					{
					c = '-';
					break;		/* resume the for(;;) */
					}
				fmt++;
				do
					{
					/* fill in the range */
					tab[++c] = v;
					}
				while( c < n );
#if 1			/* XXX another disgusting compatibility hack */
				/*
				    Alas, the V7 Unix scanf also treats formats such
				    as [a-c-e] as `the letters a through e'. This too
				    is permitted by the standard....
				*/
				goto doswitch;
#else
				c = *fmt++;
				if( c == 0 )
					return fmt - 1;
				if( c == close )
					return fmt;
#endif

				break;

			default:		/* just another character */
				if( n == close )
					return fmt;
				c = n;
				break;
			}
		}
	/* NOTREACHED */
	}
/*============================================================================*/
#else
/*============================================================================*/
/*

[]...]				 	]...
[^]...]				~	]...
[^^]				 	^
[^^^]				~	^
[...^...]			 	...^...
[...[...]			 	...[...
[^...]				~	...
[...]				 	...
[...a-e...]			 	...abcde...
[...e-a...]			 	...e-a...
[-...]					-...
[...-]				 	...-
*/
/*============================================================================*/
const unsigned char *__sccl( char *tab, const unsigned char *fmt, char open, char close )
	{
	int		Negated	= 0;
	char	Previous	= '\0';

	memset( tab, 0x00, 256 );

#if 0
	if( *fmt != open )
		return;
	++fmt;
#endif

	/* The first character is ']'... */
	if( *fmt == open )
		/* ...so it belongs to the set. */
		tab[(unsigned)close] = close, ++fmt, Previous = close;
	/* The first character is '^'... */
	else if( *fmt == '^' )
		{
		/* ...most probably the set is negated. */
		Negated = 1;
		++fmt;
		/* The second character is ']'... */
		if( *fmt == close )
			/* ...so the set really is negated and ']' is excluded from it
			  (sounds confusing, it is included now to be negated at the end). */
			tab[(unsigned)close] = close, ++fmt, Previous = close;
		/* The second character is '^'... */
		else if( *fmt == '^' )
			{
			/* ...so the '^' is in the set... */
			tab['^'] = '^';
			/* ...and the first '^' does not mean negation, it is an escape character. */
			Negated = 0;
			++fmt;
			Previous = '^';
			/* The third character is ']'... */
			if( *fmt == close )
				/* ...so the set contains just the '^'. */
				return ++fmt;
			/* The third character is another '^'... */
			else if( *fmt == '^' )
				/* ...so the set is negated. */
				Negated	= 1, fmt++;
			}
		}

	while( *fmt != '\0' && *fmt != close )
		{
		/* A dash may be specifying a range of characters... */
		if( *fmt == '-' )
			{
			/* ...skip the dash and get the next character. */
			++fmt;
			/* The dash is the last character of the set... */
			if( *fmt == '\0' || *fmt == close )
				/* ...so it only represents itself. */
				Previous = tab['-']	= '-';
			/* The dash is the first character of the set... */
			else if( Previous == '\0' )
				/* ...so it only represents itself. */
				Previous = tab['-']	= '-', ++fmt;
			/* The character after the dash precedes the one before in the ASCII table... */
			else if( (unsigned char)*fmt <= (unsigned char)Previous )
				/* ...so both the dash and the character after it only represent themselves. */
				tab['-'] = '-', Previous = tab[(unsigned)*fmt]	= *fmt, ++fmt;
			/* Here we have a valid range of characters... */
			else
				{
				/* ...fill the range. */
				for( int i = (unsigned)(unsigned char)Previous + 1; i <= (unsigned char)*fmt; i++ )
					tab[i]	= i;
				/* The character after the dash can be a character before a new dash. */
				Previous	= *fmt++;
				}
			}
		/* We have just a normal character... */
		else
			{
			/* ...just add it to the set. */
			Previous	= tab[(unsigned)(unsigned char)*fmt] = *fmt;
			/* Skip to the next character. */
			++fmt;
			}
		}

	/* The set ended in the normal way, that is, with a ']'... */
	if( *fmt == close )
		/* ...let's skip it. */
		++fmt;

	/* The set is negated... */
	if( Negated )
		/* Let's invert the value of every element (except for '\0' that can never be accepted. */
		for( int i = 1; i < 256; i++ )
			tab[i]	= tab[i] == '\0' ? i : '\0';

	return fmt;
	}
/*============================================================================*/
#endif
/*============================================================================*/
static int _ungetc_r( int c, fake_file_t *fp )
	{
	if( fp->_nread > 0 )
		{
		fp->_nread--;
		fp->_p--;
		fp->_r++;
		}

	return c;
	}
/*============================================================================*/
static inline int __attribute__((always_inline)) __srefill_r( fake_file_t * fp )
	{
	return 0;
	}
/*============================================================================*/
static size_t _fread_r( void *buf, size_t size, size_t count, fake_file_t *fp )
	{
	size_t	Len;

	if( size == 0 || count == 0 || fp->_r <= 0 )
		return 0;

	Len	= size * count;

	if( Len > fp->_r )
		{
		count	= fp->_r / size;
		Len		= count * size;
		}

	memcpy( buf, fp->_p, Len );
	fp->_p	   += Len;
	fp->_nread += Len;
	fp->_r	   -= Len;

	return count;
	}
/*============================================================================*/
int vspsscanf( const char *str, ssize_t *start, const char *fmt0, va_list ap )
	{
	fake_file_t			ffp;

	fake_file_t			*fp		= &ffp;
	register u_char		*fmt	= (u_char*)fmt0;
	register int		c;							/* character from format, or conversion */
	register size_t		width;						/* field width, or 0 */
	register char		*p;							/* points into all kinds of strings */
	register int		n;							/* handy integer */
	register int		flags;						/* flags as defined above */
	register char		*p0;						/* saves original value of p when necessary */
	int					nassigned;					/* number of fields assigned */
	int					nread;						/* number of characters consumed from fp */
	int					base	= 0;				/* base argument to strtol/strtoul */
	int					nbytes	= 1;				/* number of bytes read from fmt string */
	wchar_t				wc;							/* wchar to use to read format string */
	u_long (*ccfn)( const char*, char**, int ) = 0;	/* conversion function (strtol/strtoul) */
	char				ccltab[256];				/* character class table for %[...] */
	char				buf[BUF];					/* buffer for numeric conversions */
	unsigned char		*lptr;          			/* literal pointer */

	short				*sp;
	int					*ip;
#ifdef FLOATING_POINT
	float				*flp;
	_LONG_DOUBLE		*ldp;
	double				*dp;
#endif
	long				*lp;
#ifndef _NO_LONGLONG
	long long			*llp;
#endif

	/* `basefix' is used to avoid `if' tests in the integer scanner */
	static const short	basefix[17] =
		{10, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};

	/* Macro to support positional arguments */
# define GET_ARG(n, ap, type) (va_arg (ap, type))

	if( str == NULL || fmt0 == NULL )
		return EOF;

	ffp._p		= (unsigned char*)str;
	ffp._r		= strlen( str );
	ffp._nread	= 0;

	nassigned	= 0;
	nread		= 0;

	for( ;; )
		{
		wc		= *fmt;
		fmt	   += nbytes;

		if( wc == 0 )
			goto all_done;
		if( nbytes == 1 && isspace( wc ))
			{
			for( ;; )
				{
				if( BufferEmpty || !isspace( *fp->_p ))
					break;
				nread++,fp->_r--,fp->_p++,fp->_nread++;
				}
			continue;
			}
		if( wc != '%' )
			goto literal;
		width = 0;
		flags = 0;

		/*
		    switch on the format.  continue if done; break once format
		    type is derived.
		*/

again:
		c = *fmt++;

		switch( c )
			{
			case '%':
literal:
				lptr = fmt - nbytes;
				for( n = 0; n < nbytes; ++n )
					{
					if( BufferEmpty )
						goto input_failure;
					if( *fp->_p != *lptr )
						goto match_failure;
					nread++,fp->_r--, fp->_p++,fp->_nread++;
					++lptr;
					}
				continue;

			case '*':
				if(( flags & ( CHAR | SHORT | LONG | LONGDBL | SUPPRESS | MALLOC )) || width )
					goto match_failure;
				flags |= SUPPRESS;
				goto again;
			case 'l':
				if( flags & ( CHAR | SHORT | LONG | LONGDBL ))
					goto match_failure;
#if defined _WANT_IO_C99_FORMATS || !defined _NO_LONGLONG
				if( *fmt == 'l' )	/* Check for 'll' = long long (SUSv3) */
					{
					++fmt;
					flags |= LONGDBL;
					}
				else
#endif
					flags |= LONG;
				goto again;
			case 'L':
				if( flags & ( CHAR | SHORT | LONG | LONGDBL ))
					goto match_failure;
				flags |= LONGDBL;
				goto again;
			case 'h':
				if( flags & ( CHAR | SHORT | LONG | LONGDBL ))
					goto match_failure;
#ifdef _WANT_IO_C99_FORMATS
				if( *fmt == 'h' )	/* Check for 'hh' = char int (SUSv3) */
					{
					++fmt;
					flags |= CHAR;
					}
				else
#endif
					flags |= SHORT;
				goto again;
#ifdef _WANT_IO_C99_FORMATS
			case 'j': /* intmax_t */
				if( flags & ( CHAR | SHORT | LONG | LONGDBL ))
					goto match_failure;
				if( sizeof( intmax_t ) == sizeof( long ))
					flags |= LONG;
				else
					flags |= LONGDBL;
				goto again;
			case 't': /* ptrdiff_t */
				if( flags & ( CHAR | SHORT | LONG | LONGDBL ))
					goto match_failure;
				if( sizeof( ptrdiff_t ) < sizeof( int ))
					/*  POSIX states ptrdiff_t is 16 or more bits, as
					    is short.  */
					flags |= SHORT;
				else if( sizeof( ptrdiff_t ) == sizeof( int ))
					/* no flag needed */;
				else if( sizeof( ptrdiff_t ) <= sizeof( long ))
					flags |= LONG;
				else
					/*  POSIX states that at least one programming
					    environment must support ptrdiff_t no wider than
					    long, but that means other environments can
					    have ptrdiff_t as wide as long long.  */
					flags |= LONGDBL;
				goto again;
			case 'z': /* size_t */
				if( flags & ( CHAR | SHORT | LONG | LONGDBL ))
					goto match_failure;
				if( sizeof( size_t ) < sizeof( int ))
					/* POSIX states size_t is 16 or more bits, as is short.  */
					flags |= SHORT;
				else if( sizeof( size_t ) == sizeof( int ))
					/* no flag needed */;
				else if( sizeof( size_t ) <= sizeof( long ))
					flags |= LONG;
				else
					/*  POSIX states that at least one programming
					    environment must support size_t no wider than
					    long, but that means other environments can
					    have size_t as wide as long long.  */
					flags |= LONGDBL;
				goto again;
#endif /* _WANT_IO_C99_FORMATS */

			case '0':
			case '1':
			case '2':
			case '3':
			case '4':
			case '5':
			case '6':
			case '7':
			case '8':
			case '9':
				if( flags & ( CHAR | SHORT | LONG | LONGDBL | MALLOC ))
					goto match_failure;
				width = width * 10 + c - '0';
				goto again;

			/*
			    Conversions. Those marked `compat' are for
			    4.[123]BSD compatibility.

			    (According to ANSI, E and X formats are supposed to
			    the same as e and x.  Sorry about that.)
			*/

			case 'D':		/* compat */
				flags |= LONG;
			/* FALLTHROUGH */
			case 'd':
				c = CT_INT;
				ccfn = ( u_long(*)( const char*, char**, int ))strtol;
				base = 10;
				break;

			case 'i':
				c = CT_INT;
				ccfn = ( u_long(*)( const char*, char**, int ))strtol;
				base = 0;
				break;

			case 'O':		/* compat */
				flags |= LONG;
			/* FALLTHROUGH */
			case 'o':
				c = CT_INT;
				ccfn = strtoul;
				base = 8;
				break;

			case 'u':
				c = CT_INT;
				ccfn = strtoul;
				base = 10;
				break;

			case 'X':
			case 'x':
				flags |= PFXOK;	/* enable 0x prefixing */
				c = CT_INT;
				ccfn = strtoul;
				base = 16;
				break;

#ifdef FLOATING_POINT
# ifdef _WANT_IO_C99_FORMATS
			case 'a':
			case 'A':
			case 'F':
# endif
			case 'E':
			case 'G':
			case 'e':
			case 'f':
			case 'g':
				c = CT_FLOAT;
				break;
#endif

			case 'S':
				c = CT_S_STRING;
				break;

			case 's':
				c = CT_STRING;
				break;

			case '[':
				fmt = (u_char*)__sccl( ccltab, (unsigned char*)fmt, '[', ']' );
				flags |= NOSKIP;
				c = CT_CCL;
				break;

			case '{':
				fmt = (u_char*)__sccl( ccltab, (unsigned char*)fmt, '{', '}' );
				flags |= NOSKIP;
				c = CT_S_CCL;
				break;

#ifdef _WANT_IO_C99_FORMATS
			case 'C':
				flags |= LONG;
				/* FALLTHROUGH */
#endif

			case 'c':
				flags |= NOSKIP;
				c = CT_CHAR;
				break;

			case 'p':		/* pointer format is like hex */
				flags |= POINTER | PFXOK;
				c = CT_INT;
				ccfn = strtoul;
				base = 16;
				break;

			case 'n':
				if( flags & SUPPRESS )	/* ??? */
					continue;
#ifdef _WANT_IO_C99_FORMATS
				if( flags & CHAR )
					{
					cp = GET_ARG( N, ap, char* );
					*cp = nread;
					}
				else
#endif
					if( flags & SHORT )
						{
						sp = GET_ARG( N, ap, short * );
						*sp = nread;
						}
					else if( flags & LONG )
						{
						lp = GET_ARG( N, ap, long* );
						*lp = nread;
						}
#ifndef _NO_LONGLONG
					else if( flags & LONGDBL )
						{
						llp = GET_ARG( N, ap, long long* );
						*llp = nread;
						}
#endif
					else
						{
						ip = GET_ARG( N, ap, int* );
						*ip = nread;
						}
				continue;

			default:
				goto match_failure;
			}

		/*
		    We have a conversion that requires input.
		*/
		if( BufferEmpty )
			goto input_failure;

		/*
		    Consume leading white space, except for formats that
		    suppress this.
		*/
		if(( flags & NOSKIP ) == 0 )
			{
			while( isspace( *fp->_p ))
				{
				nread++;
				if( --fp->_r > 0 )
					fp->_p++,fp->_nread++;
				else if( __srefill_r( fp ))
					goto input_failure;
				}
			/*
			    Note that there is at least one character in the
			    buffer, so conversions that do not set NOSKIP ca
			    no longer result in an input failure.
			*/
			}

		/*
		    Do the conversion.
		*/
		switch( c )
			{

			case CT_CHAR:
				/* scan arbitrary characters (sets NOSKIP) */
				if( width == 0 )
					width = 1;
				if( flags & SUPPRESS )
					{
					size_t sum = 0;
					for( ;; )
						{
						if(( n = fp->_r ) < ( int )width )
							{
							sum		   += n;
							width	   -= n;
							fp->_p	   += n;
							fp->_nread += n;
							if( __srefill_r( fp ))
								{
								if( sum == 0 )
									goto input_failure;
								break;
								}
							}
						else
							{
							sum		   += width;
							fp->_r	   -= width;
							fp->_p	   += width;
							fp->_nread += width;
							break;
							}
						}
					nread += sum;
					}
				else
					{
					size_t r;
					p = GET_ARG( N, ap, char* );
					r = _fread_r( p, 1, width, fp );
					if( r == 0 )
						goto input_failure;
					nread += r;
					nassigned++;
					}
				break;

			case CT_S_CCL:
				{
				s_string_t			*s;
				const unsigned char	*p;
				ssize_t				n;

				/* I'm not sure about this one. It seems logical that a valid
				   sequence can be empty. */
				/* scan a (nonempty) character class (sets NOSKIP) */
				if( width == 0 )
					width = SIZE_MAX;
				/* take only those things in the class */
				if( flags & SUPPRESS )
					goto ccl_suppress;

				s		= (s_string_t*)GET_ARG( N, ap, char* );

				if( s_isreadonly( s ))	/* 'read-only' also means 'invalid'. */
					goto input_failure;
				width	= ssmin( width, s_strmaxlen( s ));

				for( n = 0, p = fp->_p; *p != '\0' && n < width && ccltab[*p]; n++, p++ )
					{}
/*
				if( n == 0 )
					input_failure;
*/
				if( s_strlcpy_c( s, (char*)fp->_p, n ) < 0 )
					goto input_failure;

				fp->_p	   += n;
				fp->_r	   -= n;
				fp->_nread += n;
				nread	   += n;
				nassigned++;
				break;
				}

			case CT_CCL:
				/* scan a (nonempty) character class (sets NOSKIP) */
				if( width == 0 )
					width = SIZE_MAX;
				/* take only those things in the class */
				if( flags & SUPPRESS )
					{
ccl_suppress:
					n = 0;
					while( ccltab[*fp->_p] )
						{
						n++, fp->_r--, fp->_p++,fp->_nread++;
						if( --width == 0 )
							break;
						if( BufferEmpty )
							{
							if( n == 0 )
								goto input_failure;
							break;
							}
						}
					if( n == 0 )
						goto match_failure;
					nread += n;
					}
				else
					{
					p0 = p = GET_ARG( N, ap, char* );
					while( ccltab[*fp->_p] )
						{
						*p++ = *fp->_p;
						fp->_r--,fp->_p++,fp->_nread++;
						if( --width == 0 )
							break;
						if( BufferEmpty )
							{
							if( p == p0 )
								goto input_failure;
							break;
							}
						}
					n = p - p0;
					if( n == 0 )
						goto match_failure;
					*p = 0;
					nassigned++;
					nread += n;
					}
				break;

			case CT_S_STRING:
				{
				s_string_t			*s;
				const unsigned char	*p;
				ssize_t				n;

				if( width == 0 )
					width = SIZE_MAX;
				if( flags & SUPPRESS )
					goto string_suppress;

				s	= (s_string_t*)GET_ARG( N, ap, char* );
				if( s_isreadonly( s ))	/* 'read-only' also means 'invalid'. */
					goto input_failure;
				width	= ssmin( width, s_strmaxlen( s ));

				for( n = 0, p = fp->_p; *p != '\0' && n < width && !isspace( *p ); n++, p++ )
					{}
				if( s_strlcpy_c( s, (char*)fp->_p, n ) < 0 )
					goto input_failure;

				fp->_p	   += n;
				fp->_r	   -= n;
				fp->_nread += n;
				nread	   += n;
				nassigned++;
				break;
				}

			case CT_STRING:
				/* like CCL, but zero-length string OK, & no NOSKIP */
				if( width == 0 )
					width = SIZE_MAX;
				if( flags & SUPPRESS )
					{
string_suppress:
					n = 0;
					while( !isspace( *fp->_p ))
						{
						n++,fp->_r--,fp->_p++,fp->_nread++;
						if( --width == 0 )
							break;
						if( BufferEmpty )
							break;
						}
					nread += n;
					}
				else
					{
					p0 = GET_ARG( N, ap, char* );
					p = p0;
					while( !isspace( *fp->_p ))
						{
						fp->_r--;
						*p++ = *fp->_p++,fp->_nread++;
						if( --width == 0 )
							break;
						if( BufferEmpty )
							break;
						}
					*p = 0;
					nread += p - p0;
					nassigned++;
					}
				continue;

			case CT_INT:
					{
					/* scan an integer as if by strtol/strtoul */
					unsigned width_left = 0;
					int skips = 0;
#ifdef hardway
					if( width == 0 || width > sizeof( buf ) - 1 )
#else
					/* size_t is unsigned, hence this optimisation */
					if( width - 1 > sizeof( buf ) - 2 )
#endif
						{
						width_left = width - ( sizeof( buf ) - 1 );
						width = sizeof( buf ) - 1;
						}
					flags |= SIGNOK | NDIGITS | NZDIGITS | NNZDIGITS;
					for( p = buf; width; width-- )
						{
						c = *fp->_p;
						/*
						    Switch on the character; `goto ok' if we
						    accept it as a part of number.
						*/
						switch( c )
							{
							/*
							    The digit 0 is always legal, but is special.
							    For %i conversions, if no digits (zero or nonzero)
							    have been scanned (only signs), we will have base==0.
							    In that case, we should set it to 8 and enable 0x
							    prefixing. Also, if we have not scanned zero digits
							    before this, do not turn off prefixing (someone else
							    will turn it off if we have scanned any nonzero digits).
							*/
							case '0':
								if( !( flags & NNZDIGITS ))
									goto ok;
								if( base == 0 )
									{
									base = 8;
									flags |= PFXOK;
									}
								if( flags & NZDIGITS )
									{
									flags &= ~( SIGNOK | NZDIGITS | NDIGITS );
									goto ok;
									}
								flags &= ~( SIGNOK | PFXOK | NDIGITS );
								if( width_left )
									{
									width_left--;
									width++;
									}
								++skips;
								goto skip;

							/* 1 through 7 always legal */
							case '1':
							case '2':
							case '3':
							case '4':
							case '5':
							case '6':
							case '7':
								base = basefix[base];
								flags &= ~( SIGNOK | PFXOK | NDIGITS | NNZDIGITS );
								goto ok;

							/* digits 8 and 9 ok iff decimal or hex */
							case '8':
							case '9':
								base = basefix[base];
								if( base <= 8 )
									break;	/* not legal here */
								flags &= ~( SIGNOK | PFXOK | NDIGITS | NNZDIGITS );
								goto ok;

							/* letters ok iff hex */
							case 'A':
							case 'B':
							case 'C':
							case 'D':
							case 'E':
							case 'F':
							case 'a':
							case 'b':
							case 'c':
							case 'd':
							case 'e':
							case 'f':
								/* no need to fix base here */
								if( base <= 10 )
									break;	/* not legal here */
								flags &= ~( SIGNOK | PFXOK | NDIGITS | NNZDIGITS );
								goto ok;

							/* sign ok only as first character */
							case '+':
							case '-':
								if( flags & SIGNOK )
									{
									flags &= ~SIGNOK;
									goto ok;
									}
								break;

							/* x ok iff flag still set & single 0 seen */
							case 'x':
							case 'X':
								if(( flags & ( PFXOK | NZDIGITS )) == PFXOK )
									{
									base = 16;/* if %i */
									flags &= ~PFXOK;
									/*  We must reset the NZDIGITS and NDIGITS
									    flags that would have been unset by seeing
									    the zero that preceded the X or x.  */
									flags |= NZDIGITS | NDIGITS;
									goto ok;
									}
								break;
							}

						/*
						    If we got here, c is not a legal character
						    for a number.  Stop accumulating digits.
						*/
						break;
ok:
						/*
						    c is legal: store it and look at the next.
						*/
						*p++ = c;
skip:
						if( --fp->_r > 0 )
							fp->_p++,fp->_nread++;
						else if( __srefill_r( fp ))
							break;		/* EOF */
						}
					/*
					    If we had only a sign, it is no good; push back the sign.
					    If the number ends in `x', it was [sign] '0' 'x', so push back
					    the x and treat it as [sign] '0'.
					    Use of ungetc here and below assumes ASCII encoding; we are only
					    pushing back 7-bit characters, so casting to unsigned char is
					    not necessary.
					*/
					if( flags & NDIGITS )
						{
						if( p > buf )
							_ungetc_r( *--p, fp ); /* [-+xX] */
						if( p == buf )
							goto match_failure;
						}
					if(( flags & SUPPRESS ) == 0 )
						{
						u_long res;

						*p = 0;
						res = ( *ccfn )( buf, (char**)NULL, base );
						if( flags & POINTER )
							{
							void **vp = GET_ARG( N, ap, void** );
#ifndef _NO_LONGLONG
							if( sizeof( uintptr_t ) > sizeof( u_long ))
								{
								u_long_long resll;
								resll = _strtoull_r( buf, (char**)NULL, base );
								*vp = (void*)(uintptr_t)resll;
								}
							else
#endif /* !_NO_LONGLONG */
								*vp = (void*)(uintptr_t)res;
							}
#ifdef _WANT_IO_C99_FORMATS
						else if( flags & CHAR )
							{
							cp = GET_ARG( N, ap, char* );
							*cp = res;
							}
#endif
						else if( flags & SHORT )
							{
							sp = GET_ARG( N, ap, short * );
							*sp = res;
							}
						else if( flags & LONG )
							{
							lp = GET_ARG( N, ap, long * );
							*lp = res;
							}
#ifndef _NO_LONGLONG
						else if( flags & LONGDBL )
							{
							u_long_long resll;
							if( ccfn == _strtoul_r )
								resll = _strtoull_r( buf, (char**)NULL, base );
							else
								resll = _strtoll_r( buf, (char**)NULL, base );
							llp = GET_ARG( N, ap, long long* );
							*llp = resll;
							}
#endif
						else
							{
							ip = GET_ARG( N, ap, int * );
							*ip = res;
							}
						nassigned++;
						}
					nread += p - buf + skips;
					break;
					}
#ifdef FLOATING_POINT
			case CT_FLOAT:
					{
					/* scan a floating point number as if by strtod */
					/*  This code used to assume that the number of digits is reasonable.
					    However, ANSI / ISO C makes no such stipulation; we have to get
					    exact results even when there is an unreasonable amount of
					    leading zeroes.  */
					long leading_zeroes = 0;
					long zeroes, exp_adjust;
					char *exp_start = NULL;
					unsigned width_left = 0;
					char nancount = 0;
					char infcount = 0;
					const char *decpt = localeconv()->decimal_point;
#ifdef hardway
					if( width == 0 || width > sizeof( buf ) - 1 )
#else
					/* size_t is unsigned, hence this optimisation */
					if( width - 1 > sizeof( buf ) - 2 )
#endif
						{
						width_left = width - ( sizeof( buf ) - 1 );
						width = sizeof( buf ) - 1;
						}
					flags |= SIGNOK | NDIGITS | DPTOK | EXPOK;
					zeroes = 0;
					exp_adjust = 0;
					for( p = buf; width; )
						{
						c = *fp->_p;
						/*
						    This code mimicks the integer conversion
						    code, but is much simpler.
						*/
						switch( c )
							{
							case '0':
								if( flags & NDIGITS )
									{
									flags &= ~SIGNOK;
									zeroes++;
									if( width_left )
										{
										width_left--;
										width++;
										}
									goto fskip;
									}
							/* Fall through.  */
							case '1':
							case '2':
							case '3':
							case '4':
							case '5':
							case '6':
							case '7':
							case '8':
							case '9':
								if( nancount + infcount == 0 )
									{
									flags &= ~( SIGNOK | NDIGITS );
									goto fok;
									}
								break;

							case '+':
							case '-':
								if( flags & SIGNOK )
									{
									flags &= ~SIGNOK;
									goto fok;
									}
								break;
							case 'n':
							case 'N':
								if( nancount == 0 && zeroes == 0
										&& ( flags & ( NDIGITS | DPTOK | EXPOK )) ==
										( NDIGITS | DPTOK | EXPOK ))
									{
									flags &= ~( SIGNOK | DPTOK | EXPOK | NDIGITS );
									nancount = 1;
									goto fok;
									}
								if( nancount == 2 )
									{
									nancount = 3;
									goto fok;
									}
								if( infcount == 1 || infcount == 4 )
									{
									infcount++;
									goto fok;
									}
								break;
							case 'a':
							case 'A':
								if( nancount == 1 )
									{
									nancount = 2;
									goto fok;
									}
								break;
							case 'i':
							case 'I':
								if( infcount == 0 && zeroes == 0
										&& ( flags & ( NDIGITS | DPTOK | EXPOK )) ==
										( NDIGITS | DPTOK | EXPOK ))
									{
									flags &= ~( SIGNOK | DPTOK | EXPOK | NDIGITS );
									infcount = 1;
									goto fok;
									}
								if( infcount == 3 || infcount == 5 )
									{
									infcount++;
									goto fok;
									}
								break;
							case 'f':
							case 'F':
								if( infcount == 2 )
									{
									infcount = 3;
									goto fok;
									}
								break;
							case 't':
							case 'T':
								if( infcount == 6 )
									{
									infcount = 7;
									goto fok;
									}
								break;
							case 'y':
							case 'Y':
								if( infcount == 7 )
									{
									infcount = 8;
									goto fok;
									}
								break;
							case 'e':
							case 'E':
								/* no exponent without some digits */
								if(( flags & ( NDIGITS | EXPOK )) == EXPOK
										|| (( flags & EXPOK ) && zeroes ))
									{
									if( !( flags & DPTOK ))
										{
										exp_adjust = zeroes - leading_zeroes;
										exp_start = p;
										}
									flags =
										( flags & ~( EXPOK | DPTOK )) |
										SIGNOK | NDIGITS;
									zeroes = 0;
									goto fok;
									}
								break;
							default:
								if( (unsigned char)c == (unsigned char)decpt[0]
										&& ( flags & DPTOK ))
									{
									flags &= ~( SIGNOK | DPTOK );
									leading_zeroes = zeroes;
									goto fok;
									}
								break;
							}
						break;
fok:
						*p++ = c;
fskip:
						width--;
						++nread;
						if( --fp->_r > 0 )
							fp->_p++,fp->_nread++;
						else if( __srefill_r( fp ))
							break;		/* EOF */
						}
					if( zeroes )
						flags &= ~NDIGITS;
					/*  We may have a 'N' or possibly even [sign] 'N' 'a' as the
					    start of 'NaN', only to run out of chars before it was
					    complete (or having encountered a non-matching char).  So
					    check here if we have an outstanding nancount, and if so
					    put back the chars we did swallow and treat as a failed
					    match.

					    FIXME - we still don't handle NAN([0xdigits]).  */
					if( nancount - 1U < 2U ) /* nancount && nancount < 3 */
						{
						/*  Newlib's ungetc works even if we called __srefill in
						    the middle of a partial parse, but POSIX does not
						    guarantee that in all implementations of ungetc.  */
						while( p > buf )
							{
							_ungetc_r( *--p, fp ); /* [-+nNaA] */
							--nread;
							}
						goto match_failure;
						}
					/*  Likewise for 'inf' and 'infinity'.	 But be careful that
					    'infinite' consumes only 3 characters, leaving the stream
					    at the second 'i'.	 */
					if( infcount - 1U < 7U ) /* infcount && infcount < 8 */
						{
						if( infcount >= 3 ) /* valid 'inf', but short of 'infinity' */
							while( infcount-- > 3 )
								{
								_ungetc_r( *--p, fp ); /* [iInNtT] */
								--nread;
								}
						else
							{
							while( p > buf )
								{
								_ungetc_r( *--p, fp ); /* [-+iInN] */
								--nread;
								}
							goto match_failure;
							}
						}
					/*
					    If no digits, might be missing exponent digits
					    (just give back the exponent) or might be missing
					    regular digits, but had sign and/or decimal point.
					*/
					if( flags & NDIGITS )
						{
						if( flags & EXPOK )
							{
							/* no digits at all */
							while( p > buf )
								{
								_ungetc_r( *--p, fp ); /* [-+.] */
								--nread;
								}
							goto match_failure;
							}
						/* just a bad exponent (e and maybe sign) */
						c = *--p;
						--nread;
						if( c != 'e' && c != 'E' )
							{
							_ungetc_r( c, fp ); /* [-+] */
							c = *--p;
							--nread;
							}
						_ungetc_r( c, fp ); /* [eE] */
						}
					if(( flags & SUPPRESS ) == 0 )
						{
						double res = 0;
#ifdef _NO_LONGDBL
#define QUAD_RES res;
#else  /* !_NO_LONG_DBL */
						long double qres = 0;
#define QUAD_RES qres;
#endif /* !_NO_LONG_DBL */
						long new_exp = 0;

						*p = 0;
						if(( flags & ( DPTOK | EXPOK )) == EXPOK )
							{
							exp_adjust = zeroes - leading_zeroes;
							new_exp = -exp_adjust;
							exp_start = p;
							}
						else if( exp_adjust )
							new_exp = strtol(( exp_start + 1 ), NULL, 10 ) - exp_adjust;
						if( exp_adjust )
							{

							/*  If there might not be enough space for the new exponent,
							    truncate some trailing digits to make room.  */
							if( exp_start >= buf + sizeof( buf ) - MAX_LONG_LEN )
								exp_start = buf + sizeof( buf ) - MAX_LONG_LEN - 1;
							sprintf( exp_start, "e%ld", new_exp );
							}

						/*  FIXME: Is that still true?
						    Current _strtold routine is markedly slower than
						    _strtod_r.  Only use it if we have a long double
						    result.  */
#ifndef _NO_LONGDBL /* !_NO_LONGDBL */
						if( flags & LONGDBL )
							qres = _strtold_r( buf, NULL );
						else
#endif
							res = strtod( buf, NULL );

						if( flags & LONG )
							{
							dp = GET_ARG( N, ap, double * );
							*dp = res;
							}
						else if( flags & LONGDBL )
							{
							ldp = GET_ARG( N, ap, _LONG_DOUBLE * );
							*ldp = QUAD_RES;
							}
						else
							{
							flp = GET_ARG( N, ap, float * );
							if( isnan( res ))
								*flp = nanf( "" );
							else
								*flp = res;
							}
						nassigned++;
						}
					break;
					}
#endif /* FLOATING_POINT */
			}
		}
input_failure:
	/*  On read failure, return EOF failure regardless of matches; errno
	    should have been set prior to here.  On EOF failure (including
	    invalid format string), return EOF if no matches yet, else number
	    of matches made prior to failure.  */
match_failure:
all_done:
	if( start != NULL )
		*start += nread;

	/* Return number of matches, which can be 0 on match failure.  */
	return nassigned;
	}
/*============================================================================*/
