/*=============================================================================*/
#if			!defined DOXYGEN
/*============================================================================*/
/*
 Copyright (c) 2025, Isaac Marino Bavaresco
 All rights reserved.

 Redistribution and use in source and binary forms, with or without
 modification, are permitted provided that the following conditions are met:
	 * Redistributions of source code must retain the above copyright
	   notice, this list of conditions and the following disclaimer.
	 * Neither the name of the author nor the
	   names of its contributors may be used to endorse or promote products
	   derived from this software without specific prior written permission.

 THIS SOFTWARE IS PROVIDED BY THE AUTHOR ''AS IS'' AND ANY
 EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 DISCLAIMED. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY
 DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/
/*============================================================================*/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <windows.h>
/*=============================================================================*/
#include "s_string.h"
/*============================================================================*/
#define LENGTH(a)	(sizeof(a)/sizeof(a)[0])
/*============================================================================*/
#if 0
global_s_string_tiny_array( Arr, 60, 200 );
global_s_string_small_array( ArrS, 60, 100 );
global_s_string_large_array( ArrL, 60, 100 );
static_s_string_tiny( XYZ, 250 );
int Canario1;
int Canario2	= 35;
/*============================================================================*/
typedef struct
	{
	int	a;
	int	b;
	field_s_string( s, 50 );
	field_s_string( t, 50 );
	} s_s_t;
