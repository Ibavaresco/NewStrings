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
#include <conio.h>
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
static void Show( s_string_t *s )
	{
	printf( "\ns: %9u %5u %5u #%s#", s_strmaxlen( s ), s_stralloclen( s ), s_strlen( s ), s_constcstr( s, 0 ));
	}
/*============================================================================*/
void PrintStructure( void );
/*============================================================================*/
int main( int ArgC, char *ArgV[] )
	{
	FILE	*f;
	int		a		= 0;
	double	b		= 0.0;
	char	c[100]	= "";
	char	d[100]	= "";
	int		n		= 0;
	int		N		= 0;
	ssize_t	Start;

	PrintStructure();

	s_string_t	*p, *q;
	auto_s_string_c( r, 35, "1234, 1.234, XYZW ,s 1" );
	auto_s_string  ( s, 35 );
	auto_s_string  ( t, 35 );

	if(( f = fopen( "Test.txt", "r" )) == NULL )
		return -1;

	N		= s_fscanf_c( f, "%d,%lf,%{ A-Z,}%N", &a, &b, s, t );

	fclose( f );

	printf( "\nRead from file \"Test.txt\":\nN = %d a = %d b = %lf s = \"%s\" t = \"%s\"", N, a, b, s_constcstr( s, 0 ), s_constcstr( t, 0 ) );

	Start	= 0;
	N		= s_spscanf_c( r, &Start, "%d,%lf,%{^,},s%N", &a, &b, s, t );

	printf( "\nRead from s_string \'r\':\nN = %d a = %d b = %lf s = \"%s\" t = \"%s\" Start = %d", N, a, b, s_constcstr( s, 0 ), s_constcstr( t, 0 ), Start );
	printf( "\nr = #%s#\n     %*.*s^", s_constcstr( r, 0 ), Start, Start, "" );


	return 0;

	p	= s_newstring_d( 0 );
	q	= s_newstring_d( 100 );

	for( int i = 0; i < 30; i++ )
		{
		s_snprintf_c( p, -1, '\0', 50, "i=%d,", i );
		printf( "\n%s", s_constcstr( p, 0 ));
		}

	Show( p );

	s_fgets( p, 0, '\0', -1, stdin );
	s_rtrim_c( p, -1, "\r\n" );
	Show( p );

	s_fgets( p, 0, '\0', 10, stdin );
	s_rtrim_c( p, -1, "\r\n" );
	Show( p );

	Show( q );

	s_fgets( q, 0, '\0', -1, stdin );
	s_rtrim_c( q, -1, "\r\n" );
	Show( q );

	s_fgets( q, -1, '\0', -1, stdin );
	s_rtrim_c( q, -1, "\r\n" );
	Show( q );

	Show( r );

	s_fgets( r, -1, '\0', -1, stdin );
	s_rtrim_c( r, -1, "\r\n" );
	Show( r );

	s_fgets( r, 6, '\0', -1, stdin );
	s_rtrim_c( r, -1, "\r\n" );
	Show( r );

	s_fgets( r, 0, '\0', -1, stdin );
	s_rtrim_c( r, -1, "\r\n" );
	Show( r );

	s_deletestring( p );
	s_deletestring( q );

	return 0;
	}
/*=============================================================================*/
#endif	/*	!defined DOXYGEN */
/*============================================================================*/
