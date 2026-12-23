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
static_s_string_c( ss1, 255, "This is ss1" );
static_s_string_c( ss2, 256, "This is ss2" );
static_s_string_c( ss3, 65535, "This is ss3" );
static_s_string_c( ss4, 65536, "This is ss4" );

global_s_string_c( sg1, 255, "This is sg1" );
global_s_string_c( sg2, 256, "This is sg2" );
global_s_string_c( sg3, 65535, "This is sg3" );
global_s_string_c( sg4, 65536, "This is sg4" );

static_threadsafe_s_string( s1, 1000 );
static_threadsafe_s_string_c( s2, 1000, "This is a static thread-safe s_string with an initial value." );
global_threadsafe_s_string( g1, 1000 );
global_threadsafe_s_string_c( g2, 1000, "This is a global thread-safe s_string with an initial value." );
/*============================================================================*/
static void _Show( const char *Name, s_string_t *s )
	{
	int	LockStatus;

	if(( LockStatus = s_strlock( s )) < 0 )
		{
		printf( "\n%-3s is locked by another thread.", Name );
		return;
		}

	printf( "\n%-3s: %9u %8u %6u %s%s#%s#", Name, s_strmaxlen( s ), s_stralloclen( s ), s_strlen( s ), s_isthreadsafe( s ) ? "Thread-safe " : "Normal      ", !s_isthreadsafe( s ) ? "         " : LockStatus == 2 ? "locked   " : "unlocked ", s_constcstr( s, 0 ));

	s_strunlock( s, LockStatus );
	}
/*============================================================================*/
#define Show(s)	_Show( #s, s )
/*============================================================================*/
void PrintStructure( void );
/*============================================================================*/
typedef struct
	{
	s_string_field( Field1, 100 );
	s_string_field( Field2, 500 );
	} my_struct_t;
/*============================================================================*/
int main( int ArgC, char *ArgV[] )
	{
	auto_s_string_c( as1, 65536, "This is as1" );
	int		LockStatus;
	ssize_t	sszt	= (ssize_t)1 << ( 8 * __SIZEOF_SIZE_T__ - 1 );
	my_struct_t	Struct1;
	my_struct_t	Struct2;

	printf( "Name               MaxLen AllocLen Length Type        Status    Value\n------------------ ------ -------- ------ ----------- --------  ---------------..." );
	printf( "\nBefore memcpy:" );
	s_string_field_init_c( Struct1, Field1, "Ant" );
	s_string_field_init_c( Struct1, Field2, "Bee" );
	s_string_field_init_c( Struct2, Field1, "Cricket" );
	s_string_field_init_c( Struct2, Field2, "Dragonfly" );

	Show( Struct1.Field1 );
	Show( Struct1.Field2 );
	Show( Struct2.Field1 );
	Show( Struct2.Field2 );

	printf( "\n\nAfter memcpy( &Struct2, &Struct1, sizeof Struct2 ):" );
	memcpy( &Struct2, &Struct1, sizeof Struct2  );

	Show( Struct1.Field1 );
	Show( Struct1.Field2 );
	Show( Struct2.Field1 );
	Show( Struct2.Field2 );

	printf( "\n\nAfter changing Struct1.Field1 and Struct1.Field2:" );
	s_strcpy_c( Struct1.Field1, "Changed value of Struct1.Field1" );
	s_strcpy_c( Struct1.Field2, "Changed value of Struct1.Field2" );

	Show( Struct1.Field1 );
	Show( Struct1.Field2 );
	Show( Struct2.Field1 );
	Show( Struct2.Field2 );

	printf( "\n\nAfter s_string_field_reinit:" );
	s_string_field_reinit( Struct2, Field1 );
	s_string_field_reinit( Struct2, Field2 );

	Show( Struct1.Field1 );
	Show( Struct1.Field2 );
	Show( Struct2.Field1 );
	Show( Struct2.Field2 );

	printf( "\n\n\ns_str*cmp*:" );
	Show( ss1 );
	Show( ss2 );
	printf( "\n\ns_strcmp( ss1, 0, ss2, 0 ):  %11d", s_strcmp( ss1, 0, ss2, 0 ));
	printf( "\ns_strcmp( ss2, 0, ss1, 0 ):  %11d", s_strcmp( ss2, 0, ss1, 0 ));
	printf( "\ns_strcmp( ss1, 0, NULL, 0 ): %11d", s_strcmp( ss1, 0, NULL, 0 ));
	printf( "\n%d", sszt == -sszt );

	printf( "\n\nName    MaxLen AllocLen Length Type        Status    Value\n------- ------ -------- ------ ----------- --------  ---------------..." );
	printf( "\nInitial values:" );
	Show( as1 );
	Show( s1 );
	Show( s2 );
	Show( g1 );
	Show( g2 );

	s_strcpy( s1, g2, 0 );
	s_strcpy( g1, s2, 0 );

	printf( "\nAfter s_strcpy:" );

	Show( s1 );
	Show( g1 );

	printf( "\nLocking s1:" );
	LockStatus	= s_strlock( s1 );
	Show( s1 );
	printf( "\nUnlocking s1:" );
	LockStatus	= s_strunlock( s1, LockStatus );
	Show( s1 );

	s_strcat( s1, sg1, 0 );
	s_strcat( s2, s1, 0 );

	printf( "\nAfter s_strcat:" );

	Show( s1 );
	Show( s2 );

	printf( "\nOther s_strings:" );

	Show( ss1 );
	Show( ss2 );
	Show( ss3 );
	Show( ss4 );

	Show( sg1 );
	Show( sg2 );
	Show( sg3 );
	Show( sg4 );

	printf( "\nWithout locking:" );

	printf( "\ns1 = %s\ns2 = %s\ng1 = %s\ng2 = %s\n", s_constcstr( s1, 0 ), s_constcstr( s2, 0 ), s_constcstr( g1, 0 ), s_constcstr( g2, 0 ));

	printf( "\nAfter locking s1:" );

	LockStatus = s_strlock( s1 );
	printf( "\ns1 = %s\ns2 = %s\ng1 = %s\ng2 = %s\n", s_constcstr( s1, 0 ), s_constcstr( s2, 0 ), s_constcstr( g1, 0 ), s_constcstr( g2, 0 ));

	printf( "\nAfter unlocking s1:" );

	s_strunlock( s1, LockStatus );
	printf( "\ns1 = %s\ns2 = %s\ng1 = %s\ng2 = %s\n", s_constcstr( s1, 0 ), s_constcstr( s2, 0 ), s_constcstr( g1, 0 ), s_constcstr( g2, 0 ));
	}
/*=============================================================================*/
#endif	/*	!defined DOXYGEN */
/*============================================================================*/