/*============================================================================*/
static_const_s_string_c( StrX, "123" );
global_const_s_string_c( StrY, "456789" );
#endif
/*============================================================================*/
int main( int ArgC, char *ArgV[] )
	{
	s_string_t	*p, *q, *r, *s;

	p	= s_newstring_d( 0 );
	q	= s_newstring_d( 20 );
	r	= s_newstring_d( 300 );
	s	= s_newstring_d( 70000 );

	printf( "\np: %9u %5u %5u #%s#", s_strmaxlen( p ), s_stralloclen( p ), s_strlen( p ), s_constcstr( p, 0 ));
	printf( "\nq: %9u %5u %5u #%s#", s_strmaxlen( q ), s_stralloclen( q ), s_strlen( p ), s_constcstr( q, 0 ));
	printf( "\nr: %9u %5u %5u #%s#", s_strmaxlen( r ), s_stralloclen( r ), s_strlen( p ), s_constcstr( r, 0 ));
	printf( "\ns: %9u %5u %5u #%s#", s_strmaxlen( s ), s_stralloclen( s ), s_strlen( p ), s_constcstr( s, 0 ));

	for( int i = 33; i < 127; i++ )
		{
		s_appendchar( p, i );
		printf( "\np: %9u %5u %5u #%s#", s_strmaxlen( p ), s_stralloclen( p ), s_strlen( p ), s_constcstr( p, 0 ));
		}

	s_strfit( p, 65 );
	printf( "\np: %9u %5u %5u #%s#", s_strmaxlen( p ), s_stralloclen( p ), s_strlen( p ), s_constcstr( p, 0 ));

	s_strcpy_c( p, "Some random string1234" );
	s_strcpy_c( q, "Another random stringXYZWABCD" );
	s_strcpy_c( r, "More random stuff........" );
	s_strcpy_c( s, "Enough of the r word..." );

	printf( "\np: %9u %5u %5u #%s#", s_strmaxlen( p ), s_stralloclen( p ), s_strlen( p ), s_constcstr( p, 0 ));
	printf( "\nq: %9u %5u %5u #%s#", s_strmaxlen( q ), s_stralloclen( q ), s_strlen( q ), s_constcstr( q, 0 ));
	printf( "\nr: %9u %5u %5u #%s#", s_strmaxlen( r ), s_stralloclen( r ), s_strlen( r ), s_constcstr( r, 0 ));
	printf( "\ns: %9u %5u %5u #%s#", s_strmaxlen( s ), s_stralloclen( s ), s_strlen( s ), s_constcstr( s, 0 ));

	for( int i = 0; i < 100; i++ )
		{
		s_strcat( p, q, 0 );
		printf( "\np: %9u %5u %5u #%s#", s_strmaxlen( p ), s_stralloclen( p ), s_strlen( p ), s_constcstr( p, 0 ));
		}

	s_strfit( p, 65 );
	s_strfit( q, 20 );
	s_strfit( r, 10 );
	s_strfit( s, 0 );

	printf( "\np: %9u %5u %5u #%s#", s_strmaxlen( p ), s_stralloclen( p ), s_strlen( p ), s_constcstr( p, 0 ));
	printf( "\nq: %9u %5u %5u #%s#", s_strmaxlen( q ), s_stralloclen( q ), s_strlen( q ), s_constcstr( q, 0 ));
	printf( "\nr: %9u %5u %5u #%s#", s_strmaxlen( r ), s_stralloclen( r ), s_strlen( r ), s_constcstr( r, 0 ));
	printf( "\ns: %9u %5u %5u #%s#", s_strmaxlen( s ), s_stralloclen( s ), s_strlen( s ), s_constcstr( s, 0 ));

	s_deletestring( p );
	s_deletestring( q );
	s_deletestring( r );
	s_deletestring( s );

#if 0
	auto_s_string_c(	s, 100, "  ,. Isaac  Marino -   \tBavaresco   \r\n   " );
	auto_s_string_c(	d, 100, " ,.-\t\r\n" );

	printf( "\n%d %d %5u %5u #%s#", s_isreadonly( StrX ), s_isdynamic( StrX ), (unsigned)s_strmaxlen( StrX ), (unsigned)s_strlen( StrX ), s_constcstr( StrX, 0 ));
	printf( "\n%d %d %5u %5u #%s#\n", s_isreadonly( StrY ), s_isdynamic( StrY ), (unsigned)s_strmaxlen( StrY ), (unsigned)s_strlen( StrY ), s_constcstr( StrY, 0 ));

//	s_fgets( d, -1, 0, stdin );

	printf( "\n\n#%s#\n\n", s_constcstr( d, 0 ));

	s_strcat( s, s, 0 );
	s_strcat( s, StrX, 0 );
	s_strcat( s, StrY, 0 );

	printf( "\nCharacters removed: %ld\n", (long)s_alltrim_e( s, 1, -2, d, 0, '\0' ));
	printf( "\n\ns = #%s#\n\n", s_constcstr( s, 0 ));

	s_fill_lc( d, 0, -1, "AbCdEfGhIjKl" );
	printf( "\n\nd = #%s#\n\n", s_constcstr( d, 0 ));

	for( int i = 0; i < LENGTH( Arr ); i++ )
		{
		s_sprintf_c( Arr[i], 0, 0, "%s %d", s_constcstr( s, i ), i );
		s_sprintf_c( ArrS[i], 0, 0, "%s %d", s_constcstr( s, i ), i );
		s_sprintf_c( ArrL[i], 0, 0, "%s %d", s_constcstr( s, i ), i );
		}

	for( int i = 0; i < LENGTH( Arr ); i++ )
		{
		printf( "\n%d %d %5u %5u #%s#", s_isreadonly( Arr[i] ), s_isdynamic( Arr[i] ), (unsigned)s_strmaxlen( Arr[i] ), (unsigned)s_strlen( Arr[i] ), s_constcstr( Arr[i], 0 ));
		printf( "\n%d %d %5u %5u #%s#", s_isreadonly( ArrS[i] ), s_isdynamic( ArrS[i] ), (unsigned)s_strmaxlen( ArrS[i] ), (unsigned)s_strlen( ArrS[i] ), s_constcstr( ArrS[i], 0 ));
		printf( "\n%d %d %5u %5u #%s#", s_isreadonly( ArrL[i] ), s_isdynamic( ArrL[i] ), (unsigned)s_strmaxlen( ArrL[i] ), (unsigned)s_strlen( ArrL[i] ), s_constcstr( ArrL[i], 0 ));
		}

	printf( "\n*%s*\n", s_constcstr( s, 0 ));
#endif

#if 0

//	char					Temp[256];
	s_s_t					ss;

	ss.a	=   35;
	ss.b	= 3355;
	field_s_string_init_c( ss, s, "xyz" );
	field_s_string_init( ss, t );

	printf( "\nss.a = %d ss.b = %d ss.s = %s ss.t = %s\n", ss.a, ss.b, s_constcstr( ss.s, 0 ), s_constcstr( ss.t, 0 ));

	for( i = 0; i < sizeof v / sizeof v[0]; i++ )
		{
		s_sprintf_c( v[i], 0, 0, "Teste de array %d", i );
//		s_strcpy_c( v[i], Temp );
		s_strcpy( Arr[i], v[i], 0 );
		if( i > 0 )
			s_strcat( Arr[i], Arr[i-1], i );
		}

	for( i = 0; i < sizeof v / sizeof v[0]; i++ )
		printf( "v[%2d] = %s\n", i, s_constcstr( v[i], 0 ));

	for( i = 0; i < sizeof Arr / sizeof Arr[0]; i++ )
		printf( "Arr[%3d] = %s\n", i, s_constcstr( Arr[i], 0 ));

#if 0
	auto_s_string(	Argi, 256 );
	auto_s_string(	Path, 256 );
	auto_s_string(	Name, 256 );
	auto_s_string(	Ext, 256 );
	int				i;

	for( i = 0; i < ArgC; i++ )
		{
		s_strcpy_c( Argi, ArgV[i] );

		SplitPath( Argi, Path, Name, Ext );

		printf( "\n*%s*\n*%s*\n*%s*\n\n", s_constcstr( Path, 0 ), s_constcstr( Name, 0 ), s_constcstr( Ext, 0 ) );
		}
#endif

//	Test_s_delete_e();

#if 0
	Test_s_strtok();
	Test_s_strtok_c();
	Test_s_strtok_s();
	Test_s_strtok_sc();
	Test_s_strtok_m();
	Test_s_strtok_mc();
#endif

//	Test_s_replace_de();

//	Test_s_fill_l();
#endif

	return 0;
	}
/*=============================================================================*/
#endif	/*	!defined DOXYGEN */
/*============================================================================*/
