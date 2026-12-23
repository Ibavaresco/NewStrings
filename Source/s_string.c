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
#include <ctype.h>
#include <stdarg.h>
#include <stdint.h>
#include <pthread.h>
#include "s_string.h"
/*============================================================================*/
/*

        +------+------+------+------------------------------------------------------------+ +--------------------------------------------------------------------------------+ +--------------------------------------------------------------------------------+
Type0   | Type | Area |AreaPL|                   Magic                                    | |                                    Length                                      | |                                    Pointer                                     | =>
        +------+------+------+------------------------------------------------------------+ +--------------------------------------------------------------------------------+ +--------------------------------------------------------------------------------+


        +------+------+---------------------------+ +-----------------+ +-----------------+ +-----------------+
Type1   | Type | Area |           Magic           | |    MaxLength    | |     Length      | |                 | ...
        +------+------+---------------------------+ +-----------------+ +-----------------+ +-----------------+


        +------+------+---------------------------+ +-------------------------------------+ +-------------------------------------+ +--------------------+
Type2   | Type | Area |           Magic           | |              MaxLength              | |                Length               | |                    | ...
        +------+------+---------------------------+ +-------------------------------------+ +-------------------------------------+ +--------------------+


        +------+------+-------------------------------------------------------------------+ +--------------------------------------------------------------------------------+ +--------------------------------------------------------------------------------+ +--------------------+
Type3   | Type | Area |                          Magic                                    | |                                   MaxLength                                    | |                                     Length                                     | |                    | ...
        +------+------+-------------------------------------------------------------------+ +--------------------------------------------------------------------------------+ +--------------------------------------------------------------------------------+ +--------------------+


        +------+------+-------------------------------------------------------------------+ +--------------------------------------------------------------------------------+
Type4   | Type | Area |                          Magic                                    | |                                    Pointer                                     | =>
        +------+------+-------------------------------------------------------------------+ +--------------------------------------------------------------------------------+


        +------+------+--------------------------+ +------------------+ +-----------------+ +--------------------------------------------------------------------------------+ +--------------------+
Type5   | Type | Area |           Magic          | |    MaxLength     | |     Length      | |                                   RefCount                                     | |                    | ...
        +------+------+--------------------------+ +------------------+ +-----------------+ +--------------------------------------------------------------------------------+ +--------------------+


        +------+------+--------------------------+ +--------------------------------------+ +--------------------------------------------------------------------------------+ +----------------------------------------+ +--------------------+
Type6   | Type | Area |           Magic          | |             MaxLength                | |                                   RefCount                                     | |                Length                  | |                    | ...
        +------+------+--------------------------+ +--------------------------------------+ +--------------------------------------------------------------------------------+ +----------------------------------------+ +--------------------+


        +------+------+-------------------------------------------------------------------+ +--------------------------------------------------------------------------------+ +--------------------------------------------------------------------------------+ +--------------------------------------------------------------------------------+ +--------------------+
Type7   | Type | Area |                          Magic                                    | |                                   RefCount                                     | |                                   MaxLength                                    | |                                     Length                                     | |                    | ...
        +------+------+-------------------------------------------------------------------+ +--------------------------------------------------------------------------------+ +--------------------------------------------------------------------------------+ +--------------------------------------------------------------------------------+ +--------------------+


*/
/*============================================================================*/
#if			!defined DOXYGEN
/*============================================================================*/
#ifndef	__SIZEOF_POINTER__
#error Your compiler does not define __SIZEOF_POINTER__, define it yourself.
#endif
#ifndef __BYTE_ORDER__
#error The definitions below must be checked whether they work for your processor and compiler.
#endif	/*	!defined __BYTE_ORDER__ */
/*============================================================================*/
#pragma pack( 1 )
/*============================================================================*/
/* Provisional definition. */
typedef struct header4 header4_t;
typedef struct header8 header8_t;
/*============================================================================*/
#define	MAGIC_NUMBER_8_BITS					 0x1b
#define	MAGIC_NUMBER_9_BITS					 0x37
#define	MAGIC_NUMBER_10_BITS				 0x6d
#define	MAGIC_NUMBER_24_BITS			 0xcbaa15ul
#define	MAGIC_NUMBER_25_BITS			0x197542bul
#define	MAGIC_NUMBER_26_BITS			0x32ea855ul
#define	MAGIC_NUMBER_57_BITS	 0xc284c6c2c2e693ull
#define	MAGIC_NUMBER_58_BITS	0x185098d8585cd25ull
/*============================================================================*/
/* The structures below have The same organization and size for every word length. */
/*============================================================================*/
#define	MAGIC_NUMBER_T1_T2_T5_T6	MAGIC_NUMBER_10_BITS
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint16_t	Type	:  4;
		uint16_t	Area	:  2;
		uint16_t	Magic	: 10;
		};
	uint8_t			MaxLength;
	uint8_t			Length;
	uint8_t			Payload[];
	} type1_t;
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint16_t	Type	:  4;
		uint16_t	Area	:  2;
		uint16_t	Magic	: 10;
		};
	uint16_t		MaxLength;
	uint16_t		Length;
	uint8_t			Payload[];
	} type2_t;
/*============================================================================*/




/*============================================================================*/
#if			__SIZEOF_POINTER__ > 2
/*============================================================================*/
/* The structures below have he same organization and size for 32 and 64-bit
word length. */
/*============================================================================*/
#define	MAGIC_NUMBER_T3_T7		MAGIC_NUMBER_26_BITS
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint32_t	Type	:  4;
		uint32_t	Area	:  2;
		uint32_t	Magic	: 26;
		};
	uint32_t		MaxLength;
	uint32_t		Length;
	uint8_t			Payload[];
	} type3_t;
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint16_t	Type	:  4;
		uint16_t	Area	:  2;
		uint16_t	Magic	: 10;
		};
	uint8_t			MaxLength;
	uint8_t			Length;
	uint32_t		RefCount;
	uint8_t			Payload[];
	} type5_t;
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint16_t	Type	:  4;
		uint16_t	Area	:  2;
		uint16_t	Magic	: 10;
		};
	uint16_t		MaxLength;
	uint32_t		RefCount;
	uint16_t		Length;
	uint8_t			Payload[];
	} type6_t;
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint32_t	Type	:  4;
		uint32_t	Area	:  2;
		uint32_t	Magic	: 26;
		};
	uint32_t		RefCount;
	uint32_t		MaxLength;
	uint32_t		Length;
	uint8_t			Payload[];
	} type7_t;
/*============================================================================*/
#endif	/*	__SIZEOF_POINTER__ > 2 */
/*============================================================================*/




/*============================================================================*/
#if			__SIZEOF_POINTER__ > 4
/*============================================================================*/
#define	MAGIC_NUMBER_T0			MAGIC_NUMBER_24_BITS
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint32_t	Type		:  4;
		uint32_t	Area		:  2;
		uint32_t	AreaPayload	:  2;
		uint32_t	Magic		: 24;
		};
	uint32_t		Length;
	const uint8_t	*Payload;
	} type0_t;
/*----------------------------------------------------------------------------*/
#define	MAGIC_NUMBER_T4			MAGIC_NUMBER_57_BITS
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint64_t	Type		:  4;
		uint64_t	Area		:  2;
		uint64_t	Counting	:  1;
		uint64_t	Magic		: 57;
		};
	header4_t		*Payload;
	} type4_t;
/*----------------------------------------------------------------------------*/
#define	MAGIC_NUMBER_T8			MAGIC_NUMBER_58_BITS
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint64_t	Type		:  4;
		uint64_t	Area		:  2;
		uint64_t	Magic		: 58;
		};
	pthread_mutex_t	Mutex;
	header8_t		*Payload;
	} type8_t;
/*----------------------------------------------------------------------------*/
#define	MAGIC_NUMBER_T10_T11	MAGIC_NUMBER_26_BITS
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint32_t	Type	:  4;
		uint32_t	Area	:  2;
		uint32_t	Magic	: 26;
		};
	uint16_t		MaxLength;
	uint16_t		Length;
	pthread_mutex_t	Mutex;
	uint8_t			Payload[];
	} type10_t;
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint32_t	Type	:  4;
		uint32_t	Area	:  2;
		uint32_t	Magic	: 26;
		};
	uint32_t		MaxLength;
	pthread_mutex_t	Mutex;
	uint32_t		Length;
	uint8_t			Payload[];
	} type11_t;
/*============================================================================*/
#elif		__SIZEOF_POINTER__ > 2
/*============================================================================*/
#define	MAGIC_NUMBER_T0			MAGIC_NUMBER_24_BITS
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint32_t	Type		:  4;
		uint32_t	Area		:  2;
		uint32_t	AreaPayload	:  2;
		uint32_t	Magic		: 24;
		};
	const uint8_t	*Payload;
	uint32_t		Length;
	} type0_t;
/*----------------------------------------------------------------------------*/
#define	MAGIC_NUMBER_T4			MAGIC_NUMBER_25_BITS
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint32_t	Type		:  4;
		uint32_t	Area		:  2;
		uint32_t	Counting	:  1;
		uint32_t	Magic		: 25;
		};
	header4_t		*Payload;
	} type4_t;
/*----------------------------------------------------------------------------*/
#define	MAGIC_NUMBER_T8			MAGIC_NUMBER_26_BITS
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint32_t	Type		:  4;
		uint32_t	Area		:  2;
		uint32_t	Magic		: 26;
		};
	header8_t		*Payload;
	pthread_mutex_t	Mutex;
	} type8_t;
/*----------------------------------------------------------------------------*/
#define	MAGIC_NUMBER_T10_T11	MAGIC_NUMBER_26_BITS
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint32_t	Type		:  4;
		uint32_t	Area		:  2;
		uint32_t	Magic		: 26;
		};
	uint16_t		MaxLength;
	uint16_t		Length;
	pthread_mutex_t	Mutex;
	uint8_t			Payload[];
	} type10_t;
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint32_t	Type		:  4;
		uint32_t	Area		:  2;
		uint32_t	Magic		: 26;
		};
	uint32_t		MaxLength;
	pthread_mutex_t	Mutex;
	uint32_t		Length;
	uint8_t			Payload[];
	} type11_t;
/*============================================================================*/
#else	/*	__SIZEOF_POINTER__ <= 2 */
/*============================================================================*/
#define	MAGIC_NUMBER_T0			MAGIC_NUMBER_8_BITS
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint16_t	Type		:  4;
		uint16_t	Area		:  2;
		uint16_t	AreaPayload	:  2;
		uint16_t	Magic		:  8;
		};
	const uint8_t	*Payload;
	uint16_t		Length;
	} type0_t;
/*----------------------------------------------------------------------------*/
#define	MAGIC_NUMBER_T4			MAGIC_NUMBER_9_BITS
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint16_t	Type		:  4;
		uint16_t	Area		:  2;
		uint16_t	Counting	:  1;
		uint16_t	Magic		:  9;
		};
	header4_t		*Payload;
	} type4_t;
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint16_t	Type		:  4;
		uint16_t	Area		:  2;
		uint16_t	Magic		: 10;
		};
	uint8_t			MaxLength;
	uint8_t			Length;
	uint16_t		RefCount;
	uint8_t			Payload[];
	} type5_t;
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint16_t	Type		:  4;
		uint16_t	Area		:  2;
		uint16_t	Magic		: 10;
		};
	uint16_t		MaxLength;
	uint16_t		RefCount;
	uint16_t		Length;
	uint8_t			Payload[];
	} type6_t;
/*----------------------------------------------------------------------------*/
#define	MAGIC_NUMBER_T3_T7		0
#define	MAGIC_NUMBER_T8			MAGIC_NUMBER_10_BITS
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint16_t	Type		:  4;
		uint16_t	Area		:  2;
		uint16_t	Magic		: 10;
		};
	header8_t		*Payload;
	pthread_mutex_t	Mutex;
	} type8_t;
/*----------------------------------------------------------------------------*/
#define	MAGIC_NUMBER_T10_T11	MAGIC_NUMBER_10_BITS
/*----------------------------------------------------------------------------*/
typedef struct
	{
	struct
		{
		uint16_t	Type		:  4;
		uint16_t	Area		:  2;
		uint16_t	Magic		: 10;
		};
	uint16_t		MaxLength;
	pthread_mutex_t	Mutex;
	uint16_t		Length;
	uint8_t			Payload[];
	} type10_t;
/*============================================================================*/
#endif	/*	__SIZEOF_POINTER__ > 4 */
/*============================================================================*/




/*============================================================================*/
typedef struct s_string
	{
	union
		{
		struct
			{
			uint8_t	Type	:  4;
			uint8_t	Area	:  2;
			uint8_t			:  2;
			};
		struct
			{
			uint32_t	DummyHeader;
#if			__SIZEOF_POINTER__ > 2
			uint32_t	RefCount;
			pthread_mutex_t	Mutex;
#else	/*	__SIZEOF_POINTER__ <= 2 */
			uint16_t	RefCount;
#endif	/*	__SIZEOF_POINTER__ > 2 */
			};
#if			__SIZEOF_POINTER__ <= 2
		struct
			{
			uint32_t	Dummy2;
			pthread_mutex_t Mutex;
			};
#endif	/*	__SIZEOF_POINTER__ <= 2 */
		type0_t		Type0;
		type1_t		Type1;
		type2_t		Type2;
		type4_t		Type4;
		type8_t		Type8;
		type10_t	Type10;
#if			__SIZEOF_POINTER__ > 2
		type3_t		Type3;
		type11_t	Type11;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		};
	} s_string_t;
/*============================================================================*/
typedef struct header4
	{
	union
		{
		struct
			{
			uint8_t	Type	:  4;
			uint8_t	Area	:  2;
			uint8_t			:  2;
			};
		struct
			{
#if			__SIZEOF_POINTER__ > 2
			uint32_t	DummyHeader;
			uint32_t	RefCount;
			pthread_mutex_t Mutex;
#else	/*	__SIZEOF_POINTER__ <= 2 */
			uint32_t	DummyHeader;
			uint16_t	RefCount;
			pthread_mutex_t Mutex;
#endif	/*	__SIZEOF_POINTER__ > 2 */
			};
		type1_t		Type1;
		type2_t		Type2;
		type5_t		Type5;
		type6_t		Type6;
#if			__SIZEOF_POINTER__ > 2
		type3_t		Type3;
		type7_t		Type7;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		};
	} header4_t;
/*============================================================================*/
typedef struct header8
	{
	union
		{
		struct
			{
			uint8_t	Type	:  4;
			uint8_t	Area	:  2;
			uint8_t			:  2;
			};
		struct
			{
#if			__SIZEOF_POINTER__ > 2
			uint32_t	DummyHeader;
			uint32_t	RefCount;
			pthread_mutex_t Mutex;
#else	/*	__SIZEOF_POINTER__ <= 2 */
			uint32_t	DummyHeader;
			uint16_t	RefCount;
			pthread_mutex_t Mutex;
#endif	/*	__SIZEOF_POINTER__ > 2 */
			};
		type1_t		Type1;
		type2_t		Type2;
#if			__SIZEOF_POINTER__ > 2
		type3_t		Type3;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		};
	} header8_t;
/*============================================================================*/
#pragma pack()
/*============================================================================*/




/*============================================================================*/
#endif	/*	!defined DOXYGEN */
/*============================================================================*/
#define	FLAGS_INIT		1
#define	FLAGS_ARRAY		2
#define	FLAGS_DYNAMIC	4
#define	FLAGS_IN_ROM	8
#define	FLAGS_COUNTING 16
/*============================================================================*/
#define	AREA_TEXT		0
#define	AREA_DATA		1
#define	AREA_HEAP		2
#define	AREA_STACK		3
/*============================================================================*/
#define REALLOC_SLACK	32
/*============================================================================*/
static ssize_t	S_StrAllocLen8( const header8_t *s )
	{
	switch( s->Type )
		{
		default:
			return 0;
		case  1:
			return (ssize_t)s->Type1.MaxLength;
		case  2:
			return (ssize_t)s->Type2.MaxLength;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return (ssize_t)s->Type3.MaxLength;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}
	}
/*============================================================================*/
static ssize_t	S_StrAllocLen4( const header4_t *s )
	{
	switch( s->Type )
		{
		default:
			return 0;
		case  1:
			return (ssize_t)s->Type1.MaxLength;
		case  2:
			return (ssize_t)s->Type2.MaxLength;
		case  5:
			return (ssize_t)s->Type5.MaxLength;
		case  6:
			return (ssize_t)s->Type6.MaxLength;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return (ssize_t)s->Type3.MaxLength;
		case  7:
			return (ssize_t)s->Type7.MaxLength;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}
	}
/*============================================================================*/
static ssize_t	S_StrAllocLen( const s_string_t *s )
	{
	switch( s->Type )
		{
		default:
			return 0;
		case  0:
			return (ssize_t)s->Type0.Length;
		case  1:
			return (ssize_t)s->Type1.MaxLength;
		case  2:
			return (ssize_t)s->Type2.MaxLength;
		case  4:
			if( s->Type4.Payload == NULL )
				return 0;
			return S_StrAllocLen4( s->Type4.Payload );
		case  8:
			if( s->Type8.Payload == NULL )
				return 0;
			return S_StrAllocLen8( s->Type8.Payload );
		case 10:
			return (ssize_t)s->Type10.MaxLength;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return (ssize_t)s->Type3.MaxLength;
		case 11:
			return (ssize_t)s->Type11.MaxLength;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}
	}
/*============================================================================*/
static ssize_t	S_StrMaxLen( const s_string_t *s )
	{
	switch( s->Type )
		{
		default:
			return 0;
		case  0:
			return (ssize_t)s->Type0.Length;
		case  1:
			return (ssize_t)s->Type1.MaxLength;
		case  2:
			return (ssize_t)s->Type2.MaxLength;
		case  4:
		case  8:
			return LARGE_LIMIT;
		case 10:
			return (ssize_t)s->Type10.MaxLength;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return (ssize_t)s->Type3.MaxLength;
		case 11:
			return (ssize_t)s->Type11.MaxLength;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}
	}
/*============================================================================*/
static ssize_t S_StrLen8( const header8_t *s )
	{
	switch( s->Type )
		{
		default:
			return 0;
		case  1:
			return (ssize_t)s->Type1.Length;
		case  2:
			return (ssize_t)s->Type2.Length;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return (ssize_t)s->Type3.Length;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}
	}
/*============================================================================*/
static ssize_t S_StrLen4( const header4_t *s )
	{
	switch( s->Type )
		{
		default:
			return 0;
		case  1:
			return (ssize_t)s->Type1.Length;
		case  2:
			return (ssize_t)s->Type2.Length;
		case  5:
			return (ssize_t)s->Type5.Length;
		case  6:
			return (ssize_t)s->Type6.Length;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return (ssize_t)s->Type3.Length;
		case  7:
			return (ssize_t)s->Type7.Length;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}
	}
/*============================================================================*/
static ssize_t S_StrLen( const s_string_t *s )
	{
	switch( s->Type )
		{
		default:
			return 0;
		case  0:
			return (ssize_t)s->Type0.Length;
		case  1:
			return (ssize_t)s->Type1.Length;
		case  2:
			return (ssize_t)s->Type2.Length;
		case  4:
			if( s->Type4.Payload == NULL )
				return 0;
			return S_StrLen4( s->Type4.Payload );
		case  8:
			if( s->Type8.Payload == NULL )
				return 0;
			return S_StrLen8( s->Type8.Payload );
		case 10:
			return (ssize_t)s->Type10.Length;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return (ssize_t)s->Type3.Length;
		case 11:
			return (ssize_t)s->Type11.Length;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}
	}
/*============================================================================*/
static ssize_t S_SetUsedLen8( header8_t *s, ssize_t newlen )
	{
	if( newlen < 0 )
		return -1;

	switch( s->Type )
		{
		default:
			return -1;
		case  1:
			if( newlen > s->Type1.MaxLength )
				return -1;
			s->Type1.Length	= (uint16_t)newlen;
			return 1;
		case  2:
			if( newlen > s->Type2.MaxLength )
				return -1;
			s->Type2.Length	= (uint16_t)newlen;
			return 1;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			if( newlen > s->Type3.MaxLength )
				return -1;
			s->Type3.Length	= (uint32_t)newlen;
			return 1;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}

	return -1;
	}
/*============================================================================*/
static ssize_t S_SetUsedLen4( header4_t *s, ssize_t newlen )
	{
	if( newlen < 0 )
		return -1;

	switch( s->Type )
		{
		default:
			return -1;
		case  1:
			if( newlen > s->Type1.MaxLength )
				return -1;
			s->Type1.Length	= (uint16_t)newlen;
			return 1;
		case  2:
			if( newlen > s->Type2.MaxLength )
				return -1;
			s->Type2.Length	= (uint16_t)newlen;
			return 1;
		case  5:
			if( newlen > s->Type5.MaxLength )
				return -1;
			s->Type5.Length	= (uint16_t)newlen;
			return 1;
		case  6:
			if( newlen > s->Type6.MaxLength )
				return -1;
			s->Type6.Length	= (uint16_t)newlen;
			return 1;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			if( newlen > s->Type3.MaxLength )
				return -1;
			s->Type3.Length	= (uint32_t)newlen;
			return 1;
		case  7:
			if( newlen > s->Type7.MaxLength )
				return -1;
			s->Type7.Length	= (uint32_t)newlen;
			return 1;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}

	return -1;
	}
/*============================================================================*/
static ssize_t S_SetUsedLen( s_string_t *s, ssize_t newlen )
	{
	if( newlen < 0 )
		return -1;

	switch( s->Type )
		{
		default:
			return -1;
		case  1:
			if( newlen > s->Type1.MaxLength )
				return -1;
			s->Type1.Length	= (uint16_t)newlen;
			return 1;
		case  2:
			if( newlen > s->Type2.MaxLength )
				return -1;
			s->Type2.Length	= (uint16_t)newlen;
			return 1;
		case  4:
			if( s->Type4.Payload == NULL )
				return -1;
			return S_SetUsedLen4( s->Type4.Payload, newlen );
		case  8:
			if( s->Type8.Payload == NULL )
				return -1;
			return S_SetUsedLen8( s->Type8.Payload, newlen );
		case 10:
			if( newlen > s->Type10.MaxLength )
				return -1;
			s->Type10.Length	= (uint16_t)newlen;
			return 1;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			if( newlen > s->Type3.MaxLength )
				return -1;
			s->Type3.Length	= (uint32_t)newlen;
			return 1;
		case 11:
			if( newlen > s->Type11.MaxLength )
				return -1;
			s->Type11.Length	= (uint16_t)newlen;
			return 1;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}

	return -1;
	}
/*============================================================================*/
static const char	EmptyString[]	= "";
/*============================================================================*/
static const char *S_ConstCStr8( const header8_t *s, ssize_t start )
	{
	switch( s->Type )
		{
		default:
			return EmptyString;
		case  1:
			if( start < -(ssize_t)s->Type1.Length || start >= (ssize_t)s->Type1.Length )
				return EmptyString;
			if( start < 0 )
				start  += s->Type1.Length;
			return (const char*)&s->Type1.Payload[start];
		case  2:
			if( start < -(ssize_t)s->Type2.Length || start >= (ssize_t)s->Type2.Length )
				return EmptyString;
			if( start < 0 )
				start  += s->Type2.Length;
			return (const char*)&s->Type2.Payload[start];
#if			__SIZEOF_POINTER__ > 2
		case  3:
			if( start < -(ssize_t)s->Type3.Length || start >= (ssize_t)s->Type3.Length )
				return EmptyString;
			if( start < 0 )
				start  += s->Type3.Length;
			return (const char*)&s->Type3.Payload[start];
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}

	/* Should never reach here. */
	return EmptyString;
	}
/*============================================================================*/
static const char *S_ConstCStr4( const header4_t *s, ssize_t start )
	{
	switch( s->Type )
		{
		default:
			return EmptyString;
		case  1:
			if( start < -(ssize_t)s->Type1.Length || start >= (ssize_t)s->Type1.Length )
				return EmptyString;
			if( start < 0 )
				start  += s->Type1.Length;
			return (const char*)&s->Type1.Payload[start];
		case  2:
			if( start < -(ssize_t)s->Type2.Length || start >= (ssize_t)s->Type2.Length )
				return EmptyString;
			if( start < 0 )
				start  += s->Type2.Length;
			return (const char*)&s->Type2.Payload[start];
		case  5:
			if( start < -(ssize_t)s->Type5.Length || start >= (ssize_t)s->Type5.Length )
				return EmptyString;
			if( start < 0 )
				start  += s->Type5.Length;
			return (const char*)&s->Type5.Payload[start];
		case  6:
			if( start < -(ssize_t)s->Type6.Length || start >= (ssize_t)s->Type6.Length )
				return EmptyString;
			if( start < 0 )
				start  += s->Type6.Length;
			return (const char*)&s->Type6.Payload[start];
#if			__SIZEOF_POINTER__ > 2
		case  3:
			if( start < -(ssize_t)s->Type3.Length || start >= (ssize_t)s->Type3.Length )
				return EmptyString;
			if( start < 0 )
				start  += s->Type3.Length;
			return (const char*)&s->Type3.Payload[start];
		case  7:
			if( start < -(ssize_t)s->Type7.Length || start >= (ssize_t)s->Type7.Length )
				return EmptyString;
			if( start < 0 )
				start  += s->Type7.Length;
			return (const char*)&s->Type7.Payload[start];
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}

	/* Should never reach here. */
	return EmptyString;
	}
/*============================================================================*/
static const char *S_ConstCStr( const s_string_t *s, ssize_t start )
	{
	switch( s->Type )
		{
		default:
			return EmptyString;
		case  0:
			if( s->Type0.Payload == NULL )
				return EmptyString;
			if( start < -(ssize_t)s->Type0.Length || start >= (ssize_t)s->Type0.Length )
				return EmptyString;
			if( start < 0 )
				start  += s->Type0.Length;
			return (const char*)&s->Type0.Payload[start];
		case  1:
			if( start < -(ssize_t)s->Type1.Length || start >= (ssize_t)s->Type1.Length )
				return EmptyString;
			if( start < 0 )
				start  += s->Type1.Length;
			return (const char*)&s->Type1.Payload[start];
		case  2:
			if( start < -(ssize_t)s->Type2.Length || start >= (ssize_t)s->Type2.Length )
				return EmptyString;
			if( start < 0 )
				start  += s->Type2.Length;
			return (const char*)&s->Type2.Payload[start];
		case  4:
			if( s->Type4.Payload == NULL )
				return EmptyString;
			return S_ConstCStr4( s->Type4.Payload, start );
		case  8:
			if( s->Type8.Payload == NULL )
				return EmptyString;
			return S_ConstCStr8( s->Type8.Payload, start );
		case 10:
			if( start < -(ssize_t)s->Type10.Length || start >= (ssize_t)s->Type10.Length )
				return EmptyString;
			if( start < 0 )
				start  += s->Type10.Length;
			return (const char*)&s->Type10.Payload[start];
#if			__SIZEOF_POINTER__ > 2
		case  3:
			if( start < -(ssize_t)s->Type3.Length || start >= (ssize_t)s->Type3.Length )
				return EmptyString;
			if( start < 0 )
				start  += s->Type3.Length;
			return (const char*)&s->Type3.Payload[start];
		case 11:
			if( start < -(ssize_t)s->Type11.Length || start >= (ssize_t)s->Type11.Length )
				return EmptyString;
			if( start < 0 )
				start  += s->Type11.Length;
			return (const char*)&s->Type11.Payload[start];
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}
	return EmptyString;
	}
/*============================================================================*/
static char *S_CStr8( header8_t *s )
	{
	switch( s->Type )
		{
		default:
			return NULL;
		case  1:
			return (char*)s->Type1.Payload;
		case  2:
			return (char*)s->Type2.Payload;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return (char*)s->Type3.Payload;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}

	/* Should never reach here. */
	return NULL;
	}
/*============================================================================*/
static char *S_CStr4( header4_t *s )
	{
	switch( s->Type )
		{
		default:
			return NULL;
		case  1:
			return (char*)s->Type1.Payload;
		case  2:
			return (char*)s->Type2.Payload;
		case  5:
			return (char*)s->Type5.Payload;
		case  6:
			return (char*)s->Type6.Payload;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return (char*)s->Type3.Payload;
		case  7:
			return (char*)s->Type7.Payload;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}

	/* Should never reach here. */
	return NULL;
	}
/*============================================================================*/
static char *S_CStr( s_string_t *s )
	{
	switch( s->Type )
		{
		default:
		case  0:
			return NULL;
		case  1:
			return (char*)s->Type1.Payload;
		case  2:
			return (char*)s->Type2.Payload;
		case  4:
			if( s->Type4.Payload == NULL )
				return NULL;
			return S_CStr4( s->Type4.Payload );
		case  8:
			if( s->Type8.Payload == NULL )
				return NULL;
			return S_CStr8( s->Type8.Payload );
		case 10:
			return (char*)s->Type10.Payload;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return (char*)s->Type3.Payload;
		case 11:
			return (char*)s->Type11.Payload;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}

	/* Should never reach here. */
	return NULL;
	}
/*============================================================================*/
static inline int __attribute__((always_inline)) S_Validate8( const header8_t *s )
	{
	switch( s->Type )
		{
		default:
			return 0;
		case  1:
		case  2:
			return s->Type1.Magic == MAGIC_NUMBER_T1_T2_T5_T6;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return s->Type3.Magic == MAGIC_NUMBER_T3_T7;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}
	return 1;
	}
/*============================================================================*/
static inline int __attribute__((always_inline)) S_Validate4( const header4_t *s )
	{
	switch( s->Type )
		{
		default:
			return 0;
		case  1:
		case  2:
			return s->Type1.Magic == MAGIC_NUMBER_T1_T2_T5_T6;
		case  5:
		case  6:
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return s->Type3.Magic == MAGIC_NUMBER_T3_T7;
		case  7:
			return s->Type7.Magic == MAGIC_NUMBER_T3_T7;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}
	return 1;
	}
/*============================================================================*/
static inline int __attribute__((always_inline)) S_Validate( const s_string_t *s )
	{
	switch( s->Type )
		{
		default:
			return 0;
		case  0:
			return s->Type0.Magic == MAGIC_NUMBER_T0;
		case  1:
		case  2:
			return s->Type1.Magic == MAGIC_NUMBER_T1_T2_T5_T6;
		case  4:
			if( s->Type4.Magic != MAGIC_NUMBER_T4 )
				return 0;
			if( s->Type4.Payload == NULL )
				return 1;
			return S_Validate4( s->Type4.Payload );
		case  8:
			if( s->Type8.Magic != MAGIC_NUMBER_T8 )
				return 0;
			if( s->Type8.Payload == NULL )
				return 1;
			return S_Validate8( s->Type8.Payload );
		case 10:
			return s->Type10.Magic == MAGIC_NUMBER_T10_T11;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return s->Type3.Magic == MAGIC_NUMBER_T3_T7;
		case 11:
			return s->Type11.Magic == MAGIC_NUMBER_T10_T11;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}
	return 1;
	}
/*============================================================================*/
static inline int __attribute__((always_inline)) S_ValidateForWrite8( const header8_t *s )
	{
	switch( s->Type )
		{
		default:
			return 0;
		case  1:
		case  2:
			return s->Type1.Magic == MAGIC_NUMBER_T1_T2_T5_T6;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return s->Type3.Magic == MAGIC_NUMBER_T3_T7;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}
	return 1;
	}
/*============================================================================*/
static inline int __attribute__((always_inline)) S_ValidateForWrite4( const header4_t *s )
	{
	switch( s->Type )
		{
		default:
			return 0;
		case  1:
		case  2:
			return s->Type1.Magic == MAGIC_NUMBER_T1_T2_T5_T6;
		case  5:
		case  6:
			return s->Type5.Magic == MAGIC_NUMBER_T1_T2_T5_T6;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return s->Type3.Magic == MAGIC_NUMBER_T3_T7;
		case  7:
			return s->Type7.Magic == MAGIC_NUMBER_T3_T7;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}
	return 1;
	}
/*============================================================================*/
static inline int __attribute__((always_inline)) S_ValidateForWrite( const s_string_t *s )
	{
	switch( s->Type )
		{
		default:
		case  0:
			return 0;
		case  1:
		case  2:
			return s->Type1.Magic == MAGIC_NUMBER_T1_T2_T5_T6;
		case  4:
			if( s->Type4.Magic != MAGIC_NUMBER_T4 )
				return 0;
			if( s->Type4.Payload == NULL )
				return 1;
			return S_ValidateForWrite4( s->Type4.Payload );
		case  8:
			if( s->Type8.Magic != MAGIC_NUMBER_T8 )
				return 0;
			if( s->Type8.Payload == NULL )
				return 1;
			return S_ValidateForWrite8( s->Type8.Payload );
		case 10:
			return s->Type10.Magic == MAGIC_NUMBER_T10_T11;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return s->Type3.Magic == MAGIC_NUMBER_T3_T7;
		case 11:
			return s->Type11.Magic == MAGIC_NUMBER_T10_T11;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}
	return 1;
	}
/*============================================================================*/
/*============================================================================*/
/*============================================================================*/
/*============================================================================*/
static int S_StrLock( const s_string_t *str )
	{
	int	Result;

	Result = pthread_mutex_lock( &((s_string_t*)str)->Mutex );

	/* Returning 1 if the mutex was taken, 2 if it was already taken previously,
	   -1 in case of error. */
	return Result == 0 ? 1 : Result == EDEADLK ? 2 : S_STATUS_S_STRING_LOCKED;
	}
/*============================================================================*/
int s_strlock( const s_string_t *str )
	{
	if( str == NULL || !S_Validate( str ))
		return -1;

	/* The string is not thread-safe... */
	if( str->Type < 8 )
		/* ...no locking nedded. */
		return 0;

	return S_StrLock( str );
	}
/*============================================================================*/
static int S_StrUnlock( const s_string_t *str )
	{
	return pthread_mutex_unlock( &((s_string_t*)str)->Mutex ) == 0 ? 1 : -1;
	}
/*============================================================================*/
int s_strunlock( const s_string_t *str, int status )
	{
	if( status < 0 || str == NULL || !S_Validate( str ))
		return -1;

	if( str->Type < 8 || status != 1 )
		return status;

	return S_StrUnlock( str );
	}
/*============================================================================*/
static int S_StrLock2( const s_string_t * restrict str1, const s_string_t * restrict str2 )
	{
	pthread_mutex_t		*t1, *t2, *m1, *m2;
	const s_string_t	*s1, *s2;
	int					Result1 = 0, Result2 = 0;

	t1	= str1->Type < 8 ? NULL : &((s_string_t*)str1)->Mutex;
	t2	= str2->Type < 8 ? NULL : &((s_string_t*)str2)->Mutex;

	/* Sort the mutexes by ascending order of address, so we always take the mutexes
	   in the same order and don't cause a deadlock if two threads are trying to take
	   the same mutexes at the same time (solves the "Dining Philosophers Problem"). */
	if( t1 < t2 )
		m1 = t1, m2 = t2, s1 = str1, s2 = str2;
	else
		m1 = t2, m2 = t1, s1 = str2, s2 = str1;

	/* Take the mutexes in a fixed order. */
	if( m1 != NULL && ( Result1 = S_StrLock( s1 )) < 0 )
		return Result1;
	if( m2 != NULL && ( Result2 = S_StrLock( s2 )) < 0 )
		{
		if( Result1 == 1 )
			pthread_mutex_unlock( m1 );
		return Result2;
		}

	return ( Result2 << 2 ) | ( Result1 << 0 );
	}
/*============================================================================*/
int s_strlock2( const s_string_t * restrict str1, const s_string_t * restrict str2 )
	{
	if( str1 == NULL || str2 == NULL || str1 == str2 || !S_Validate( str1 ) || !S_Validate( str2 ))
		return -1;

	return S_StrLock2( str1, str2 );
	}
/*============================================================================*/
static int S_StrUnlock2( const s_string_t *str1, const s_string_t *str2, int status )
	{
	pthread_mutex_t	*t1, *t2, *m1, *m2;

	t1	= str1->Type < 8 ? NULL : &((s_string_t*)str1)->Mutex;
	t2	= str2->Type < 8 ? NULL : &((s_string_t*)str2)->Mutex;

	if( t1 < t2 )
		m1 = t1, m2 = t2;
	else
		m1 = t2, m2 = t1;

	if( m1 != NULL && (( status >> 0 ) & 3 ) == 1 )
		pthread_mutex_unlock( m1 );

	if( m2 != NULL && (( status >> 2 ) & 3 ) == 1 )
		pthread_mutex_unlock( m2 );

	return 0;
	}
/*============================================================================*/
int s_strunlock2( const s_string_t * restrict str1, const s_string_t * restrict str2, int status )
	{
	if( status < 0 || str1 == NULL || str2 == NULL || str1 == str2 || !S_Validate( str1 ) || !S_Validate( str2 ))
		return -1;

	return S_StrUnlock2( str1, str2, status );
	}
/*============================================================================*/
static int S_StrLock3( const s_string_t * restrict str1, const s_string_t * restrict str2, const s_string_t * restrict str3 )
	{
	pthread_mutex_t		*t1, *t2, *t3, *m1, *m2, *m3;
	const s_string_t	*s1, *s2, *s3;
	int					Result1 = 0, Result2 = 0, Result3 = 0;

	t1	= str1->Type < 8 ? NULL : &((s_string_t*)str1)->Mutex;
	t2	= str2->Type < 8 ? NULL : &((s_string_t*)str2)->Mutex;
	t3	= str3->Type < 8 ? NULL : &((s_string_t*)str3)->Mutex;

	/* Sort the mutexes by ascending order of address, so we always take the mutexes
	   in the same order and don't cause a deadlock if two threads are trying to take
	   the same mutexes at the same time (solves the "Dining Philosophers Problem"). */
	if( t2 < t3 )
		{
		if( t1 < t2 )
			m1 = t1, m2 = t2, m3 = t3, s1 = str1, s2 = str2, s3 = str3;
		else if( t1 < t3 )
			m1 = t2, m2 = t1, m3 = t3, s1 = str2, s2 = str1, s3 = str3;
		else
			m1 = t2, m2 = t3, m3 = t1, s1 = str2, s2 = str3, s3 = str1;
		}
	else
		{
		if( t1 < t3 )
			m1 = t1, m2 = t3, m3 = t2, s1 = str1, s2 = str3, s3 = str2;
		else if( t1 < t2 )
			m1 = t3, m2 = t1, m3 = t2, s1 = str3, s2 = str1, s3 = str2;
		else
			m1 = t3, m2 = t2, m3 = t1, s1 = str3, s2 = str2, s3 = str1;
		}

	/* Take the mutexes in a fixed order. */
	if( m1 != NULL && ( Result1 = S_StrLock( s1 )) < 0 )
		return Result1;
	if( m2 != NULL && ( Result2 = S_StrLock( s2 )) < 0 )
		{
		if( Result1 == 1 )
			pthread_mutex_unlock( m1 );
		return Result2;
		}
	if( m3 != NULL && ( Result3 = S_StrLock( s3 )) < 0 )
		{
		if( Result1 == 1 )
			pthread_mutex_unlock( m1 );
		if( Result2 == 1 )
			pthread_mutex_unlock( m2 );
		return Result2;
		}

	return ( Result3 << 4 ) | ( Result2 << 2 ) | ( Result1 << 0 );
	}
/*============================================================================*/
int s_strlock3( const s_string_t * restrict str1, const s_string_t * restrict str2, const s_string_t * restrict str3 )
	{
	if( str1 == NULL || str2 == NULL || str3 == NULL
	 || str1 == str2 || str2 == str3 || str3 == str1
	 || !S_Validate( str1 ) || !S_Validate( str2 ) || !S_Validate( str3 ))
		return -1;

	return S_StrLock3( str1, str2, str3 );
	}
/*============================================================================*/
static int S_StrUnlock3( const s_string_t *str1, const s_string_t *str2, const s_string_t *str3, int status )
	{
	pthread_mutex_t	*t1, *t2, *t3, *m1, *m2, *m3;

	t1	= str1->Type < 8 ? NULL : &((s_string_t*)str1)->Mutex;
	t2	= str2->Type < 8 ? NULL : &((s_string_t*)str2)->Mutex;
	t3	= str3->Type < 8 ? NULL : &((s_string_t*)str3)->Mutex;

	if( t2 < t3 )
		{
		if( t1 < t2 )
			m1 = t1, m2 = t2, m3 = t3;
		else if( t1 < t3 )
			m1 = t2, m2 = t1, m3 = t3;
		else
			m1 = t2, m2 = t3, m3 = t1;
		}
	else
		{
		if( t1 < t3 )
			m1 = t1, m2 = t3, m3 = t2;
		else if( t1 < t2 )
			m1 = t3, m2 = t1, m3 = t2;
		else
			m1 = t3, m2 = t2, m3 = t1;
		}

	if( m1 != NULL && (( status >> 0 ) & 3 ) == 1 )
		pthread_mutex_unlock( m1 );

	if( m2 != NULL && (( status >> 2 ) & 3 ) == 1 )
		pthread_mutex_unlock( m2 );

	if( m3 != NULL && (( status >> 4 ) & 3 ) == 1 )
		pthread_mutex_unlock( m3 );

	return 0;
	}
/*============================================================================*/
int s_strunlock3( const s_string_t * restrict str1, const s_string_t * restrict str2, const s_string_t * restrict str3, int status )
	{
	if( status < 0
	 || str1 == NULL || str2 == NULL || str3 == NULL
	 || str1 == str2 || str2 == str3 || str3 == str1
	 || !S_Validate( str1 ) || !S_Validate( str2 ) || !S_Validate( str3 ))
		return -1;

	return S_StrUnlock3( str1, str2, str3, status );
	}
/*============================================================================*/
int	s_getarea( const s_string_t *str )
	{
	if( str == NULL || !S_Validate( str ))
		return -1;

	return str->Area;
	}
/*============================================================================*/
int	s_gettype( const s_string_t *str )
	{
	if( str == NULL || !S_Validate( str ))
		return -1;

	return str->Type;
	}
/*============================================================================*/
int	s_isreadonly( const s_string_t *str )
	{
	if( str == NULL || !S_Validate( str ))
		return -1;

	if( str->Type == 0 )
		return 1;

	return 0;
	}
/*============================================================================*/
int s_isvalid( const s_string_t *str )
	{
	return str != NULL && S_Validate( str );
	}
/*============================================================================*/
int	s_isdynamic( const s_string_t *str )
	{
	if( str == NULL || !S_Validate( str ))
		return 0;

	return str->Type == 4 || str->Type == 8;
	}
/*============================================================================*/
int	s_isthreadsafe( const s_string_t *str )
	{
	if( str == NULL || !S_Validate( str ))
		return 0;

	return str->Type >= 8;
	}
/*============================================================================*/
ssize_t	s_strmaxlen( const s_string_t *str )
	{
	ssize_t	Result	= -1, LockStatus;

	if( str == NULL || !S_Validate( str ))
		return 0;

	/* This test must be the as efficient as possible so we do not penalize the
	   performance of the s_string types that are not thread-safe. */
	if( str->Type < 8 )
		return S_StrMaxLen( str );

	/* Now we are dealing with threads, so efficiency went south. No need to
	   be paranoid about efficiency. */

	if(( LockStatus = pthread_mutex_lock( &((s_string_t*)str)->Mutex )) == 0 || LockStatus == EDEADLK )
		{
		Result	= S_StrMaxLen( str );
		if( LockStatus == 0 )
			pthread_mutex_unlock( &((s_string_t*)str)->Mutex );
		}

	return Result;
	}
/*============================================================================*/
ssize_t	s_stralloclen( const s_string_t *str )
	{
	ssize_t	Result	= -1, LockStatus;

	if( str == NULL || !S_Validate( str ))
		return 0;

	/* This test must be the as efficient as possible so we do not penalize the
	   performance of the s_string types that are not thread-safe. */
	if( str->Type < 8 )
		return S_StrAllocLen( str );

	/* Now we are dealing with threads, so efficiency went south. No need to
	   be paranoid about efficiency. */

	if(( LockStatus = pthread_mutex_lock( &((s_string_t*)str)->Mutex )) == 0 || LockStatus == EDEADLK )
		{
		Result	= S_StrAllocLen( str );
		if( LockStatus == 0 )
			pthread_mutex_unlock( &((s_string_t*)str)->Mutex );
		}

	return Result;
	}
/*============================================================================*/
ssize_t	s_strlen( const s_string_t *str )
	{
	ssize_t	Result	= -1, LockStatus;

	if( str == NULL || !S_Validate( str ))
		return 0;

	/* This test must be the as efficient as possible so we do not penalize the
	   performance of the s_string types that are not thread-safe. */
	if( str->Type < 8 )
		return S_StrLen( str );

	/* Now we are dealing with threads, so efficiency went south. No need to
	   be paranoid about efficiency. */

	if(( LockStatus = pthread_mutex_lock( &((s_string_t*)str)->Mutex )) == 0 || LockStatus == EDEADLK )
		{
		Result	= S_StrLen( str );
		if( LockStatus == 0 )
			pthread_mutex_unlock( &((s_string_t*)str)->Mutex );
		}

	return Result;
	}
/*============================================================================*/
const char *s_constcstr( const s_string_t *str, ssize_t start )
	{
	int	LockStatus;

	if( str == NULL || !S_Validate( str ))
		return EmptyString;

	/* A thread can only get a pointer to the storage area of a thread-safe s_string
	   if the s_string is already locked by the same thread. */

	/* This is a thread-safe s_string and it is not locked by this thread... */
	if( str->Type >= 8 && ( LockStatus = pthread_mutex_lock( (pthread_mutex_t*)&str->Mutex )) != EDEADLK )
		{
		/* ...and it was not locked by any other thread, so we acquired a lock for it now... */
		if( LockStatus == 0 )
			/* ...that we must release. */
			pthread_mutex_unlock( (pthread_mutex_t*)&str->Mutex );
		/* This task cannot see the s_string contents. */
		return EmptyString;
		}

	return S_ConstCStr( str, start );
	}
/*============================================================================*/
int s_charat( const s_string_t *str, ssize_t index )
	{
	const char	*Ptr;
	int			LockStatus	= 0;
	int			Aux;

	if( str == NULL || !S_Validate( str ))
		return '\0';

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str)) < 0 )
		return -1;

	Ptr = S_ConstCStr( str, index );

	Aux	= (int)*Ptr;

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return Aux;
	}
/*============================================================================*/
ssize_t s_setcharat( s_string_t *str, ssize_t index, int value, int filler )
	{
	ssize_t	UsedLen;
	char	*Ptr;
	int		LockStatus	= 0;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str)) < 0 )
		return -1;

	/* We can change a character beyond the current used length, as long as it
	   is not beyond the maximum length. */
	if( index >= S_StrMaxLen( str ) || index < -( UsedLen = S_StrLen( str )))
		{
		if( LockStatus == 1 )
			S_StrUnlock( str );
		return -1;
		}

	/* 'index' is negative... */
	if( index < 0 )
		/* ...we must revert it, counting from the end to point to the real index. */
		index  += UsedLen;

	if(( Ptr = S_CStr( str )) == NULL )
		{
		if( LockStatus == 1 )
			S_StrUnlock( str );
		return -1;
		}

	/* The character being changed is more than one position beyond the end of the string... */
	if( index > UsedLen )
		{
		/* ...but 'filer' is zero... */
		if( filler == 0 )
			{
			if( LockStatus == 1 )
				S_StrUnlock( str );
			/* ...so the operation will be ignored. */
			return -1;
			}
		/* ...and 'filler' is not zero... */
		else
			/* ...so we will fill the empty space with 'filler'. */
			memset( &Ptr[UsedLen], filler, index - UsedLen );
		}

	Ptr[index]	= (uint8_t)value;

	if( index >= UsedLen )
		{
		UsedLen = index + 1;
		Ptr[UsedLen]	= '\0';
		S_SetUsedLen( str, UsedLen );
		}

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return UsedLen;
	}
/*============================================================================*/
static s_string_t *S_Realloc( s_string_t *str, ssize_t newlen, int copy )
	{
	s_string_t	*NewStr		= NULL;
	ssize_t		NewSize;

	if( str->Type == 4 )
		{
		s_string_t	*OldStr;

		OldStr		= (s_string_t*)str->Type4.Payload;

		if( newlen > 0 )
			{
			NewSize	= _s_calcsize( str->Type4.Counting ? FLAGS_COUNTING : 0, newlen );
			if(( NewStr = malloc( NewSize )) == NULL )
				return NULL;

			_s_string_init( NewStr, 0, newlen, AREA_HEAP, OldStr == NULL ? NULL : S_CStr( OldStr ), NULL );
			}

		if( OldStr != NULL && OldStr->Area == AREA_HEAP )
			{
			if( OldStr->Type >= 5 && OldStr->Type <= 7 && OldStr->RefCount > 1 )
				OldStr->RefCount--;
			else
				free( OldStr );
			}

		str->Type4.Payload	= (header4_t*)NewStr;
		}
	else
		{
		int	Counting;

		Counting	= str->Type >= 5 && str->Type <= 7;

		if( newlen > 0 )
			{
			NewSize	= _s_calcsize( Counting ? FLAGS_COUNTING : 0, newlen );
			if(( NewStr = malloc( NewSize )) == NULL )
				return NULL;

			_s_string_init( NewStr, 0, newlen, AREA_HEAP, str == NULL ? NULL : S_CStr( str ), NULL );
			}

		if( str != NULL && str->Area == AREA_HEAP )
			{
			if( Counting && str->RefCount > 1 )
				str->RefCount--;
			else
				free( str );
			}
		}

	return NewStr;
	}
/*============================================================================*/
ssize_t s_appendchar( s_string_t *str, int value )
	{
	ssize_t	UsedLen, AllocLen;
	char	*Ptr;
	int		LockStatus	= 0;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str)) < 0 )
		return -1;

	UsedLen		= S_StrLen( str );
	AllocLen	= S_StrAllocLen( str );

	if( str->Type == 4 && UsedLen + 1 > AllocLen )
		{
		S_Realloc( str, UsedLen + 1 + REALLOC_SLACK, 1 );
		AllocLen	= S_StrAllocLen( str );
		}

	/* We cannot grow the string beyond its maximum length. */
	if( UsedLen >= AllocLen || ( Ptr = S_CStr( str )) == NULL )
		{
		if( LockStatus == 1 )
			S_StrUnlock( str );
		return -1;
		}

	Ptr[UsedLen]		= (uint8_t)value;

	UsedLen++;

	Ptr[UsedLen]	= '\0';
	S_SetUsedLen( str, UsedLen );

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return UsedLen;
	}
/*=========================================================================*//**
<pre><samp>
s_truncate
+--------------------------------------------------------------------------------
|            ln                   ln               ln = len
|        +---+---+            +---+
|str:    | A | B |        =>  | A |
|        +---+---+            +---+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
ssize_t s_truncate( s_string_t * restrict str, ssize_t len )
	{
	ssize_t	UsedLen;
	char	*Ptr;
	int		LockStatus	= 0;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str)) < 0 )
		return -1;

	UsedLen = S_StrLen( str );

	/* The new length is longer than the current length... */
	if( len >= UsedLen )
		{
		if( LockStatus == 1 )
			S_StrUnlock( str );
		/* ...nothing to be done. */
		return UsedLen;
		}

	if( len < -UsedLen )
		len		= 0;
	else if( len < 0 )
		len	   += UsedLen;

	if(( Ptr = S_CStr( str )) == NULL )
		{
		if( LockStatus == 1 )
			S_StrUnlock( str );
		return -1;
		}

	Ptr[len]	= '\0';

	S_SetUsedLen( str, len );

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return len;
	}
/*============================================================================*/
ssize_t s_strfit( s_string_t *str, ssize_t length )
	{
	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	if( str->Type != 4 )
		return s_truncate( str, length );

	if( S_Realloc( str, length, 1 ) == NULL )
		return -1;

	return 1;
	}
/*=========================================================================*//**
<pre><samp>
s_delete_e
+--------------------------------------------------------------------------------
|            ss  se               ss               ss = strstart
|        +---+---+---+        +---+---+            se = strend
|str:    | A | B | C |    =>  | A | C |
|        +---+---+---+        +---+---+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
ssize_t s_delete_e( s_string_t * restrict str, ssize_t start, ssize_t end )
	{
	ssize_t	UsedLen;
	char	*Ptr;
	int		LockStatus	= 0;

	/* Either the s_string is invalid or it cannot be changed... */
	if( str == NULL || !S_ValidateForWrite( str ))
		/* ...that's an error. */
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	UsedLen = S_StrLen( str );

	/* Either the portion to remove begins after the end of the string or
	   it ends before the beginning of the string... */
	if( start >= UsedLen || end < -UsedLen )
		{
		if( LockStatus == 1 )
			S_StrUnlock( str );
		/* ...the string won't be changed. */
		return 0;
		}

	/* The portion to remove begins before the beginning of the string... */
	if( start < -UsedLen )
		/* ...let's adjust the beginning. */
		start	= 0;
	/* 'start' is negative... */
	else if( start < 0 )
		/* ...let's normalize it counting from the end of the string. */
		start  += UsedLen;

	/* The portion to remove ends after the end of the string... */
	if( end >= UsedLen )
		/* ...let's adjust the end. */
		end		= UsedLen - 1;
	/* 'end' is negative... */
	else if( end < 0 )
		/* ...let's normalize it counting from the end of the string. */
		end	   += UsedLen;

	/* The portion to remove ends before its beginning... */
	if( end < start )
		{
		if( LockStatus == 1 )
			S_StrUnlock( str );
		/* ..the string  won't be changed. */
		return 0;
		}

	/* Get the pointer to the storage area. But is is invalid... */
	if(( Ptr = S_CStr( str )) == NULL )
		{
		if( LockStatus == 1 )
			S_StrUnlock( str );
		/* ...there's nothing we can do, it is an error. */
		return -1;
		}

	/* Move the remaining of the string after the portion to be removed
	   to be right at the beginning of the portion to be removed. */
	memmove( &Ptr[start], &Ptr[end + 1], UsedLen - end - 1 );

	/* Adjust the resulting used length of the string. */
	UsedLen		   -= end - start + 1;

	/* Terminates the string at its new end. */
	Ptr[UsedLen]	= '\0';

	/* Update the used length of the string. */
	S_SetUsedLen( str, UsedLen );

	if( LockStatus == 1 )
		S_StrUnlock( str );

	/* Return how many characters were effectively removed. */
	return end - start + 1;
	}
/*=========================================================================*//**
<pre><samp>
s_delete_l
+--------------------------------------------------------------------------------
|            ss                       ss               ss = strstart
|        +---+-------+---+        +---+---+
|str:    | A |   B   | C |    =>  | A | C |
|        +---+-------+---+        +---+---+
|            +--len--+
|
+-------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*=========================================================================*//**
s_delete_l Tested OK!!!
*//*==========================================================================*/
ssize_t s_delete_l( s_string_t * restrict str, ssize_t start, ssize_t len )
	{
	ssize_t	UsedLen;
	char	*Ptr;
	int			LockStatus	= 0;

	/* Either the s_string is invalid or it cannot be changed... */
	if( str == NULL || !S_ValidateForWrite( str ))
		/* ...that's an error. */
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	UsedLen = S_StrLen( str );

	/* Either the portion to remove begins after the end of the string or
	   its length is zero... */
	if( start >= UsedLen || len <= 0 )
		{
		if( LockStatus == 1 )
			S_StrUnlock( str );
		return 0;
		}

	/* The portion to remove begins before the beginning of the string... */
	if( start < -UsedLen )
		{
		/* ...let's adjust the length... */
		if(( len += start + UsedLen ) <= 0 )
			{
			if( LockStatus == 1 )
				S_StrUnlock( str );
			return 0;
			}
		/* ...and the beginning. */
		start	= 0;
		}
	/* 'start' is negative... */
	else if( start < 0 )
		/* ...let's normalize it counting from the end of the string. */
		start  += UsedLen;

	if( start + len > UsedLen || start + len < 0 ) /* start + len < 0 could happen due to overflow. */
		len	= UsedLen - start;

	/* Get the pointer to the storage area. But is is invalid... */
	if(( Ptr = S_CStr( str )) == NULL )
		{
		if( LockStatus == 1 )
			S_StrUnlock( str );
		/* ...there's nothing we can do, it is an error. */
		return -1;
		}

	memmove( &Ptr[start], &Ptr[start+len], UsedLen - start - len );

	/* Adjust the resulting used length of the string. */
	UsedLen	   -= len;

	/* Terminates the string at its new end. */
	Ptr[UsedLen]	= '\0';

	/* Update the used length of the string. */
	S_SetUsedLen( str, UsedLen );

	if( LockStatus == 1 )
		S_StrUnlock( str );

	/* Return how many characters were effectively removed. */
	return len;
	}
/*=========================================================================*//**
<pre><samp>
s_strcat
+--------------------------------------------------------------------------------
|            ss                   ss                ss = srcstart
|        +---+---+            +---+---+
|src:    | A | B |            | A | B |
|        +---+---+            +---+---+
|                    =>
|        +---+                +---+---+
|dst:    | C |                | C | B |
|        +---+                +---+---+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
ssize_t s_strcat( s_string_t *dst, const s_string_t *src, ssize_t sstart )
	{
	ssize_t		DstAllocLen, DstUsedLen;
	ssize_t		SrcUsedLen;
	char		*DstPtr;
	const char	*SrcPtr;
	ssize_t		BytesToCopy;
	int			LockStatus	= 0;

	if( src == NULL || dst == NULL || !S_Validate( src )  || !S_ValidateForWrite( dst ))
		return -1;

	if(( src->Type >= 8 || dst->Type >= 8 ) && ( LockStatus = S_StrLock2( dst, src )) < 0 )
		return -1;

	DstUsedLen	= S_StrLen( dst );
	SrcUsedLen	= S_StrLen( src );

	/* The source string is empty... */
	if( SrcUsedLen > 0 && sstart >= -SrcUsedLen && sstart < SrcUsedLen )
		{
		if( sstart < 0 )
			sstart += SrcUsedLen;

		DstAllocLen	= S_StrAllocLen( dst );

		if( dst->Type == 4 && DstUsedLen + SrcUsedLen - sstart > DstAllocLen )
			{
			S_Realloc( dst, DstUsedLen + SrcUsedLen - sstart + REALLOC_SLACK, 1 );
			DstAllocLen	= S_StrAllocLen( dst );
			}

		DstPtr		= S_CStr( dst );
		SrcPtr		= S_ConstCStr( src, sstart );

		/* Calculate how many bytes will be copied. */
		BytesToCopy	= ssmin( DstAllocLen - DstUsedLen, SrcUsedLen - sstart );

		memcpy( DstPtr + DstUsedLen, SrcPtr, BytesToCopy );

		DstUsedLen += BytesToCopy;

		/* Terminate the new resulting string. */
		DstPtr[DstUsedLen]	= '\0';

		/* Update the new length of the string. */
		S_SetUsedLen( dst, DstUsedLen );
		}

	if( LockStatus > 0 )
		S_StrUnlock2( dst, src, LockStatus );

	return DstUsedLen;
	}
/*=========================================================================*//**
<pre><samp>
s_strcat_c
+--------------------------------------------------------------------------------
|
|        +---+                +---+
|src:    | A |                | A |
|        +---+                +---+
|                    =>
|        +---+                +---+---+
|dst:    | C |                | C | A |
|        +---+                +---+---+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_strcat_c( s_string_t *dst, const char *src )
	{
	ssize_t		DstAllocLen, DstUsedLen;
	ssize_t		SrcUsedLen;
	char		*DstPtr;
	ssize_t		BytesToCopy;
	int			LockStatus	= 0;

	if( src == NULL || dst == NULL || !S_ValidateForWrite( dst ))
		return -1;

	if( dst->Type >= 8 && ( LockStatus = S_StrLock( dst )) < 0 )
		return -1;

	DstUsedLen	= S_StrLen( dst );

	/* The source is a null pointer or it is an empty string... */
	if(( SrcUsedLen	= strlen( src )) > 0 )
		{
		DstAllocLen	= S_StrAllocLen( dst );

		if( dst->Type == 4 && DstUsedLen + SrcUsedLen > DstAllocLen )
			{
			S_Realloc( dst, DstUsedLen + SrcUsedLen + REALLOC_SLACK, 1 );
			DstAllocLen	= S_StrAllocLen( dst );
			}

		DstPtr		= S_CStr( dst );

		/* Calculate how many bytes will be copied. */
		BytesToCopy	= ssmin( DstAllocLen - DstUsedLen, SrcUsedLen );

		memcpy( DstPtr + DstUsedLen, src, BytesToCopy );

		DstUsedLen += BytesToCopy;

		/* Terminate the new resulting string. */
		DstPtr[DstUsedLen]	= '\0';

		/* Update the new length of the string. */
		S_SetUsedLen( dst, DstUsedLen );
		}

	if( LockStatus == 1 )
		S_StrUnlock( dst );

	return DstUsedLen;
	}
/*=========================================================================*//**
<pre><samp>
s_strlcat
+--------------------------------------------------------------------------------
|            ss                         ss                ss = srcstart
|        +---+-------+---+          +---+-------+---+
|src:    | A |   B   | C |          | A |   B   | C |
|        +---+-------+---+          +---+-------+---+
|                                       +-------+     <- len - s_strlen(dst)
|
|                            =>
|                                   +----len----+
|        +---+                      +---+-------+
|dst:    | D |                      | D |   B   |
|        +---+                      +---+-------+
|
+_-------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_strlcat( s_string_t *dst, const s_string_t *src, ssize_t srcstart, ssize_t len )
	{
	ssize_t		ResultLen, DstUsedLen, DstAllocLen;
	ssize_t		SrcUsedLen;
	char		*DstPtr;
	const char	*SrcPtr;
	ssize_t		BytesToCopy;
	int			LockStatus	= 0;

	if( src == NULL || dst == NULL || !S_Validate( src ) || !S_ValidateForWrite( dst ))
		return -1;

	if(( dst->Type >= 8 || dst->Type >= 8 ) && ( LockStatus = S_StrLock2( dst, src )) < 0 )
		return -1;

	DstUsedLen	= S_StrLen( dst );

	/* 'len' is shorter than the current destination length... */
	if( len <= DstUsedLen || ( SrcUsedLen = S_StrLen( src )) == 0 || srcstart >= SrcUsedLen )
		{
		if( LockStatus > 0 )
			S_StrUnlock2( dst, src, LockStatus );
		/* ...there is nothing to be done. */
		return DstUsedLen;
		}

	if( srcstart < -SrcUsedLen )
		{
		if( LockStatus > 0 )
			S_StrUnlock2( dst, src, LockStatus );
		return -1;
		}

	if( srcstart < 0 )
		srcstart+= SrcUsedLen;

	DstAllocLen	= S_StrAllocLen( dst );

	if( dst->Type == 4 && DstUsedLen + SrcUsedLen - srcstart > DstAllocLen )
		{
		S_Realloc( dst, DstUsedLen + SrcUsedLen - srcstart + REALLOC_SLACK, 1 );
		DstAllocLen	= S_StrAllocLen( dst );
		}

	ResultLen	= ssmin( len, DstAllocLen );

	DstPtr		= S_CStr( dst );
	SrcPtr		= S_ConstCStr( src, srcstart );

	/* Calculate how many bytes will be copied. */
	BytesToCopy	= ssmin( ResultLen - DstUsedLen, SrcUsedLen - srcstart );

	memcpy( DstPtr + DstUsedLen, SrcPtr, BytesToCopy );

	DstUsedLen += BytesToCopy;

	/* Terminate the new resulting string. */
	DstPtr[DstUsedLen]	= '\0';

	/* Update the new length of the string. */
	S_SetUsedLen( dst, DstUsedLen );

	if( LockStatus > 0 )
		S_StrUnlock2( dst, src, LockStatus );

	return DstUsedLen;
	}
/*=========================================================================*//**
<pre><samp>
s_strlcat_c
+--------------------------------------------------------------------------------
|
|        +-------+---+              +-------+---+
|src:    |   A   | B |              |   A   | B |
|        +-------+---+              +-------+---+
|                                   +-------+     <- len - s_strlen(dst)
|
|                            =>
|
|        +---+ <- s_strlen(dst)     +----len----+
|        +---+                      +---+-------+
|dst:    | C |                      | C |   A   |
|        +---+                      +---+-------+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_strlcat_c( s_string_t *dst, const char *src, ssize_t len )
	{
	ssize_t		ResultLen, DstUsedLen, DstAllocLen;
	ssize_t		SrcUsedLen;
	char		*DstPtr;
	ssize_t		BytesToCopy;
	int			LockStatus	= 0;

	if( src == NULL || dst == NULL || !S_ValidateForWrite( dst ))
		return -1;

	if( dst->Type >= 8 && ( LockStatus = S_StrLock( dst )) < 0 )
		return -1;

	DstUsedLen	= S_StrLen( dst );

	/* 'len' is shorter than the current destination length... */
	if( len > DstUsedLen && ( SrcUsedLen = strlen( src )) > 0 )
		{
		SrcUsedLen	= strlen( src );

		DstAllocLen	= S_StrAllocLen( dst );

		if( dst->Type == 4 && DstUsedLen + SrcUsedLen > DstAllocLen )
			{
			S_Realloc( dst, DstUsedLen + SrcUsedLen + REALLOC_SLACK, 1 );
			DstAllocLen	= S_StrAllocLen( dst );
			}

		ResultLen	= ssmin( len, S_StrAllocLen( dst ));

		DstPtr		= S_CStr( dst );

		/* Calculate how many bytes will be copied. */
		BytesToCopy	= ssmin( ResultLen - DstUsedLen, SrcUsedLen );

		memcpy( DstPtr + DstUsedLen, src, BytesToCopy );

		DstUsedLen += BytesToCopy;

		/* Terminate the new resulting string. */
		DstPtr[DstUsedLen]	= '\0';

		/* Update the new length of the string. */
		S_SetUsedLen( dst, DstUsedLen );
		}

	if( LockStatus == 1 )
		S_StrUnlock( dst );

	return DstUsedLen;
	}
/*=========================================================================*//**
<pre><samp>
s_strncat
+--------------------------------------------------------------------------------
|            ss                           ss                ss = srcstart
|        +---+-------+---+            +---+-------+---+
|src:    | A |   B   | C |            | A |   B   | C |
|        +---+-------+---+            +---+-------+---+
|            +--len--+                    +--len--+
|                            =>
|                                         +--len--+
|        +---+                        +---+-------+
|dst:    | D |                        | D |   B   |
|        +---+                        +---+-------+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_strncat( s_string_t *dst, const s_string_t *src, ssize_t srcstart, ssize_t len )
	{
	ssize_t		DstAllocLen, DstUsedLen;
	ssize_t		SrcUsedLen;
	char		*DstPtr;
	const char	*SrcPtr;
	ssize_t		BytesToCopy;
	int			LockStatus	= 0;

	if( src == NULL || dst == NULL || !S_Validate( src ) || !S_ValidateForWrite( dst ))
		return -1;

	if(( dst->Type >= 8 || src->Type >= 8 ) && ( LockStatus = S_StrLock2( dst, src )) < 0 )
		return -1;

	DstUsedLen	= S_StrLen( dst );

	/* The number of bytes to copy is zero... */
	if( len <= 0 || ( SrcUsedLen = S_StrLen( src )) == 0 )
		{
		if( LockStatus > 0 )
			S_StrUnlock2( dst, src, LockStatus );
		/* ...the destination will not be modified. */
		return DstUsedLen;
		}

	if( srcstart >= SrcUsedLen )
		{
		if( LockStatus > 0 )
			S_StrUnlock2( dst, src, LockStatus );
		return DstUsedLen;
		}

	if( srcstart < -SrcUsedLen )
		{
		if( LockStatus > 0 )
			S_StrUnlock2( dst, src, LockStatus );
		return -1;
		}

	if( srcstart < 0 )
		srcstart+= SrcUsedLen;

	DstAllocLen	= S_StrAllocLen( dst );

	if( dst->Type == 4 && DstUsedLen + SrcUsedLen - srcstart > DstAllocLen )
		{
		S_Realloc( dst, DstUsedLen + SrcUsedLen - srcstart + REALLOC_SLACK, 1 );
		DstAllocLen	= S_StrAllocLen( dst );
		}

	DstPtr		= S_CStr( dst );
	SrcPtr		= S_ConstCStr( src, srcstart );

	/* Calculate how many bytes will be copied. */
	BytesToCopy	= ssmin( DstAllocLen - DstUsedLen, ssmin( SrcUsedLen - srcstart, len ));

	memcpy( DstPtr + DstUsedLen, SrcPtr, BytesToCopy );

	DstUsedLen += BytesToCopy;

	/* Terminate the new resulting string. */
	DstPtr[DstUsedLen]	= '\0';

	/* Update the new length of the string. */
	S_SetUsedLen( dst, DstUsedLen );

	if( LockStatus > 0 )
		S_StrUnlock2( dst, src, LockStatus );

	return DstUsedLen;
	}
/*=========================================================================*//**
<pre><samp>
s_strncat_c
+--------------------------------------------------------------------------------
|
|        +-------+---+            +-------+---+
|src:    |   A   | B |            |   A   | B |
|        +-------+---+            +-------+---+
|        +--len--+                +--len--+
|                        =>
|                                     +--len--+
|        +---+                    +---+-------+
|dst:    | C |                    | C |   A   |
|        +---+                    +---+-------+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_strncat_c( s_string_t *dst, const char *src, ssize_t len )
	{
	ssize_t		DstAllocLen, DstUsedLen;
	ssize_t		SrcUsedLen;
	char		*DstPtr;
	ssize_t		BytesToCopy;
	int			LockStatus	= 0;

	if( src == NULL || dst == NULL || !S_ValidateForWrite( dst ))
		return -1;

	if( dst->Type >= 8 && ( LockStatus = S_StrLock( dst )) < 0 )
		return -1;

	DstUsedLen	= S_StrLen( dst );

	/* The number of bytes to copy is zero... */
	if( len > 0 && ( SrcUsedLen = strlen( src )) > 0 )
		{
		DstAllocLen	= S_StrAllocLen( dst );

		if( dst->Type == 4 && DstUsedLen + SrcUsedLen > DstAllocLen )
			{
			S_Realloc( dst, DstUsedLen + SrcUsedLen + REALLOC_SLACK, 1 );
			DstAllocLen	= S_StrAllocLen( dst );
			}

		DstPtr		= S_CStr( dst );

		/* Calculate how many bytes will be copied. */
		BytesToCopy	= ssmin( DstAllocLen - DstUsedLen, ssmin( SrcUsedLen, len ));

		memcpy( DstPtr + DstUsedLen, src, BytesToCopy );

		DstUsedLen += BytesToCopy;

		/* Terminate the new resulting string. */
		DstPtr[DstUsedLen]	= '\0';

		/* Update the new length of the string. */
		S_SetUsedLen( dst, DstUsedLen );
		}

	if( LockStatus == 1 )
		S_StrUnlock( dst );

	return DstUsedLen;
	}
/*=========================================================================*//**
<pre><samp>
s_strcpy
+--------------------------------------------------------------------------------
|            ss               ss                ss = srcstart
|        +---+---+        +---+---+
|src:    | A | B |        | A | B |
|        +---+---+        +---+---+
|                    =>
|                         +---+
|dst:      ?              | B |
|                         +---+
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_strcpy( s_string_t * restrict dst, const s_string_t * restrict src, ssize_t srcstart )
	{
	ssize_t		DstAllocLen;
	ssize_t		SrcUsedLen;
	char		*DstPtr;
	const char	*SrcPtr;
	ssize_t		BytesToCopy;
	int			LockStatus	= 0;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( dst == src || dst == NULL || src == NULL || !S_ValidateForWrite( dst ) || !S_Validate( src ))
		return -1;

	if(( dst->Type >= 8 || src->Type >= 8 ) && ( LockStatus = S_StrLock2( dst, src )) < 0 )
		return -1;

	SrcUsedLen	= S_StrLen( src );
	DstPtr		= S_CStr( dst );

	/* The source is an empty string... */
	if( SrcUsedLen == 0 || srcstart >= SrcUsedLen )
		/* ...so the destination string will be emptied. */
		{
		DstPtr[0]	= '\0';
		S_SetUsedLen( dst, 0 );
		if( LockStatus > 0 )
			S_StrUnlock2( dst, src, LockStatus );
		return 0;
		}

	if( srcstart < -SrcUsedLen )
		{
		if( LockStatus > 0 )
			S_StrUnlock2( dst, src, LockStatus );
		return -1;
		}

	if( srcstart < 0 )
		srcstart+= SrcUsedLen;

	DstAllocLen	= S_StrAllocLen( dst );

	if( SrcUsedLen > DstAllocLen && dst->Type == 4 )
		{
		S_Realloc( dst, SrcUsedLen + REALLOC_SLACK, 0 );
		DstAllocLen	= S_StrAllocLen( dst );
		DstPtr		= S_CStr( dst );
		}

	SrcPtr		= S_ConstCStr( src, srcstart );

	/* Calculate how many bytes will be copied. */
	BytesToCopy	= ssmin( DstAllocLen, SrcUsedLen - srcstart );

	memcpy( DstPtr, SrcPtr, BytesToCopy );

	/* Terminate the new resulting string. */
	DstPtr[BytesToCopy]	= '\0';

	/* Update the new length of the string. */
	S_SetUsedLen( dst, BytesToCopy );

	if( LockStatus > 0 )
		S_StrUnlock2( dst, src, LockStatus );

	return BytesToCopy;
	}
/*=========================================================================*//**
<pre><samp>
s_strcpy_c
+--------------------------------------------------------------------------------
|
|        +---+            +---+
|src:    | A |            | A |
|        +---+            +---+
|                    =>
|                         +---+
|dst:      ?              | A |
|                         +---+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_strcpy_c( s_string_t * restrict dst, const char * restrict src )
	{
	ssize_t		DstAllocLen;
	ssize_t		SrcUsedLen;
	char		*DstPtr;
	ssize_t		BytesToCopy;
	int			LockStatus	= 0;

	if( src == NULL || dst == NULL || !S_ValidateForWrite( dst ))
		return -1;

	if( dst->Type >= 8 && ( LockStatus = S_StrLock( dst )) < 0 )
		return -1;

	SrcUsedLen	= strlen( src );
	DstAllocLen	= S_StrAllocLen( dst );

	if( SrcUsedLen > DstAllocLen && dst->Type == 4 )
		{
		if( S_Realloc( dst, SrcUsedLen + REALLOC_SLACK, 0 ) == NULL )
			return -1;
		DstAllocLen	= S_StrAllocLen( dst );
		}

	DstPtr		= S_CStr( dst );

	if( SrcUsedLen == 0 )
		/* ...so the destination string will be emptied. */
		{
		DstPtr[0]	= '\0';
		S_SetUsedLen( dst, 0 );
		if( LockStatus == 1 )
			S_StrUnlock( dst );
		return 0;
		}

	/* Calculate how many bytes will be copied. */
	BytesToCopy	= ssmin( DstAllocLen, SrcUsedLen );

	memcpy( DstPtr, src, BytesToCopy );

	/* Terminate the new resulting string. */
	DstPtr[BytesToCopy]	= '\0';

	/* Update the new length of the string. */
	S_SetUsedLen( dst, BytesToCopy );

	if( LockStatus == 1 )
		S_StrUnlock( dst );

	return BytesToCopy;
	}
/*=========================================================================*//**
<pre><samp>
s_strlcpy
+--------------------------------------------------------------------------------
|            ss                       ss                ss = srcstart
|        +---+-------+---+        +---+-------+---+
|src:    | A |   B   | C |        | A |   B   | C |
|        +---+-------+---+        +---+-------+---+
|            +--len--+                +--len--+
|                            =>
|                                 +--len--+
|                                 +-------+
|dst:      ?                      |   B   |
|                                 +-------+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_strlcpy( s_string_t * restrict dst, const s_string_t * restrict src, ssize_t srcstart, ssize_t len )
	{
	ssize_t		DstAllocLen;
	ssize_t		SrcUsedLen;
	char		*DstPtr;
	const char	*SrcPtr;
	ssize_t		BytesToCopy;
	int			LockStatus	= 0;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( dst == src || src == NULL || dst == NULL || !S_Validate( src ) || !S_ValidateForWrite( dst ))
		return -1;

	if(( dst->Type >= 8 || src->Type >= 8 ) && ( LockStatus = S_StrLock2( dst, src )) < 0 )
		return -1;

	DstPtr		= S_CStr( dst );

	/* The source is an empty string... */
	if( len <= 0 || ( SrcUsedLen = S_StrLen( src )) == 0 || srcstart >= SrcUsedLen )
		/* ...so the destination string will be emptied. */
		{
		DstPtr[0]	= '\0';
		S_SetUsedLen( dst, 0 );
		if( LockStatus > 0 )
			S_StrUnlock2( dst, src, LockStatus );
		return 0;
		}

	if( srcstart < -SrcUsedLen )
		{
		if( LockStatus > 0 )
			S_StrUnlock2( dst, src, LockStatus );
		return -1;
		}

	if( srcstart < 0 )
		srcstart+= SrcUsedLen;

	DstAllocLen	= S_StrAllocLen( dst );
	BytesToCopy	= ssmin( len, SrcUsedLen - srcstart );

	if( BytesToCopy > DstAllocLen && dst->Type == 4 )
		{
		S_Realloc( dst, BytesToCopy + REALLOC_SLACK, 0 );
		DstAllocLen	= S_StrAllocLen( dst );
		DstPtr		= S_CStr( dst );
		}

	SrcPtr		= S_ConstCStr( src, srcstart );

	/* Calculate how many bytes will be copied. */
	BytesToCopy	= ssmin( len, ssmin( DstAllocLen, SrcUsedLen - srcstart ));

	memcpy( DstPtr, SrcPtr, BytesToCopy );

	/* Terminate the new resulting string. */
	DstPtr[BytesToCopy]	= '\0';

	/* Update the new length of the string. */
	S_SetUsedLen( dst, BytesToCopy );

	if( LockStatus > 0 )
		S_StrUnlock2( dst, src, LockStatus );

	return BytesToCopy;
	}
/*=========================================================================*//**
<pre><samp>
s_strlcpy_c
+--------------------------------------------------------------------------------
|
|        +-------+---+        +-------+---+
|src:    |   A   | B |        |   A   | B |
|        +-------+---+        +-------+---+
|        +--len--+            +--len--+
|                        =>
|                             +--len--+
|                             +-------+
|dst:        ?                |   A   |
|                             +-------+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_strlcpy_c( s_string_t * restrict dst, const char * restrict src, ssize_t len )
	{
	ssize_t		DstAllocLen;
	ssize_t		SrcUsedLen;
	char		*DstPtr;
	ssize_t		BytesToCopy	= 0;
	int			LockStatus	= 0;

	if( src == NULL || dst == NULL || !S_ValidateForWrite( dst ))
		return -1;

	if( dst->Type >= 8 && ( LockStatus = S_StrLock( dst )) < 0 )
		return -1;

	DstPtr		= S_CStr( dst );

	/* The source is a null pointer or it is an empty string... */
	if( len > 0 && ( SrcUsedLen = strlen( src )) > 0 )
		/* ...so the destination string will be emptied. */
		{
		DstAllocLen	= S_StrAllocLen( dst );
		BytesToCopy	= ssmin( len, SrcUsedLen );

		if( BytesToCopy > DstAllocLen && dst->Type == 4 )
			{
			S_Realloc( dst, BytesToCopy + REALLOC_SLACK, 0 );
			DstAllocLen	= S_StrAllocLen( dst );
			DstPtr		= S_CStr( dst );
			}

		/* Calculate how many bytes will be copied. */
		BytesToCopy	= ssmin( len, ssmin( DstAllocLen, SrcUsedLen ));

		memcpy( DstPtr, src, BytesToCopy );
		}

	/* Terminate the new resulting string. */
	DstPtr[BytesToCopy]	= '\0';

	/* Update the new length of the string. */
	S_SetUsedLen( dst, BytesToCopy );

	if( LockStatus == 1 )
		S_StrUnlock( dst );

	return BytesToCopy;
	}
/*============================================================================*/
/*  Deprecated. In the C library implementation it is less safe than strlcpy. In
	our implementation both would be equivalent.

ssize_t s_strncpy( s_string_t * restrict dst, const s_string_t * restrict src, size_t len )
	{
	return 0;
	}
*/
/*============================================================================*/
int s_strcmp( const s_string_t *s1, ssize_t s1start, const s_string_t *s2, ssize_t s2start )
	{
	const char	*s1Ptr;
	const char	*s2Ptr;
	ssize_t		Index;
	ssize_t		Len;
	ssize_t		s1Len, s2Len;
	int			Result	= 0, LockStatus	= 0;

	if( s1 == NULL || !S_Validate( s1 ) || s2 == NULL || !S_Validate( s2 ))
		return SSIZE_T_MIN;

	if(( s1->Type >= 8 || s2->Type >= 8 ) && ( LockStatus = S_StrLock2( s1, s2 )) < 0 )
		return SSIZE_T_MIN;

	s1Len		= S_StrLen( s1 );
	s2Len		= S_StrLen( s2 );

	/* Both 's2' and 's1' are empty strings... */
	if( s1Len == 0 && s2Len == 0 )
		Result	= 0;
	else if( s1Len == 0 )
		Result	= -1;
	else if( s2Len == 0 )
		Result	= +1;
	else
		{
		if( s1start < -s1Len || s1start >= s1Len )
			s1start		= s1Len;
		else if( s1start < 0 )
			s1start    += s1Len;

		if( s2start < -s2Len || s2start >= s2Len )
			s2start		= s2Len;
		else if( s2start < 0 )
			s2start    += s2Len;

		Len			= ssmin( s2Len - s2start, s1Len - s1start ) + 1;

		s2Ptr		= S_ConstCStr( s2, s2start );
		s1Ptr		= S_ConstCStr( s1, s1start );

		for( Index = 0; Index < Len; Index++ )
			if( s1Ptr[Index] != s2Ptr[Index] )
				{
				Result	= s1Ptr[Index] - s2Ptr[Index] < 0 ? -( Index + 1 ) : ( Index + 1 );
				break;
				}
		}

	if( LockStatus > 0 )
		S_StrUnlock2( s1, s2, LockStatus );

	return Result;
	}
/*============================================================================*/
int s_strcmp_c( const s_string_t *s1, ssize_t s1start, const char *s2 )
	{
	const char	*s1Ptr;
	ssize_t		Index;
	ssize_t		Len;
	ssize_t		s1Len, s2Len;
	int			Result	= 0, LockStatus	= 0;

	if( s1 == NULL || !S_Validate( s1 ) || s2 == NULL )
		return SSIZE_T_MIN;

	if( s1->Type >= 8 && ( LockStatus = S_StrLock( s1 )) < 0 )
		return SSIZE_T_MIN;

	s1Len		= S_StrLen( s1 );
	s2Len		= strlen( s2 );

	/* Both 's2' and 's1' are empty strings... */
	if( s1Len == 0 && s2Len == 0 )
		/* ...so they are equal. */
		Result	= 0;
	else if( s1Len == 0 )
		Result	= -1;
	else if( s2Len == 0 )
		Result	= +1;
	else
		{
		if( s1start < -s1Len || s1start >= s1Len )
			s1start	= s1Len;
		else if( s1start < 0 )
			s1start    += s1Len;

		Len			= ssmin( s2Len, s1Len - s1start ) + 1;

		s1Ptr		= S_ConstCStr( s1, s1start );

		for( Index = 0; Index < Len; Index++ )
			if( s1Ptr[Index] != s2[Index] )
				{
				Result	= s1Ptr[Index] - s2[Index] < 0 ? -( Index + 1 ) : ( Index + 1 );
				break;
				}
		}

	if( LockStatus == 1 )
		S_StrUnlock( s1 );

	return Result;
	}
/*============================================================================*/
int c_strcmp_s( const char *s1, const s_string_t *s2, ssize_t s2start )
	{
	const char	*s2Ptr;
	ssize_t		Index;
	ssize_t		Len;
	ssize_t		s1Len, s2Len;
	int			Result	= 0, LockStatus	= 0;

	if( s1 == NULL || s2 == NULL || !S_Validate( s2 ))
		return SSIZE_T_MIN;

	if( s2->Type >= 8 && ( LockStatus = S_StrLock( s2 )) < 0 )
		return SSIZE_T_MIN;

	s1Len		= strlen( s1 );
	s2Len		= S_StrLen( s2 );

	/* Both 's2' and 's1' are empty strings... */
	if( s1Len == 0 && s2Len == 0 )
		/* ...so they are equal. */
		Result	= 0;
	else if( s1Len == 0 )
		Result	= -1;
	else if( s2Len == 0 )
		Result	= +1;
	else
		{
		if( s2start < -s2Len || s2start >= s2Len )
			s2start		= s2Len;
		else if( s2start < 0 )
			s2start    += s2Len;

		Len			= ssmin( s2Len - s2start, s1Len ) + 1;

		s2Ptr		= S_ConstCStr( s2, s2start );

		for( Index = 0; Index < Len; Index++ )
			if( s1[Index] != s2Ptr[Index] )
				{
				Result	= s1[Index] - s2Ptr[Index] < 0 ? -( Index + 1 ) : ( Index + 1 );
				break;
				}
		}

	if( LockStatus == 1 )
		S_StrUnlock( s2 );

	return Result;
	}
/*============================================================================*/
int s_stricmp( const s_string_t *s1, ssize_t s1start, const s_string_t *s2, ssize_t s2start )
	{
	const char	*s1Ptr;
	const char	*s2Ptr;
	ssize_t		Index;
	ssize_t		Len;
	ssize_t		s1Len, s2Len;
	int			Result	= 0, LockStatus	= 0;

	if( s1 == NULL || s2 == NULL || !S_Validate( s1 ) || !S_Validate( s2 ))
		return SSIZE_T_MIN;

	if(( s1->Type >= 8 || s2->Type >= 8 ) && ( LockStatus = S_StrLock2( s1, s2 )) < 0 )
		return SSIZE_T_MIN;

	s1Len		= S_StrLen( s1 );
	s2Len		= S_StrLen( s2 );

	/* Both 's2' and 's1' are empty strings... */
	if( s1Len == 0 && s2Len == 0 )
		/* ...so they are equal. */
		Result	= 0;
	else if( s1Len == 0 )
		Result	= -1;
	else if( s2Len == 0 )
		Result	= +1;
	else
		{
		if( s1start < -s1Len || s1start >= s1Len )
			s1start	= s1Len;
		else if( s1start < 0 )
			s1start   += s1Len;

		if( s2start < -s2Len || s2start >= s2Len )
			s2start		= s2Len;
		else if( s2start < 0 )
			s2start   += s2Len;

		Len			= ssmin( s2Len - s2start, s1Len - s1start ) + 1;

		s2Ptr		= S_ConstCStr( s2, s2start );
		s1Ptr		= S_ConstCStr( s1, s1start );

		for( Index = 0; Index < Len; Index++ )
			if( toupper( s1Ptr[Index] ) != toupper( s2Ptr[Index] ))
				{
				Result	= toupper( s1Ptr[Index] ) - toupper( s2Ptr[Index] ) < 0 ? -( Index + 1 ) : ( Index + 1 );
				break;
				}
		}

	if( LockStatus > 0 )
		S_StrUnlock2( s1, s2, LockStatus );

	return Result;
	}
/*============================================================================*/
int s_stricmp_c( const s_string_t *s1, ssize_t s1start, const char *s2 )
	{
	const char	*s1Ptr;
	ssize_t		Index;
	ssize_t		Len;
	ssize_t		s1Len, s2Len;
	int			Result	= 0, LockStatus	= 0;

	if( s1 == NULL || !S_Validate( s1 ) || s2 == NULL )
		return SSIZE_T_MIN;

	if( s1->Type >= 8 && ( LockStatus = S_StrLock( s1 )) < 0 )
		return SSIZE_T_MIN;

	s1Len		= S_StrLen( s1 );
	s2Len		= strlen( s2 );

	/* Both 's2' and 's1' are empty strings... */
	if( s1Len == 0 && s2Len == 0 )
		/* ...so they are equal. */
		Result	= 0;
	else if( s1Len == 0 )
		Result	= -1;
	else if( s2Len == 0 )
		Result	= +1;
	else
		{
		if( s1start < -s1Len || s1start >= s1Len )
			s1start		= s1Len;
		else if( s1start < 0 )
			s1start    += s1Len;

		Len			= ssmin( s2Len, s1Len - s1start ) + 1;

		s1Ptr		= S_ConstCStr( s1, s1start );

		for( Index = 0; Index < Len; Index++ )
			if( toupper( s1Ptr[Index] ) != toupper( s2[Index] ))
				{
				Result	= toupper( s1Ptr[Index] ) - toupper( s2[Index] ) < 0 ? -( Index + 1 ) : ( Index + 1 );
				break;
				}
		}

	if( LockStatus == 1 )
		S_StrUnlock( s1 );

	return Result;
	}
/*============================================================================*/
int c_stricmp_s( const char *s1, const s_string_t *s2, ssize_t s2start )
	{
	const char	*s2Ptr;
	ssize_t		Index;
	ssize_t		Len;
	ssize_t		s1Len, s2Len;
	int			Result	= 0, LockStatus	= 0;

	if( s1 == NULL || s2 == NULL || !S_Validate( s2 ))
		return SSIZE_T_MIN;

	if( s2->Type >= 8 && ( LockStatus = S_StrLock( s2 )) < 0 )
		return SSIZE_T_MIN;

	s1Len		= strlen( s1 );
	s2Len		= S_StrLen( s2 );

	/* Both 's2' and 's1' are empty strings... */
	if( s1Len == 0 && s2Len == 0 )
		/* ...so they are equal. */
		Result	= 0;
	else if( s1Len == 0 )
		Result	= -1;
	else if( s2Len == 0 )
		Result	= +1;
	else
		{
		if( s2start < -s2Len || s2start >= s2Len )
			s2start		= s2Len;
		else if( s2start < 0 )
			s2start    += s2Len;

		Len			= ssmin( s2Len - s2start, s1Len ) + 1;

		s2Ptr		= S_ConstCStr( s2, s2start );

		for( Index = 0; Index < Len; Index++ )
			if( toupper( s1[Index] ) != toupper( s2Ptr[Index] ))
				{
				Result	= toupper( s1[Index] ) - toupper( s2Ptr[Index] ) < 0 ? -( Index + 1 ) : ( Index + 1 );
				break;
				}
		}

	if( LockStatus == 1 )
		S_StrUnlock( s2 );

	return Result;
	}
/*============================================================================*/
int s_strncmp( const s_string_t *s1, ssize_t s1start, const s_string_t *s2, ssize_t s2start, ssize_t len )
	{
	const char	*s1Ptr;
	const char	*s2Ptr;
	ssize_t		Index;
	ssize_t		Len;
	ssize_t		s1Len, s2Len;
	int			Result	= 0, LockStatus	= 0;

	if( len <= 0 || s1 == NULL || !S_Validate( s1 ) || s2 == NULL || !S_Validate( s2 ))
		return SSIZE_T_MIN;

	if( s2->Type >= 8 && ( LockStatus = S_StrLock( s2 )) < 0 )
		return SSIZE_T_MIN;

	s1Len		= S_StrLen( s1 );
	s2Len		= S_StrLen( s2 );

	/* Both 's2' and 's1' are empty strings... */
	if( s1Len == 0 && s2Len == 0 )
		/* ...so they are equal. */
		Result	= 0;
	else if( s1Len == 0 )
		Result	= -1;
	else if( s2Len == 0 )
		Result	= +1;
	else
		{
		if( s1start < -s1Len || s1start >= s1Len )
			s1start		= s1Len;
		else if( s1start < 0 )
			s1start    += s1Len;

		if( s2start < -s2Len || s2start >= s2Len )
			s2start		= s2Len;
		else if( s2start < 0 )
			s2start    += s2Len;

		Len			= ssmin( len, ssmin( s2Len - s2start, s1Len - s1start ) + 1 );

		s2Ptr		= S_ConstCStr( s2, s2start );
		s1Ptr		= S_ConstCStr( s1, s1start );

		for( Index = 0; Index < Len; Index++ )
			if( s1Ptr[Index] != s2Ptr[Index] )
				{
				Result	= s1Ptr[Index] - s2Ptr[Index] < 0 ? -( Index + 1 ) : ( Index + 1 );
				break;
				}
		}

	if( LockStatus > 0 )
		S_StrUnlock2( s1, s2, LockStatus );

	return Result;
	}
/*============================================================================*/
int s_strncmp_c( const s_string_t *s1, ssize_t s1start, const char *s2, ssize_t len )
	{
	const char	*s1Ptr;

	ssize_t		Index;
	ssize_t		Len;
	ssize_t		s1Len, s2Len;
	int			Result	= 0, LockStatus	= 0;

	if( len <= 0 || s1 == NULL || !S_Validate( s1 ) || s2 == NULL )
		return SSIZE_T_MIN;

	if( s1->Type >= 8 && ( LockStatus = S_StrLock( s1 )) < 0 )
		return SSIZE_T_MIN;

	s1Len		= S_StrLen( s1 );
	s2Len		= strlen( s2 );

	/* Both 's2' and 's1' are empty strings... */
	if( s1Len == 0 && s2Len == 0 )
		/* ...so they are equal. */
		Result	= 0;
	else if( s1Len == 0 )
		Result	= -1;
	else if( s2Len == 0 )
		Result	= +1;
	else
		{
		if( s1start < -s1Len || s1start >= s1Len )
			s1start		= s1Len;
		else if( s1start < 0 )
			s1start   += s1Len;

		Len			= ssmin( len, ssmin( s2Len, s1Len - s1start ) + 1 );

		s1Ptr		= S_ConstCStr( s1, s1start );

		for( Index = 0; Index < Len; Index++ )
			if( s1Ptr[Index] != s2[Index] )
				{
				Result	= s1Ptr[Index] - s2[Index] < 0 ? -( Index + 1 ) : ( Index + 1 );
				break;
				}
		}

	if( LockStatus == 1 )
		S_StrUnlock( s1 );

	return Result;
	}
/*============================================================================*/
int c_strncmp_s( const char *s1, const s_string_t *s2, ssize_t s2start, ssize_t len )
	{

	const char	*s2Ptr;
	ssize_t		Index;
	ssize_t		Len;
	ssize_t		s1Len, s2Len;
	int			Result	= 0, LockStatus	= 0;

	if( len <= 0 || s1 == NULL || s2 == NULL || !S_Validate( s2 ))
		return SSIZE_T_MIN;

	if( s2->Type >= 8 && ( LockStatus = S_StrLock( s2 )) < 0 )
		return SSIZE_T_MIN;

	s1Len		= strlen( s1 );
	s2Len		= S_StrLen( s2 );

	/* Both 's2' and 's1' are empty strings... */
	if( s1Len == 0 && s2Len == 0 )
		/* ...so they are equal. */
		Result	= 0;
	else if( s1Len == 0 )
		Result	= -1;
	else if( s2Len == 0 )
		Result	= +1;
	else
		{
		if( s2start < -s2Len || s2start >= s2Len )
			s2start		= s2Len;
		else if( s2start < 0 )
			s2start    += s2Len;

		Len			= ssmin( len, ssmin( s2Len - s2start, s1Len ) + 1 );

		s2Ptr		= S_ConstCStr( s2, s2start );

		for( Index = 0; Index < Len; Index++ )
			if( s1[Index] != s2Ptr[Index] )
				{
				Result	= s1[Index] - s2Ptr[Index] < 0 ? -( Index + 1 ) : ( Index + 1 );
				break;
				}
		}

	if( LockStatus == 1 )
		S_StrUnlock( s2 );

	return Result;
	}
/*============================================================================*/
int s_strnicmp( const s_string_t *s1, ssize_t s1start, const s_string_t *s2, ssize_t s2start, ssize_t len )
	{
	const char	*s1Ptr;
	const char	*s2Ptr;
	ssize_t		Index;
	ssize_t		Len;
	ssize_t		s1Len, s2Len;
	int			Result	= 0, LockStatus	= 0;

	if( len <= 0 || s1 == NULL || !S_Validate( s1 ) || s2 == NULL || !S_Validate( s2 ))
		return SSIZE_T_MIN;

	if( s2->Type >= 8 && ( LockStatus = S_StrLock( s2 )) < 0 )
		return SSIZE_T_MIN;

	s1Len		= S_StrLen( s1 );
	s2Len		= S_StrLen( s2 );

	/* Both 's2' and 's1' are empty strings... */
	if( s1Len == 0 && s2Len == 0 )
		/* ...so they are equal. */
		Result	= 0;
	else if( s1Len == 0 )
		Result	= -1;
	else if( s2Len == 0 )
		Result	= +1;
	else
		{
		if( s1start < -s1Len || s1start >= s1Len )
			s1start		= s1Len;
		else if( s1start < 0 )
			s1start   += s1Len;

		if( s2start < -s2Len || s2start >= s2Len )
			s2start		= s2Len;
		else if( s2start < 0 )
			s2start    += s2Len;

		Len			= ssmin( len, ssmin( s2Len - s2start, s1Len - s1start ) + 1 );

		s2Ptr		= S_ConstCStr( s2, s2start );
		s1Ptr		= S_ConstCStr( s1, s1start );

		for( Index = 0; Index < Len; Index++ )
			if( toupper( s1Ptr[Index] ) != toupper( s2Ptr[Index] ))
				{
				Result	= toupper( s1Ptr[Index] ) - toupper( s2Ptr[Index] ) < 0 ? -( Index + 1 ) : ( Index + 1 );
				break;
				}
		}

	if( LockStatus > 0 )
		S_StrUnlock2( s1, s2, LockStatus );

	return Result;
	}
/*============================================================================*/
int s_strnicmp_c( const s_string_t *s1, ssize_t s1start, const char *s2, ssize_t len )
	{
	const char	*s1Ptr;

	ssize_t		Index;
	ssize_t		Len;
	ssize_t		s1Len, s2Len;
	int			Result	= 0, LockStatus	= 0;

	if( len <= 0 || s1 == NULL || !S_Validate( s1 ) || s2 == NULL )
		return SSIZE_T_MIN;

	if( s1->Type >= 8 && ( LockStatus = S_StrLock( s1 )) < 0 )
		return SSIZE_T_MIN;

	s1Len		= S_StrLen( s1 );
	s2Len		= strlen( s2 );

	/* Both 's2' and 's1' are empty strings... */
	if( s1Len == 0 && s2Len == 0 )
		/* ...so they are equal. */
		Result	= 0;
	else if( s1Len == 0 )
		Result	= -1;
	else if( s2Len == 0 )
		Result	= +1;
	else
		{
		if( s1start < -s1Len || s1start >= s1Len )
			s1start		= s1Len;
		else if( s1start < 0 )
			s1start   += s1Len;

		Len			= ssmin( len, ssmin( s2Len, s1Len - s1start ) + 1 );

		s1Ptr		= S_ConstCStr( s1, s1start );

		for( Index = 0; Index < Len; Index++ )
			if( toupper( s1Ptr[Index] ) != toupper( s2[Index] ))
				{
				Result	= toupper( s1Ptr[Index] ) - toupper( s2[Index] ) < 0 ? -( Index + 1 ) : ( Index + 1 );
				break;
				}
		}

	if( LockStatus == 1 )
		S_StrUnlock( s1 );

	return Result;
	}
/*============================================================================*/
int c_strnicmp_s( const char *s1, const s_string_t *s2, ssize_t s2start, ssize_t len )
	{

	const char	*s2Ptr;
	ssize_t		Index;
	ssize_t		Len;
	ssize_t		s1Len, s2Len;
	int			Result	= 0, LockStatus	= 0;

	if( len <= 0 || s1 == NULL || s2 == NULL || !S_Validate( s2 ))
		return SSIZE_T_MIN;

	if( s2->Type >= 8 && ( LockStatus = S_StrLock( s2 )) < 0 )
		return SSIZE_T_MIN;

	s1Len		= strlen( s1 );
	s2Len		= S_StrLen( s2 );

	/* Both 's2' and 's1' are empty strings... */
	if( s1Len == 0 && s2Len == 0 )
		/* ...so they are equal. */
		Result	= 0;
	else if( s1Len == 0 )
		Result	= -1;
	else if( s2Len == 0 )
		Result	= +1;
	else
		{
		if( s2start < -s2Len || s2start >= s2Len )
			s2start		= s2Len;
		else if( s2start < 0 )
			s2start    += s2Len;

		Len			= ssmin( len, ssmin( s2Len - s2start, s1Len ) + 1 );

		s2Ptr		= S_ConstCStr( s2, s2start );

		for( Index = 0; Index < Len; Index++ )
			if( toupper( s1[Index] ) != toupper( s2Ptr[Index] ))
				{
				Result	= toupper( s1[Index] ) - toupper( s2Ptr[Index] ) < 0 ? -( Index + 1 ) : ( Index + 1 );
				break;
				}
		}

	if( LockStatus == 1 )
		S_StrUnlock( s2 );

	return Result;
	}
/*============================================================================*/
ssize_t s_strchr( const s_string_t * restrict str, ssize_t start, int c )
	{
	ssize_t		StrLen;
	const char	*Ptr;
	ssize_t		Index;
	int			Result	= -1, LockStatus	= 0;

	/* str is a null pointer... */
	if( str == NULL || !S_Validate( str ))
		/* ...nothing can be found there, let's return a 'not found' result. */
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	StrLen	= S_StrLen( str );

	if( start >= -StrLen && start < StrLen )
		{
		if( start < 0 )
			start  += StrLen;

		Ptr		= S_ConstCStr( str, 0 );

		/* Search for the character in the string. */
		for( Index = start; Index < StrLen && Ptr[Index] != c; Index++ )
			{}

		/* If the character was found, return its index in the string, otherwise return a 'not found' result. */
		Result	= ( Index >= 0 && Index < StrLen ) ? Index : -1;
		}

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return Result;
	}
/*=========================================================================*//**
s_strrchr Tested OK!!!
*//*==========================================================================*/
ssize_t s_strrchr( const s_string_t * restrict str, ssize_t start, int c )
	{
	ssize_t		StrLen;
	const char	*Ptr;
	ssize_t		Index;
	int			Result	= -1, LockStatus	= 0;

	/* str is a null pointer... */
	if( str == NULL || !S_Validate( str ))
		/* ...nothing can be found there, let's return a 'not found' result. */
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	StrLen	= S_StrLen( str );

	if( start >= -StrLen && start < StrLen )
		{
		if( start < 0 )
			start  += StrLen;

		Ptr		= S_ConstCStr( str, 0 );

		/* Search for the character in the string. */
		for( Index = start; Index >= 0 && Ptr[Index] != c; Index-- )
			{}

		/* If the character was found, return its index in the string, otherwise return a 'not found' result. */
		Result	= ( Index >= 0 && Index < StrLen ) ? Index : -1;
		}

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return Result;
	}
/*============================================================================*/
ssize_t s_strichr( const s_string_t * restrict str, ssize_t start, int c )
	{
	ssize_t		StrLen;
	const char	*Ptr;
	ssize_t		Index;
	int			Result	= -1, LockStatus	= 0;

	/* str is a null pointer... */
	if( str == NULL || !S_Validate( str ))
		/* ...nothing can be found there, let's return a 'not found' result. */
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	StrLen	= S_StrLen( str );

	if( start >= -StrLen && start < StrLen )
		{
		if( start < 0 )
			start  += StrLen;

		Ptr		= S_ConstCStr( str, 0 );
		c		= toupper( c );

		/* Search for the character in the string. */
		for( Index = start; Index < StrLen && toupper( Ptr[Index] ) != c; Index++ )
			{}

		/* If the character was found, return its index in the string, otherwise return a 'not found' result. */
		Result	= ( Index >= 0 && Index < StrLen ) ? Index : -1;
		}

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return Result;
	}
/*============================================================================*/
ssize_t s_strrichr( const s_string_t * restrict str, ssize_t start, int c )
	{
	ssize_t		StrLen;
	const char	*Ptr;
	ssize_t		Index;
	int			Result	= -1, LockStatus	= 0;

	/* str is a null pointer... */
	if( str == NULL || !S_Validate( str ))
		/* ...nothing can be found there, let's return a 'not found' result. */
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	StrLen	= S_StrLen( str );

	if( start >= -StrLen && start < StrLen )
		{
		if( start < 0 )
			start  += StrLen;

		Ptr		= S_ConstCStr( str, 0 );
		c		= toupper( c );

		/* Search for the character in the string. */
		for( Index = start; Index >= 0 && toupper( Ptr[Index] ) != c; Index-- )
			{}

		/* If the character was found, return its index in the string, otherwise return a 'not found' result. */
		Result	= ( Index >= 0 && Index < StrLen ) ? Index : -1;
		}

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return Result;
	}
/*============================================================================*/
ssize_t s_strstr( const s_string_t *s1, ssize_t s1start, const s_string_t *s2, ssize_t s2start )
	{
	ssize_t		s1Len, s2Len;
	const char	*s1Ptr, *s2Ptr;
	int			Result	= -1, LockStatus	= 0;

	/* At least one of the strings is a NULL pointer... */
	if( s1 == NULL || !S_Validate( s1 ) || s2 == NULL || !S_Validate( s2 ))
		/* ...no search is possible. */
		return -1;

	if(( s1->Type >= 8 || s2->Type >= 8 ) && ( LockStatus = S_StrLock2( s1, s2 )) < 0 )
		return -1;

	/* 'src' is an empty string... */
	if(( s2Len = S_StrLen( s2 )) == 0 || s2start < -s2Len || s2start > s2Len )
		{
		if( LockStatus > 0 )
			S_StrUnlock2( s1, s2, LockStatus );
		/* ...it will never be found inside 'str'. */
		return -1;
		}

	/* 's2start' is negative... */
	if( s2start < 0 )
		/* ...let's normalize it counting from the end. */
		s2start+= s2Len;

	/* Calculate the effective length of the string to be searched. */
	s2Len -= s2start;

	/* 'str' is an empty string or 's1start' points outside of the string 'str'... */
	if(( s1Len = S_StrLen( s1 )) == 0 || s1start < -s1Len || s1start > s1Len )
		{
		if( LockStatus > 0 )
			S_StrUnlock2( s1, s2, LockStatus );
		/* ...nothing can be found inside it. */
		return -1;
		}

	/* 's1start' is negative... */
	if( s1start < 0 )
		/* ...let's normalize it counting from the end. */
		s1start+= s1Len;

	/* Calculate the effective length of the string to be searched in. */
	s1Len -= s1start;

	/* The string to be searched is longer than the string to search in... */
	if( s2Len <= s1Len )
		{
		ssize_t	Index;

		s1Ptr	= S_ConstCStr( s1, s1start );
		s2Ptr	= S_ConstCStr( s2, s2start );

		for( Index = 0; Index <= s1Len - s2Len ; Index++ )
			{
			size_t	j;

			for( j = 0; j < s2Len && s1Ptr[Index+j] == s2Ptr[j] ; j++ )
				{}
			if( j == s2Len )
				{
				Result	= Index + s1start;
				break;
				}
			}
		}

	if( LockStatus > 0 )
		S_StrUnlock2( s1, s2, LockStatus );

	return Result;
	}
/*============================================================================*/
ssize_t s_strstr_c( const s_string_t *s1, ssize_t s1start, const char *s2 )
	{
	ssize_t		s1Len, s2Len;
	ssize_t		Index;
	const char	*s1Ptr;
	int			Result	= -1, LockStatus	= 0;

	/* At least one of the strings is a NULL pointer... */
	if( s1 == NULL || !S_Validate( s1 ) || s2 == NULL )
		/* ...no search is possible. */
		return -1;

	if( s1->Type >= 8 && ( LockStatus = S_StrLock( s1 )) < 0 )
		return -1;

	/* If 's2' is an empty string it will not be found inside 's1'... */
	if(( s2Len = strlen( s2 )) == 0 || ( s1Len = S_StrLen( s1 )) == 0 || s1start < -s1Len || s1start > s1Len )
		{
		if( LockStatus == 1 )
			S_StrUnlock( s1 );
		return -1;
		}

	/* 's1start' is negative... */
	if( s1start < 0 )
		/* ...let's normalize it counting from the end. */
		s1start+= s1Len;

	/* Calculate the effective length of the string to be searched in. */
	s1Len -= s1start;

	/* The string to be searched is longer than the string to search in... */
	if( s2Len <= s1Len )
		{
		s1Ptr	= S_ConstCStr( s1, s1start );


		for( Index = 0; Index <= s1Len - s2Len ; Index++ )
			{
			size_t	j;
			for( j = 0; j < s2Len && s1Ptr[Index+j] == s2[j] ; j++ )
				{}
			if( j == s2Len )
				{
				Result	= Index + s1start;
				break;
				}
			}
		}

	if( LockStatus == 1 )
		S_StrUnlock( s1 );

	return Result;
	}
/*============================================================================*/
ssize_t c_strstr_s( const char *s1, const s_string_t *s2, ssize_t s2start )
	{
	ssize_t		s1Len, s2Len;
	ssize_t		Index;
	const char	*s2Ptr;
	int			Result	= -1, LockStatus	= 0;

	/* At least one of the strings is a NULL pointer... */
	if( s1 == NULL || s2 == NULL || !S_Validate( s2 ))
		/* ...no search is possible. */
		return -1;

	if( s2->Type >= 8 && ( LockStatus = S_StrLock( s2 )) < 0 )
		return -1;

	/* 's2' is an empty string... */
	if(( s1Len = strlen( s1 )) == 0 || ( s2Len = S_StrLen( s2 )) == 0 || s2start < -s2Len || s2start > s2Len )
		/* ...it will never be found inside 's1'. */
		{
		if( LockStatus == 1 )
			S_StrUnlock( s2 );
		return -1;
		}

	/* 's2start' is negative... */
	if( s2start < 0 )
		/* ...let's normalize it counting from the end. */
		s2start+= s2Len;

	/* Calculate the effective length of the string to be searched. */
	s2Len -= s2start;

	/* The string to be searched is longer than the string to search in... */
	if( s2Len <= s1Len )
		{
		s2Ptr	= S_ConstCStr( s2, s2start );

		for( Index = 0; Index <= s1Len - s2Len ; Index++ )
			{
			size_t	j;
			for( j = 0; j < s2Len && s1[Index+j] == s2Ptr[j] ; j++ )
				{}
			if( j == s2Len )
				{
				Result	= Index;
				break;
				}
			}
		}

	if( LockStatus == 1 )
		S_StrUnlock( s2 );

	return Result;
	}
/*============================================================================*/
ssize_t s_stristr( const s_string_t *s1, ssize_t s1start, const s_string_t *s2, ssize_t s2start )
	{
	ssize_t		s1Len, s2Len;
	const char	*s1Ptr, *s2Ptr;
	int			Result	= -1, LockStatus	= 0;

	/* At least one of the strings is a NULL pointer... */
	if( s1 == NULL || !S_Validate( s1 ) || s2 == NULL || !S_Validate( s2 ))
		/* ...no search is possible. */
		return -1;

	if(( s1->Type >= 8 || s2->Type >= 8 ) && ( LockStatus = S_StrLock2( s1, s2 )) < 0 )
		return -1;

	/* 's2' is an empty string... */
	if(( s2Len = S_StrLen( s2 )) == 0 || s2start < -s2Len || s2start > s2Len )
		/* ...it will never be found inside 's1'. */
		{
		if( LockStatus > 0 )
			S_StrUnlock2( s1, s2, LockStatus );
		return -1;
		}

	/* 's2start' is negative... */
	if( s2start < 0 )
		/* ...let's normalize it counting from the end. */
		s2start+= s2Len;

	/* Calculate the effective length of the string to be searched. */
	s2Len -= s2start;

	/* 's1' is an empty string or 's1start' points outside of the string 's1'... */
	if(( s1Len = S_StrLen( s1 )) == 0 || s1start < -s1Len || s1start > s1Len )
		/* ...nothing can be found inside it. */
		{
		if( LockStatus > 0 )
			S_StrUnlock2( s1, s2, LockStatus );
		return -1;
		}

	/* 's1start' is negative... */
	if( s1start < 0 )
		/* ...let's normalize it counting from the end. */
		s1start+= s1Len;

	/* Calculate the effective length of the string to be searched in. */
	s1Len -= s1start;

	/* The string to be searched is longer than the string to search in... */
	if( s2Len <= s1Len )
		{
		ssize_t		Index;

		s1Ptr	= S_ConstCStr( s1, s1start );
		s2Ptr	= S_ConstCStr( s2, s2start );

		for( Index = 0; Index <= s1Len - s2Len ; Index++ )
			{
			size_t	j;
			for( j = 0; j < s2Len && toupper( s1Ptr[Index+j] ) == toupper( s2Ptr[j] ); j++ )
				{}
			if( j == s2Len )
				{
				Result	= Index + s1start;
				break;
				}
			}
		}

	if( LockStatus > 0 )
		S_StrUnlock2( s1, s2, LockStatus );

	return Result;
	}
/*============================================================================*/
ssize_t s_stristr_c( const s_string_t *s1, ssize_t s1start, const char *s2 )
	{
	ssize_t		s1Len, s2Len;
	const char	*s1Ptr;
	int			Result	= -1, LockStatus	= 0;

	/* At least one of the strings is a NULL pointer... */
	if( s1 == NULL || !S_Validate( s1 ) || s2 == NULL )
		/* ...no search is possible. */
		return -1;

	if( s1->Type >= 8 && ( LockStatus = S_StrLock( s1 )) < 0 )
		return -1;

	/* If 's2' is an empty string it will not be found inside 's1'... */
	if(( s2Len = strlen( s2 )) == 0 || ( s1Len = S_StrLen( s1 )) == 0 || s1start < -s1Len || s1start > s1Len )
		{
		if( LockStatus == 1 )
			S_StrUnlock( s1 );
		return -1;
		}

	/* 's1start' is negative... */
	if( s1start < 0 )
		/* ...let's normalize it counting from the end. */
		s1start+= s1Len;

	/* Calculate the effective length of the string to be searched in. */
	s1Len -= s1start;

	/* The string to be searched is longer than the string to search in... */
	if( s2Len <= s1Len )
		{
		ssize_t		Index;

		s1Ptr	= S_ConstCStr( s1, s1start );

		for( Index = 0; Index <= s1Len - s2Len ; Index++ )
			{
			size_t	j;
			for( j = 0; j < s2Len && toupper( s1Ptr[Index+j] ) == toupper( s2[j] ); j++ )
				{}
			if( j == s2Len )
				{
				Result	= Index + s1start;
				break;
				}
			}
		}

	if( LockStatus == 1 )
		S_StrUnlock( s1 );

	return Result;
	}
/*============================================================================*/
ssize_t c_stristr_s( const char *s1, const s_string_t *s2, ssize_t s2start )
	{
	ssize_t		s1Len, s2Len;
	const char	*s2Ptr;
	int			Result	= -1, LockStatus	= 0;

	/* At least one of the strings is a NULL pointer... */
	if( s1 == NULL || s2 == NULL || !S_Validate( s2 ))
		/* ...no search is possible. */
		return -1;

	if( s2->Type >= 8 && ( LockStatus = S_StrLock( s2 )) < 0 )
		return -1;

	/* 's2' is an empty string or 's2start' points outside of the string 'source'... */
	if(( s2Len = S_StrLen( s2 )) == 0 || s2start < -s2Len || s2start > s2Len )
		/* ...it will never be found inside 's1'. */
		{
		if( LockStatus == 1 )
			S_StrUnlock( s2 );
		return -1;
		}

	/* 's2start' is negative... */
	if( s2start < 0 )
		/* ...let's normalize it counting from the end. */
		s2start+= s2Len;

	/* Calculate the effective length of the string to be searched. */
	s2Len -= s2start;

	/* The string to be searched is longer than the string to search in... */
	if(( s1Len = strlen( s1 )) > 0 && s2Len <= s1Len )
		{
		ssize_t		Index;

		s2Ptr	= S_ConstCStr( s2, s2start );

		for( Index = 0; Index <= s1Len - s2Len ; Index++ )
			{
			size_t	j;
			for( j = 0; j < s2Len && toupper( s1[Index+j] ) == toupper( s2Ptr[j] ); j++ )
				{}
			if( j == s2Len )
				{
				Result	= Index;
				break;
				}
			}
		}

	if( LockStatus == 1 )
		S_StrUnlock( s2 );

	return Result;
	}
/*============================================================================*/
ssize_t s_strpbrk( const s_string_t * restrict str, ssize_t start, const s_string_t * restrict charset, ssize_t charsetstart )
	{
	ssize_t		StrLen, CharSetLen;
	ssize_t		Index, j;
	const char	*StrPtr, *CharSetPtr;
	int			LockStatus	= 0;

	if( str == NULL || !S_Validate( str ) || charset == NULL || !S_Validate( charset ))
		return -1;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( str == charset )
		return -1;

	if(( str->Type >= 8 || charset->Type >= 8 ) && ( LockStatus = S_StrLock2( str, charset )) < 0 )
		return -1;

	/* 'charset' is an empty string... */
	if(( CharSetLen = S_StrLen( charset )) > 0 && charsetstart >= -CharSetLen && start < CharSetLen )
		{
		if( start < 0 )
			charsetstart  += CharSetLen;

		/* 'str' is an empty string... */
		if(( StrLen = S_StrLen( str )) > 0 && start >= -StrLen && start < StrLen )
			{
			if( start < 0 )
				start  += StrLen;

			StrPtr		= S_ConstCStr( str, 0 );
			CharSetPtr	= S_ConstCStr( charset, 0 );

			for( Index = start; Index < StrLen; Index++ )
				for( j = charsetstart; j < CharSetLen; j++ )
					if( StrPtr[Index] == CharSetPtr[j] )
						{
						if( LockStatus > 0 )
							S_StrUnlock2( str, charset, LockStatus );
						return Index;
						}
			}
		}

	if( LockStatus > 0 )
		S_StrUnlock2( str, charset, LockStatus );

	return -1;
	}
/*============================================================================*/
ssize_t s_strpbrk_c( const s_string_t * restrict str, ssize_t start, const char * restrict charset )
	{
	ssize_t		StrLen, CharSetLen;
	const char	*StrPtr;
	int			LockStatus	= 0;

	if( str == NULL || !S_Validate( str ) || charset == NULL )
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	/* 'charset' is an empty string or 'str' is an empty string... */
	if(( CharSetLen = strlen( charset )) > 0 && ( StrLen = S_StrLen( str )) > 0 && start >= -StrLen && start < StrLen )
		{
		ssize_t	Index, j;

		if( start < 0 )
			start  += StrLen;

		StrPtr		= S_ConstCStr( str, 0 );

		for( Index = start; Index < StrLen; Index++ )
			for( j = 0; j < CharSetLen; j++ )
				if( StrPtr[Index] == charset[j] )
					{
					if( LockStatus == 1 )
						S_StrUnlock( str );
					return Index;
					}
		}

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return -1;
	}
/*============================================================================*/
ssize_t s_strcpbrk( const s_string_t * restrict str, ssize_t start, const s_string_t * restrict charset, ssize_t charsetstart )
	{
	ssize_t		StrLen, CharSetLen;
	ssize_t		Index, j;
	const char	*StrPtr, *CharSetPtr;
	int			Result	= -1, LockStatus	= 0;

	if( str == NULL || !S_Validate( str ) || charset == NULL || !S_Validate( charset ))
		return -1;

	if(( str->Type >= 8 || charset->Type >= 8 ) && ( LockStatus = S_StrLock2( str, charset )) < 0 )
		return -1;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( str == charset )
		return -1;

	/* 'charset' is an empty string... */
	if(( CharSetLen = S_StrLen( charset )) > 0 && charsetstart >= -CharSetLen && charsetstart < CharSetLen )
		{
		if( start < 0 )
			charsetstart  += CharSetLen;

		/* 'str' is an empty string... */
		if(( StrLen = S_StrLen( str )) > 0 && start >= -StrLen && start < StrLen )
			{
			if( start < 0 )
				start  += StrLen;

			StrPtr		= S_ConstCStr( str, 0 );
			CharSetPtr	= S_ConstCStr( charset, 0 );

			for( Index = start; Index < StrLen; Index++ )
				{
				for( j = charsetstart; j < CharSetLen && StrPtr[Index] != CharSetPtr[j]; j++ )
					{}
				if( j >= CharSetLen )
					{
					Result	= Index;
					break;
					}
				}
			}
		}

	if( LockStatus > 0 )
		S_StrUnlock2( str, charset, LockStatus );

	return Result;
	}
/*============================================================================*/
ssize_t s_strcpbrk_c( const s_string_t * restrict str, ssize_t start, const char * restrict charset )
	{
	ssize_t		StrLen, CharSetLen;
	ssize_t		Index, j;
	const char	*StrPtr;
	int			Result	= -1, LockStatus	= 0;

	if( str == NULL || !S_Validate( str ) || charset == NULL )
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	/* 'charset' is an empty string... */
	if(( CharSetLen = strlen( charset )) > 0 && ( StrLen = S_StrLen( str )) > 0 && start >= -StrLen && start < StrLen )
		{
		if( start < 0 )
			start  += StrLen;

		StrPtr		= S_ConstCStr( str, 0 );

		for( Index = start; Index < StrLen; Index++ )
			{
			for( j = 0; j < CharSetLen && StrPtr[Index] != charset[j]; j++ )
				{}
			if( j >= CharSetLen )
				{
				Result	= Index;
				break;
				}
			}
		}

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return Result;
	}
/*============================================================================*/
s_string_t *s_strdup( const s_string_t * restrict src, ssize_t srcstart )
	{
	ssize_t		SrcLen;
	ssize_t		Size;
	s_string_t	*Str	= NULL;
	int			LockStatus	= 0;

	if( src == NULL || !S_Validate( src ))
		return NULL;

	if( src->Type >= 8 && ( LockStatus = S_StrLock( src )) < 0 )
		return NULL;

	SrcLen	= S_StrLen( src );

	if( SrcLen > 0 && srcstart >= -SrcLen && srcstart < SrcLen )
		{
		if( srcstart < 0 )
			srcstart  += SrcLen;

		SrcLen -= srcstart;

		Size	= _s_calcsize( 3, SrcLen );

		if(( Str = malloc( Size )) != NULL )
			_s_string_init( Str, 3, SrcLen, AREA_HEAP, s_constcstr( src, srcstart ), NULL );
		}

	if( LockStatus == 1 )
		S_StrUnlock( src );

	return Str;
	}
/*============================================================================*/
s_string_t *s_strdup_c( const char * restrict src )
	{
	ssize_t		SrcLen;
	ssize_t		Size;
	s_string_t	*Str;

	if( src == NULL )
		return NULL;

	SrcLen	= strlen( src );

	if( SrcLen == 0 )
		return NULL;

	Size	= _s_calcsize( 3, SrcLen );

	Str		= malloc( Size );

	if( Str == NULL )
		return NULL;

	_s_string_init( Str, 3, SrcLen, AREA_HEAP, src, NULL );

	return Str;
	}
/*============================================================================*/
s_string_t *s_strldup( const s_string_t * restrict src, ssize_t srcstart, ssize_t len )
	{
	ssize_t		SrcLen;
	ssize_t		Size;
	s_string_t	*Str	= NULL;
	int			LockStatus	= 0;

	if( len <= 0 || src == NULL || !S_Validate( src ) )
		return NULL;

	if( src->Type >= 8 && ( LockStatus = S_StrLock( src )) < 0 )
		return NULL;

	if(( SrcLen	= S_StrLen( src )) > 0 && srcstart >= -SrcLen && srcstart < SrcLen )
		{
		if( srcstart < 0 )
			srcstart += SrcLen;

		SrcLen -= srcstart;

		SrcLen	= ssmin( len, SrcLen );

		Size	= _s_calcsize( 3, SrcLen );

		if(( Str = malloc( Size )) != NULL )
			{
			_s_string_init( Str, 3, SrcLen, AREA_HEAP, s_constcstr( src, srcstart ), NULL );
			s_strcpy( Str, src, srcstart );
			}
		}

	if( LockStatus == 1 )
		S_StrUnlock( src );

	return Str;
	}
/*============================================================================*/
s_string_t *s_strldup_c( const char * restrict src, ssize_t len )
	{
	ssize_t		SrcLen;
	ssize_t		Size;
	s_string_t	*Str	= NULL;

	if( src == NULL || len <= 0 )
		return NULL;

	SrcLen	= ssmin( len, strlen( src ));

	if( SrcLen > 0 )
		{
		Size	= _s_calcsize( 3, SrcLen );

		if(( Str = malloc( Size )) != NULL )
			_s_string_init( Str, 3, SrcLen, AREA_HEAP, src, NULL );
		}

	return Str;
	}
/*============================================================================*/
s_string_t *s_strndup( const s_string_t * restrict src, ssize_t srcstart, ssize_t len )
	{
	ssize_t		SrcLen, DstLen;
	ssize_t		Size;
	s_string_t	*Str	= NULL;
	int			LockStatus	= 0;

	if( src == NULL || !S_Validate( src ))
		return NULL;

	if( src->Type >= 8 && ( LockStatus = S_StrLock( src )) < 0 )
		return NULL;

	SrcLen	= S_StrLen( src );

	if( srcstart >= -SrcLen )
		{
		if( len > LARGE_LIMIT )
			len	= LARGE_LIMIT;

		if( srcstart > SrcLen )
			srcstart	= SrcLen;
		else if( srcstart < 0 )
			srcstart   += SrcLen;

		SrcLen -= srcstart;

		if( SrcLen > 0 || len > 0 )
			{
			DstLen	= ssmax( len, SrcLen );

			Size	= _s_calcsize( 3, DstLen );

			if(( Str = malloc( Size )) != NULL )
				_s_string_init( Str, 3, DstLen, AREA_HEAP, s_constcstr( src, srcstart ), NULL );
			}
		}

	if( LockStatus == 1 )
		S_StrUnlock( src );

	return Str;
	}
/*============================================================================*/
s_string_t *s_strndup_c( const char * restrict src, ssize_t len )
	{
	ssize_t		SrcLen, DstLen;
	ssize_t		Size;
	s_string_t	*Str	= NULL;

	SrcLen	= src == NULL ? 0 : strlen( src );

	if( SrcLen > 0 || len > 0 )
		{
		len		= len <= LARGE_LIMIT ? len : LARGE_LIMIT;
		DstLen	= ssmax( len, SrcLen );
		Size	= _s_calcsize( 3, DstLen );

		if(( Str = malloc( Size )) != NULL )
			_s_string_init( Str, 3, DstLen, AREA_HEAP, src, NULL );
		}

	return Str;
	}
/*============================================================================*/
s_string_t *s_newstring_d( ssize_t len )
	{
	ssize_t		Size;
	s_string_t	*Dst, *Payload	= NULL;

	Size	= _s_calcsize( FLAGS_DYNAMIC, len );
	if(( Dst = malloc( Size )) == NULL )
		return NULL;

	if( len != 0 )
		{
		Size	= _s_calcsize( 0, len );
		if(( Payload = malloc( Size )) == NULL )
			{
			free( Dst );
			return NULL;
			}
		_s_string_init( Payload, 0, len, AREA_HEAP, NULL, NULL );
		}

	_s_string_init( Dst, FLAGS_DYNAMIC, len, AREA_HEAP, NULL, Payload );
	return  Dst;
	}
/*============================================================================*/
int s_deletestring( s_string_t *str )
	{
	int			Result	= -1, LockStatus	= 0;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	if( str->Type == 8 )
		{
		header8_t	*Ptr;

		if(( Ptr = str->Type8.Payload ) != NULL && Ptr->Area == AREA_HEAP )
			{
			Ptr->DummyHeader	= 0;
			free( Ptr );
			}
		}
	else if( str->Type == 4 )
		{
		header4_t	*Ptr;

		if(( Ptr = str->Type4.Payload ) != NULL && Ptr->Area == AREA_HEAP )
			{
			if( Ptr->Type < 5 || Ptr->Type > 7 )
				free( Ptr );
			else
				{
				if( Ptr->RefCount > 1 )
					Ptr->RefCount--;
				else
					{
					/* Clean the information necessary to validade the object. */
					Ptr->DummyHeader	= 0;
					Ptr->RefCount		= 0;
					free( Ptr );
					}
				}
			str->Type4.Payload	= NULL;
			}
		}

	if( str->Area == AREA_HEAP )
		{
		/* Clean the information necessary to validade the object. */
		str->DummyHeader	= 0;

		/* Free the memory. */
		free( str );

		Result	= 1;
		}

	return Result;
	}
/*=========================================================================*//**
s_strtok Tested OK!!!
*//*==========================================================================*/
ssize_t s_strtok( const s_string_t * restrict str, ssize_t * restrict start, const s_string_t * restrict delim, ssize_t delimstart, ssize_t * restrict length )
	{
	ssize_t		StrLen, DelimLen;
	ssize_t		Index, j, TokenLength	= 0, TokenStart	= -1;
	const char	*StrPtr, *DelimPtr;
	int			LockStatus	= 0;

	if( str == NULL || delim == NULL || str == delim || !S_Validate( str ) || !S_Validate( delim ) || start == NULL )
		return -1;

	if(( str->Type >= 8 || delim->Type >= 8 ) && ( LockStatus = S_StrLock2( str, delim )) < 0 )
		return -1;

	/* 'delim' is an empty string... */
	if(( DelimLen = S_StrLen( delim )) == 0 || delimstart < -DelimLen || delimstart >= DelimLen )
		return -1;

	if( delimstart < 0 )
		delimstart += DelimLen;

	DelimLen   -= delimstart;

	/* 'str' is an empty string... */
	if(( StrLen = S_StrLen( str )) == 0 )
		return -1;

	if( *start >= -StrLen && *start < StrLen )
		{
		if( *start < 0 )
			*start += StrLen;

		StrPtr		= S_ConstCStr( str, 0 );
		DelimPtr	= S_ConstCStr( delim, delimstart );

		/* Skip delimiters at the beginning. */
		for( Index = *start; Index < StrLen; Index++ )
			{
			for( j = 0; j < DelimLen && StrPtr[Index] != DelimPtr[j]; j++ )
				{}
			if( j >= DelimLen )
				break;
			}

		*start	= StrLen;

		/* We have reached the end of the string, there is no more tokens... */
		if( Index < StrLen )
			{
			TokenStart	= Index;

			/* Search the next delimiter. */
			for( TokenLength = 0; Index < StrLen; Index++, TokenLength++ )
				{
				for( j = 0; j < DelimLen && StrPtr[Index] != DelimPtr[j]; j++ )
					{}
				if( j < DelimLen )
					break;
				}
			}
		*start	= Index;
		}

	if( length != NULL )
		*length = TokenLength;

	if( LockStatus > 0 )
		S_StrUnlock2( str, delim, LockStatus );

	return TokenStart;
	}
/*=========================================================================*//**
s_strtok_c Tested OK!!!
*//*==========================================================================*/
ssize_t s_strtok_c( const s_string_t * restrict str, ssize_t * restrict start, const char * restrict delim, ssize_t * restrict length )
	{
	ssize_t		StrLen, DelimLen;
	ssize_t		Index, j, TokenLength	= 0, TokenStart	= -1;
	const char	*StrPtr;
	int			LockStatus	= 0;

	if( str == NULL || delim == NULL || start == NULL || (void*)str == delim || !S_Validate( str ))
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	/* 'delim' is an empty string or 'str' is an empty string... */
	if(( DelimLen = strlen( delim )) > 0 && ( StrLen = S_StrLen( str )) > 0 && *start >= -StrLen && *start < StrLen )
		{
		if( *start < 0 )
			*start += StrLen;

		StrPtr		= S_ConstCStr( str, 0 );

		/* Skip delimiters at the beginning. */
		for( Index = *start; Index < StrLen; Index++ )
			{
			for( j = 0; j < DelimLen && StrPtr[Index] != delim[j]; j++ )
				{}
			if( j >= DelimLen )
				break;
			}

		/* It is not the end of the string, there may be more tokens... */
		if( Index < StrLen )
			{
			TokenStart	= Index;

			/* Search the next delimiter. */
			for( TokenLength = 0; Index < StrLen; Index++, TokenLength++ )
				{
				for( j = 0; j < DelimLen && StrPtr[Index] != delim[j]; j++ )
					{}
				if( j < DelimLen )
					break;
				}
			}
		*start	= Index;
		}

	if( length != NULL )
		*length = TokenLength;

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return TokenStart;
	}
/*=========================================================================*//**
s_strtok_s Tested OK!!!
*//*==========================================================================*/
ssize_t s_strtok_s( s_string_t * restrict dst, const s_string_t * restrict str, ssize_t * restrict start, const s_string_t * restrict delim, ssize_t delimstart )
	{
	ssize_t		StrLen, DelimLen;
	ssize_t		Index, j, TokenLength, TokenStart	= -1;
	const char	*StrPtr, *DelimPtr;
	int			LockStatus	= 0;

	if( start == NULL || dst == NULL || str == NULL || delim == NULL|| !S_ValidateForWrite( dst ) || !S_Validate( delim ) || !S_Validate( str ))
		return -1;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( dst == str || str == delim || delim == dst )
		return -1;

	if(( dst->Type >= 8 || str->Type >= 8 || delim->Type >= 8 ) && ( LockStatus = S_StrLock3( dst, str, delim )) < 0 )
		return -1;

	/* 'delim' is an empty string or 'str' is an empty string... */
	if(( DelimLen = S_StrLen( delim )) > 0 && ( StrLen = S_StrLen( str )) > 0 && *start >= -StrLen && *start < StrLen )
		{
		if( *start < 0 )
			*start += StrLen;

		StrPtr		= S_ConstCStr( str, 0 );
		DelimPtr	= S_ConstCStr( delim, delimstart );

		/* Skip delimiters at the beginning. */
		for( Index = *start; Index < StrLen; Index++ )
			{
			for( j = 0; j < DelimLen && StrPtr[Index] != DelimPtr[j]; j++ )
				{}
			if( j >= DelimLen )
				break;
			}

		/* It is not the end of the string, there may be more tokens... */
		if( Index < StrLen )
			{
			TokenStart	= Index;

			/* Search the next delimiter. */
			for( TokenLength = 0; Index < StrLen; Index++, TokenLength++ )
				{
				for( j = 0; j < DelimLen && StrPtr[Index] != DelimPtr[j]; j++ )
					{}
				if( j < DelimLen )
					break;
				}
			s_strlcpy_c( dst, &StrPtr[TokenStart], TokenLength );
			}
		*start	= Index;
		}

	if( LockStatus > 0 )
		S_StrUnlock3( dst, str, delim, LockStatus );

	return TokenStart;
	}
/*=========================================================================*//**
s_strtok_sc Tested OK!!!
*//*==========================================================================*/
ssize_t s_strtok_sc( s_string_t * restrict dst, const s_string_t * restrict str, ssize_t * restrict start, const char * restrict delim )
	{
	ssize_t		StrLen, DelimLen;
	ssize_t		Index, j, TokenLength	= 0, TokenStart	= -1;
	const char	*StrPtr;
	int			LockStatus	= 0;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( dst == NULL || str == NULL || dst == str || !S_ValidateForWrite( dst ) || !S_Validate( str ) || delim == NULL || start == NULL )
		return -1;

	if(( dst->Type >= 8 || str->Type >= 8 ) && ( LockStatus = S_StrLock2( dst, str )) < 0 )
		return -1;

	/* 'delim' is an empty string or 'str' is an empty string... */
	if(( DelimLen = strlen( delim )) > 0 && ( StrLen = S_StrLen( str )) > 0 && *start >= -StrLen && *start < StrLen )
		{
		if( *start < 0 )
			*start += StrLen;

		StrPtr		= S_ConstCStr( str, 0 );

		/* Skip delimiters at the beginning. */
		for( Index = *start; Index < StrLen; Index++ )
			{
			for( j = 0; j < DelimLen && StrPtr[Index] != delim[j]; j++ )
				{}
			if( j >= DelimLen )
				break;
			}

		/* It is not the end of the string, there may be more tokens... */
		if( Index < StrLen )
			{
			TokenStart	= Index;

			/* Search the next delimiter. */
			for( TokenLength = 0; Index < StrLen; Index++, TokenLength++ )
				{
				for( j = 0; j < DelimLen && StrPtr[Index] != delim[j]; j++ )
					{}
				if( j < DelimLen )
					break;
				}
			s_strlcpy_c( dst, &StrPtr[TokenStart], TokenLength );
			}
		*start	= Index;
		}

	if( LockStatus > 0 )
		S_StrUnlock2( dst, str, LockStatus );

	return TokenStart;
	}
/*=========================================================================*//**
s_strtok_m Tested OK!!!
*//*==========================================================================*/
s_string_t *s_strtok_m( const s_string_t * restrict str, ssize_t * restrict start, const s_string_t * restrict delim, ssize_t delimstart )
	{
	ssize_t		StrLen, DelimLen;
	ssize_t		Index, j, TokenLength	= 0, TokenStart	= -1;
	const char	*StrPtr, *DelimPtr;
	s_string_t	*Result	= NULL;
	int			LockStatus	= 0;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( str == NULL || delim == NULL || str == delim || !S_Validate( str ) || !S_Validate( delim ) || start == NULL )
		return NULL;

	if(( str->Type >= 8 || delim->Type >= 8 ) && ( LockStatus = S_StrLock2( str, delim )) < 0 )
		return NULL;

	/* 'delim' is an empty string... */
	if(( DelimLen = S_StrLen( delim )) > 0 && delimstart >= -DelimLen && delimstart < DelimLen )
		{
		if( delimstart < 0 )
			delimstart += DelimLen;

		DelimLen   -= delimstart;

		/* 'str' is an empty string... */
		if(( StrLen = S_StrLen( str )) > 0 && *start >= -StrLen && *start < StrLen )
			{
			if( *start < 0 )
				*start += StrLen;

			StrPtr		= S_ConstCStr( str, 0 );
			DelimPtr	= S_ConstCStr( delim, delimstart );

			/* Skip delimiters at the beginning. */
			for( Index = *start; Index < StrLen; Index++ )
				{
				for( j = 0; j < DelimLen && StrPtr[Index] != DelimPtr[j]; j++ )
					{}
				if( j >= DelimLen )
					break;
				}

			/* We have reached the end of the string, there is no more tokens... */
			if( Index < StrLen )
				{
				TokenStart	= Index;

				/* Search the next delimiter. */
				for( TokenLength = 0; Index < StrLen; Index++, TokenLength++ )
					{
					for( j = 0; j < DelimLen && StrPtr[Index] != DelimPtr[j]; j++ )
						{}
					if( j < DelimLen )
						break;
					}
				Result	= s_strldup_c( &StrPtr[TokenStart], TokenLength );
				}
			*start	= Index;
			}
		}

	if( LockStatus > 0 )
		S_StrUnlock2( str, delim, LockStatus );

	return Result;
	}
/*=========================================================================*//**
s_strtok_mc Tested OK!!!
*//*==========================================================================*/
s_string_t *s_strtok_mc( const s_string_t * restrict str, ssize_t * restrict start, const char * restrict delim )
	{
	ssize_t		StrLen, DelimLen;
	ssize_t		Index, j, TokenLength	= 0, TokenStart	= -1;
	const char	*StrPtr;
	s_string_t	*Result	= NULL;
	int			LockStatus	= 0;

	if( str == NULL || !S_Validate( str ) || delim == NULL || start == NULL )
		return NULL;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return NULL;

	/* 'delim' is an empty string or 'str' is an empty string... */
	if(( DelimLen = strlen( delim )) > 0 && ( StrLen = S_StrLen( str )) > 0 && *start >= -StrLen && *start < StrLen )
		{
		if( *start < 0 )
			*start += StrLen;

		StrPtr		= S_ConstCStr( str, 0 );

		/* Skip delimiters at the beginning. */
		for( Index = *start; Index < StrLen; Index++ )
			{
			for( j = 0; j < DelimLen && StrPtr[Index] != delim[j]; j++ )
				{}
			if( j >= DelimLen )
				break;
			}

		/* We have reached the end of the string, there is no more tokens... */
		if( Index < StrLen )
			{
			TokenStart	= Index;

			/* Search the next delimiter. */
			for( TokenLength = 0; Index < StrLen; Index++, TokenLength++ )
				{
				for( j = 0; j < DelimLen && StrPtr[Index] != delim[j]; j++ )
					{}
				if( j < DelimLen )
					break;
				}
			Result	= s_strldup_c( &StrPtr[TokenStart], TokenLength );
			}
		*start	= Index;
		}

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return Result;
	}
/*============================================================================*/
ssize_t s_strspn( const s_string_t * restrict str, ssize_t start, const s_string_t * restrict charset, ssize_t csstart )
	{
	ssize_t		StrLen, CharSetLen;
	ssize_t		Count	= -1, j;
	const char	*StrPtr, *CharSetPtr;
	int			LockStatus	= 0;

	if( str == NULL || !S_Validate( str ) || charset == NULL || !S_Validate( charset ))
		return -1;

	if(( str->Type >= 8 || charset->Type >= 8 ) && ( LockStatus = S_StrLock2( str, charset )) < 0 )
		return -1;

	/* 'charset' is an empty string... */
	if(( CharSetLen = S_StrLen( charset )) > 0 && csstart >= -CharSetLen && csstart < CharSetLen )
		{
		if( csstart < 0 )
			csstart  += CharSetLen;

		CharSetLen -= csstart;

		/* 'str' is an empty string... */
		if(( StrLen = S_StrLen( str )) > 0 && start >= -StrLen && start < StrLen )
			{
			if( start < 0 )
				start  += StrLen;

			StrPtr		= S_ConstCStr( str, 0 );
			CharSetPtr	= S_ConstCStr( charset, csstart );

			for( Count = 0; Count < StrLen; Count++ )
				{
				for( j = 0; j < CharSetLen && StrPtr[start+Count] != CharSetPtr[j]; j++ )
					{}
				if( j >= CharSetLen )
					break;
				}
			}
		}

	if( LockStatus > 0 )
		S_StrUnlock2( str, charset, LockStatus );

	return Count;
	}
/*============================================================================*/
ssize_t s_strspn_c( const s_string_t * restrict str, ssize_t start, const char * restrict charset )
	{
	ssize_t		StrLen, CharSetLen;
	ssize_t		Count	= -1, j;
	const char	*StrPtr;
	int			LockStatus	= 0;

	if( str == NULL || !S_Validate( str ) || charset == NULL )
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	/* 'charset' is an empty string... */
	if(( CharSetLen = strlen( charset )) > 0 && ( StrLen = S_StrLen( str )) > 0 && start >= -StrLen && start < StrLen )
		{
		if( start < 0 )
			start  += StrLen;

		StrPtr		= S_ConstCStr( str, 0 );

		for( Count = 0; Count < StrLen; Count++ )
			{
			for( j = 0; j < CharSetLen && StrPtr[start+Count] != charset[j]; j++ )
				{}
			if( j == CharSetLen )
				break;
			}
		}

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return Count;
	}
/*============================================================================*/
ssize_t s_strcspn( const s_string_t * restrict str, ssize_t start, const s_string_t * restrict charset, ssize_t csstart )
	{
	ssize_t		StrLen, CharSetLen;
	ssize_t		Count	= -1, j;
	const char	*StrPtr, *CharSetPtr;
	int			LockStatus	= 0;

	if( str == NULL || !S_Validate( str ) || charset == NULL || !S_Validate( charset ))
		return -1;

	if(( str->Type >= 8 || charset->Type >= 8 ) && ( LockStatus = S_StrLock2( str, charset )) < 0 )
		return -1;

	/* 'charset' is an empty string... */
	if(( CharSetLen = S_StrLen( charset )) > 0 && csstart >= -CharSetLen && csstart < CharSetLen )
		{
		if( csstart < 0 )
			csstart  += CharSetLen;

		CharSetLen -= csstart;

		/* 'str' is an empty string... */
		if(( StrLen = S_StrLen( str )) > 0 && start >= -StrLen && start < StrLen )
			{
			if( start < 0 )
				start  += StrLen;

			StrPtr		= S_ConstCStr( str, 0 );
			CharSetPtr	= S_ConstCStr( charset, csstart );

			for( Count = 0; Count < StrLen; Count++ )
				for( j = 0; j < CharSetLen; j++ )
					if( StrPtr[start+Count] == CharSetPtr[j] )
						{
						if( LockStatus > 0 )
							S_StrUnlock2( str, charset, LockStatus );
						return Count;
						}
			}
		}

	if( LockStatus > 0 )
		S_StrUnlock2( str, charset, LockStatus );

	return Count;
	}
/*============================================================================*/
ssize_t s_strcspn_c( const s_string_t * restrict str, ssize_t start, const char * restrict charset )
	{
	ssize_t		StrLen, CharSetLen;
	ssize_t		Count	= -1, j;
	const char	*StrPtr;
	int			LockStatus	= 0;

	if( str == NULL || !S_Validate( str ) || charset == NULL )
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	/* 'charset' is an empty string or 'str' is an empty string... */
	if(( CharSetLen = strlen( charset )) > 0 && ( StrLen = S_StrLen( str )) > 0 && start >= -StrLen && start < StrLen )
		{
		if( start < 0 )
			start  += StrLen;

		StrPtr		= S_ConstCStr( str, 0 );

		for( Count = 0; Count < StrLen; Count++ )
			for( j = 0; j < CharSetLen; j++ )
				if( StrPtr[start+Count] == charset[j] )
					{
					if( LockStatus == 1 )
						S_StrUnlock( str );
					return Count;
					}
		}

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return Count;
	}
/*=========================================================================*//**
<pre><samp>
s_extract_?e
+--------------------------------------------------------------------------------
|            ss  se               ss  se           ss = srcstart
|        +---+---+---+        +---+---+---+        se = srcend
|src:    | A | B | C |        | A | B | C |
|        +---+---+---+        +---+---+---+
|                        =>
|                             +---+
|dst:      ?                  | B |
|                             +---+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
s_string_t *s_extract_me( const s_string_t * restrict src, ssize_t start, ssize_t end )
	{
	ssize_t		SrcLen;
	s_string_t	*Result		= NULL;
	int			LockStatus	= 0;

	if( src == NULL || !S_Validate( src ))
		return NULL;	/* Would it be better returning an empty s_string??? */

	if( src->Type >= 8 && ( LockStatus = S_StrLock( src )) < 0 )
		return NULL;

	if(( SrcLen = S_StrLen( src )) > 0 && start < SrcLen )
		{
		if( start < -SrcLen )
			start	= 0;
		else if( start < 0 )
			start  += SrcLen;

		if( end >= SrcLen )
			end		= SrcLen - 1;
		else if( end < -SrcLen )
			end		= 0;
		else if( end < 0 )
			end	   += SrcLen;

		if( start <= end )
			Result	= s_strndup_c( S_ConstCStr( src, start ), end - start + 1 );
		}

	if( LockStatus == 1 )
		S_StrUnlock( src );

	return Result;
	}
/*=========================================================================*//**
<pre><samp>
s_extract_?ec
+--------------------------------------------------------------------------------
|            ss  se               ss  se           ss = srcstart
|        +---+---+---+        +---+---+---+        se = srcend
|src:    | A | B | C |        | A | B | C |
|        +---+---+---+        +---+---+---+
|                        =>
|                             +---+
|dst:      ?                  | B |
|                             +---+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
s_string_t *s_extract_mec( const char * restrict src, ssize_t start, ssize_t end )
	{
	ssize_t	SrcLen;

	if( src == NULL )
		return NULL;	/* Would it be better returning an empty s_string??? */

	if(( SrcLen = strlen( src )) == 0 )
		return NULL;

	if( start >= SrcLen )
		return NULL;

	if( start < -SrcLen )
		start	= 0;
	else if( start < 0 )
		start  += SrcLen;

	if( end >= SrcLen )
		end		= SrcLen - 1;
	else if( end < -SrcLen )
		end		= 0;
	else if( end < 0 )
		end	   += SrcLen;

	if( start > end )
		return NULL;	/* Would it be better returning an empty s_string??? */

	return s_strndup_c( src + start, end - start + 1 );
	}
/*=========================================================================*//**
<pre><samp>
s_extract_?l
+--------------------------------------------------------------------------------
|            ss                       ss               ss = srcstart
|        +---+-------+---+        +---+-------+---+
|src:    | A |   B   | C |        | A |   B   | C |
|        +---+-------+---+        +---+-------+---+
|            +--len--+                +--len--+
|
|                            =>
|                                 +--len--+
|                                 +-------+
||dst:      ?                      |   B   |
|                                 +-------+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
s_string_t *s_extract_ml( const s_string_t * restrict src, ssize_t start, ssize_t len )
	{
	ssize_t		SrcLen;
	s_string_t	*Result		= NULL;
	int			LockStatus	= 0;

	if( src == NULL || !S_Validate( src ) || len <= 0 )
		return NULL;	/* Would it be better returning an empty s_string??? */

	if( src->Type >= 8 && ( LockStatus = S_StrLock( src )) < 0 )
		return NULL;

	if(( SrcLen = S_StrLen( src )) == 0 || start >= SrcLen )
		{
		if( start < -SrcLen )
			start	= 0;
		else if( start < 0 )
			start  += SrcLen;

		if( start + len > SrcLen )
			len		= SrcLen - start;

		Result	= s_strndup_c( S_ConstCStr( src, start ), len );
		}

	if( LockStatus == 1 )
		S_StrUnlock( src );

	return Result;
	}
/*=========================================================================*//**
<pre><samp>
s_extract_?l?
+--------------------------------------------------------------------------------
|            ss                       ss               ss = srcstart
|        +---+-------+---+        +---+-------+---+
|src:    | A |   B   | C |        | A |   B   | C |
|        +---+-------+---+        +---+-------+---+
|            +--len--+                +--len--+
|
|                            =>
|                                 +--len--+
|                                 +-------+
|dst:      ?                      |   B   |
|                                 +-------+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
s_string_t *s_extract_mlc( const char * restrict src, ssize_t start, ssize_t len )
	{
	ssize_t	SrcLen;

	if( src == NULL || len <= 0 )
		return NULL;	/* Would it be better returning an empty s_string??? */

	SrcLen		= strlen( src );

	if( start < -SrcLen )
		start	= 0;
	else if( start < 0 )
		start  += SrcLen;

	if( start >= SrcLen )
		return NULL;	/* Would it be better returning an empty s_string??? */

	if( start + len > SrcLen )
		len		= SrcLen - start;

	return s_strndup_c( src + start, len );
	}
/*=========================================================================*//**
<pre><samp>
s_extract_e
+--------------------------------------------------------------------------------
|            ss  se               ss  se           ss = srcstart
|        +---+---+---+        +---+---+---+        se = srcend
|src:    | A | B | C |        | A | B | C |
|        +---+---+---+        +---+---+---+
|                        =>
|                             +---+
|dst:      ?                  | B |
|                             +---+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_extract_e( s_string_t * restrict dst, const s_string_t * restrict src, ssize_t start, ssize_t end )
	{
	ssize_t	SrcLen;
	int		Result	= -1, LockStatus	= 0;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( dst == NULL || src == NULL || dst == src || !S_ValidateForWrite( dst ) || !S_Validate( src ))
		return -1;	/* Would it be better returning zero??? */

	if(( dst->Type >= 8 || src->Type >= 8 ) && ( LockStatus = S_StrLock2( dst, src )) < 0 )
		return -1;

	if(( SrcLen = S_StrLen( src )) == 0 || start >= SrcLen )
		Result	= s_strcpy_c( dst, "" );
	else
		{
		if( start < -SrcLen )
			start	= 0;
		else if( start < 0 )
			start  += SrcLen;

		if( end > SrcLen )
			end	= SrcLen - 1;
		else if( end < -SrcLen )
			end		= 0;
		else if( end < 0 )
			end	   += SrcLen;

		if( start > end )
			Result	= s_strcpy_c( dst, "" );
		else
			Result	= s_strlcpy_c( dst, S_ConstCStr( src, start ), end - start + 1 );
		}

	if( LockStatus > 0 )
		S_StrUnlock2( dst, src, LockStatus );

	return Result;
	}
/*=========================================================================*//**
<pre><samp>
s_extract_ec
+--------------------------------------------------------------------------------
|            ss  se               ss  se           ss = srcstart
|        +---+---+---+        +---+---+---+        se = srcend
|src:    | A | B | C |        | A | B | C |
|        +---+---+---+        +---+---+---+
|                        =>
|                             +---+
|dst:      ?                  | B |
|                             +---+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_extract_ec( s_string_t * restrict dst, const char * restrict src, ssize_t start, ssize_t end )
	{
	ssize_t	SrcLen;
	int		Result	= -1, LockStatus	= 0;

	if( dst == NULL || src == NULL || !S_ValidateForWrite( dst ))
		return -1;	/* Would it be better returning zero??? */

	if( dst->Type >= 8 && ( LockStatus = S_StrLock( dst )) < 0 )
		return -1;

	if(( SrcLen = strlen( src )) == 0 || start >= SrcLen )
		Result	= s_strcpy_c( dst, "" );
	else
		{
		if( start < -SrcLen )
			start	= 0;
		else if( start < 0 )
			start  += SrcLen;

		if( end >= SrcLen )
			end		= SrcLen - 1;
		else if( end < -SrcLen )
			end		= 0;
		else if( end < 0 )
			end	   += SrcLen;

		if( start > end )
			Result	= s_strcpy_c( dst, "" );
		else
			Result	= s_strlcpy_c( dst, src + start, end - start + 1 );
		}

	if( LockStatus == 1 )
		S_StrUnlock( dst );

	return Result;
	}
/*=========================================================================*//**
<pre><samp>
s_extract_l
+--------------------------------------------------------------------------------
|            ss                       ss               ss = srcstart
|        +---+-------+---+        +---+-------+---+
|src:    | A |   B   | C |        | A |   B   | C |
|        +---+-------+---+        +---+-------+---+
|            +--len--+                +--len--+
|                            =>
|                                 +--len--+
|                                 +-------+
|dst:      ?                      |   B   |
|                                 +-------+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_extract_l( s_string_t * restrict dst, const s_string_t * restrict src, ssize_t start, ssize_t len )
	{
	ssize_t	SrcLen;
	int		Result	= -1, LockStatus	= 0;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( dst == NULL || src == NULL || dst == src || !S_ValidateForWrite( dst ))
		return -1;

	if(( dst->Type >= 8 || src->Type >= 8 ) && ( LockStatus = S_StrLock2( dst, src )) < 0 )
		return -1;

	if( len <= 0 || !S_Validate( src ) || ( SrcLen = S_StrLen( src )) == 0 || start >= SrcLen )
		Result	= s_strcpy_c( dst, "" );	/* Would it be better returning zero??? */
	else
		{
		if( start < -SrcLen )
			start	= 0;
		else if( start < 0 )
			start  += SrcLen;

		if( start + len > SrcLen )
			len		= SrcLen - start;

		Result	= s_strlcpy( dst, src, start, len );
		}

	if( LockStatus > 0 )
		S_StrUnlock2( dst, src, LockStatus );

	return Result;
	}
/*=========================================================================*//**
<pre><samp>
s_extract_lc
+--------------------------------------------------------------------------------
|            ss                       ss               ss = srcstart
|        +---+-------+---+        +---+-------+---+
|src:    | A |   B   | C |        | A |   B   | C |
|        +---+-------+---+        +---+-------+---+
|            +--len--+                +--len--+
|                            =>
|                                 +--len--+
|                                 +-------+
|dst:      ?                      |   B   |
|                                 +-------+
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_extract_lc( s_string_t * restrict dst, const char * restrict src, ssize_t start, ssize_t len )
	{
	ssize_t	SrcLen;

	if( dst == NULL || !S_ValidateForWrite( dst ))
		return -1;	/* Would it be better returning zero??? */

	if( len <= 0 || src == NULL || ( SrcLen = strlen( src )) == 0 || start >= SrcLen )
		return s_strcpy_c( dst, "" );

	if( start < -SrcLen )
		start	= 0;
	else if( start < 0 )
		start  += SrcLen;

	if( start + len > SrcLen )
		len		= SrcLen - start;

	return s_strlcpy_c( dst, src, len );
	}
/*============================================================================*/
/*============================================================================*/
static ssize_t s_fill_l_calculate( const s_string_t * restrict dst, ssize_t *dstlen, ssize_t *start, ssize_t len )
	{
	ssize_t	StrAllocLen;

	if( dst == NULL || !S_ValidateForWrite( dst ) || dstlen == NULL || start == NULL || len == 0 )
		return -1;

	*dstlen		= S_StrLen( dst );
	StrAllocLen	= S_StrAllocLen( dst );

	if( *start >= StrAllocLen )
		return -1;

	if( *start < 0 )
		*start += *dstlen;

	if( len < 0 )
		len	   += StrAllocLen - *start + 1;

	if( *start < 0 )
		{
		len	   += *start;
		if( len <= 0 )
			return -1;
		*start	= 0;
		}
	else if( *start > *dstlen )
		{
		if( len <= 0 )
			return -1;
		len	   += *start - *dstlen;
		*start	= *dstlen;
		}

	if( len <= 0 )
		return -1;

	if( *start + len > StrAllocLen )
		len		= StrAllocLen - *start;

	return len;
	}
/*=========================================================================*//**
<pre><samp>
s_fill_l
+--------------------------------------------------------------------------------
|
|src:    'c'
|
|            +----len----+       =>           +----len----+
|        +---+-----------+---+            +---+----   ----+---+    ds = dststart
|dst:    | A |     B     | D |            | A |cccc...cccc| D |
|        +---+-----------+---+            +---+----   ----+---+
|            ds                               ds
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*=========================================================================*//**
s_fill_l tested OK!
*//*==========================================================================*/
ssize_t s_fill_l( s_string_t * restrict dst, ssize_t dststart, ssize_t len, int filler )
	{
	char	*DstPtr;
	ssize_t	DstLen;
	int		LockStatus	= 0;

	if( filler == '\0' || len == 0 || dst == NULL || !S_ValidateForWrite( dst ))
		return -1;

	if( dst->Type >= 8 && ( LockStatus = S_StrLock( dst )) < 0 )
		return -1;

	if(( len = s_fill_l_calculate( dst, &DstLen, &dststart, len )) > 0 )
		{
		if(( DstPtr = S_CStr( dst )) == NULL )
			len	= -1;
		else
			{
			memset( &DstPtr[dststart], filler, len );

			if( dststart + len > DstLen )
				{
				DstPtr[dststart+len]	= '\0';
				S_SetUsedLen( dst, dststart + len );
				}
			}
		}

	if( LockStatus == 1 )
		S_StrUnlock( dst );

	return len;
	}
/*=========================================================================*//**
<pre><samp>
s_fill_ls
+--------------------------------------------------------------------------------
|            ss                               ss                  ss = srcstart
|        +---+---+                        +---+---+
|src:    | A | B |                        | A | B |
|        +---+---+                        +---+---+
|                                 =>
|            +----len----+                    +----len----+
|        +---+-----------+---+            +---+---+   +---+---+   ds = dststart
|dst:    | C |     D     | E |            | C | B |...| B | E |
|        +---+-----------+---+            +---+---+   +---+---+
|            ds                               ds
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_fill_ls( s_string_t * restrict dst, ssize_t dststart, ssize_t len, const s_string_t * restrict src, ssize_t srcstart )
	{
	char		*DstPtr;
	const char	*SrcPtr;
	ssize_t		DstLen, SrcLen, RemainingLen, FragmentLen;
	int			LockStatus	= 0;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( dst == NULL || src == NULL || dst == src || !S_Validate( dst ) || !S_Validate( src ))
		return -1;

	if(( dst->Type >= 8 || src->Type >= 8 ) && ( LockStatus = S_StrLock2( dst, src )) < 0 )
		return -1;

	if(( len = s_fill_l_calculate( dst, &DstLen, &dststart, len )) > 0 )
		{
		if(( DstPtr = S_CStr( dst )) == NULL || ( SrcLen = S_StrLen( src )) <= 0 || srcstart < -SrcLen || srcstart >= SrcLen )
			len	= -1;
		else
			{
			if( srcstart < 0 )
				srcstart   += SrcLen;
			SrcLen -= srcstart;

			SrcPtr = S_ConstCStr( src, 0 );

			for( RemainingLen = len; RemainingLen > 0; RemainingLen -= FragmentLen, dststart += FragmentLen )
				{
				FragmentLen	= ssmin( RemainingLen, SrcLen );
				memcpy( &DstPtr[dststart], SrcPtr, FragmentLen );
				}

			if( dststart >= DstLen )
				{
				DstPtr[dststart]	= '\0';
				S_SetUsedLen( dst, dststart );
				}
			}
		}

	if( LockStatus > 0 )
		S_StrUnlock2( dst, src, LockStatus );

	return len;
	}
/*=========================================================================*//**
<pre><samp>
s_fill_lc
+--------------------------------------------------------------------------------
|
|        +---+                            +---+
|src:    | A |                            | A |
|        +---+                            +---+
|                                 =>
|            +----len----+                    +----len----+
|        +---+-----------+---+            +---+---+   +---+---+   ds = dststart
|dst:    | C |     D     | E |            | C | A |...| A | E |
|        +---+-----------+---+            +---+---+   +---+---+
|            ds                               ds
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_fill_lc( s_string_t * restrict dst, ssize_t dststart, ssize_t len, const char * restrict src )
	{
	char		*DstPtr;
	ssize_t		DstLen, SrcLen, RemainingLen, FragmentLen;
	int			LockStatus	= 0;

	if(  len == 0 || dst == NULL || src == NULL || !S_ValidateForWrite( dst ))
		return -1;

	if(( len = s_fill_l_calculate( dst, &DstLen, &dststart, len )) <= 0 )
		return len;

	if( dst->Type >= 8 && ( LockStatus = S_StrLock( dst )) < 0 )
		return -1;

	if(( DstPtr = S_CStr( dst )) == NULL || ( SrcLen = strlen( src )) < 0 )
		len	= -1;
	else
		{
		for( RemainingLen = len; RemainingLen > 0; RemainingLen -= FragmentLen, dststart += FragmentLen )
			{
			FragmentLen	= ssmin( RemainingLen, SrcLen );
			memcpy( &DstPtr[dststart], src, FragmentLen );
			}

		if( dststart >= DstLen )
			{
			DstPtr[dststart]	= '\0';
			S_SetUsedLen( dst, dststart );
			}
		}

	if( LockStatus == 1 )
		S_StrUnlock( dst );

	return len;
	}
/*=========================================================================*//**
<pre><samp>
s_replace_e
+--------------------------------------------------------------------------------
|            ss                   ss               ss = srcstart
|        +---+---+---+        +---+---+---+
|src:    | A | B | C |        | A | B | C |
|        +---+---+---+        +---+---+---+
|                        =>
|        +---+---+---+        +---+---+---+        ds = dststart
|dst:    | D | E | F |        | D | B | F |        de = dstend
|        +---+---+---+        +---+---+---+
|            ds  de               ds  de
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*=========================================================================*//**
s_replace_e tested OK!
*//*==========================================================================*/
ssize_t s_replace_e( s_string_t * restrict dst, ssize_t start, ssize_t end, const s_string_t * restrict src, ssize_t srcstart, int filler )
	{
	ssize_t		SrcLen, DstLen, DstAllocLen, Len, TransfLen;
	ssize_t 	LeftFill	= 0, RightFill	= 0;
	char		*DstPtr;
	const char	*SrcPtr;

	if( dst == NULL || !S_ValidateForWrite( dst ) || src == NULL || !S_Validate( src ))
		return -1;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( dst == src )
		return -1;

	DstAllocLen	= S_StrAllocLen( dst );

	if( dst->Type != 4 && start >= DstAllocLen )
		return 0;

	DstLen		= S_StrLen( dst );

	if( end < -DstLen )
		return 0;

	if( end < 0 )
		end	   += DstLen;
	else if( dst->Type != 4 && end >= DstAllocLen )
		end		= DstAllocLen - 1;

	if( start < 0 )
		start  += DstLen;

	if( end < start )
		return -1;

	SrcLen		= S_StrLen( src );

	if( srcstart < 0 )
		srcstart   += SrcLen;

	if( dst->Type == 4 && end >= DstAllocLen )
		{
		if( S_Realloc( dst, end + 1 + REALLOC_SLACK, 1 ) == NULL )
			return -1;
		DstAllocLen = S_StrAllocLen( dst );
		}

	Len			= end - start + 1;

	if( start < 0 )
		{
		Len			= end - 0 + 1;
		srcstart   -= start;
		start		= 0;
		}

	TransfLen		= Len;

	if( srcstart < -Len || srcstart >= SrcLen )
		{
		if( filler != '\0' )
			LeftFill	= Len;
		srcstart	= SrcLen;
		TransfLen	= 0;
		}
	else if( srcstart < 0 )
		{
		if( filler != '\0' )
			LeftFill	= -srcstart;
		else
			{
			start	   -= srcstart;
			Len		   += srcstart;
			}
		TransfLen  += srcstart;
		srcstart	= 0;
		}

	if( Len - LeftFill > SrcLen - srcstart )
		{
		TransfLen	= SrcLen - srcstart;
		if( filler != '\0' )
			RightFill	= Len - LeftFill - TransfLen;
		else
			Len		    = LeftFill + TransfLen;;
		}

	/* There are one or more gaps to fill, but the filler is zero... */
	if( filler == 0 && ( LeftFill > 0 || RightFill > 0 || start > DstLen ))
		/* ...the operation is not possible. */
		return -1;

	if(( DstPtr = S_CStr( dst )) == NULL )
		return -1;

	SrcPtr = S_ConstCStr( src, 0 );

	/* There s a gap between the current end of the string and the start position... */
	if( start > DstLen )
		/* ...let's fill the gap with the 'filler'. */
		memset( &DstPtr[DstLen], filler, start - DstLen );

	/* There is a gap on the left of the destination... */
	if( LeftFill > 0 )
		/* ...let's fill the gap with the 'filler'. */
		memset( &DstPtr[start], filler, LeftFill );

	if( TransfLen > 0 )
		memcpy( &DstPtr[start+LeftFill], &SrcPtr[srcstart], TransfLen );

	if( RightFill > 0 )
		memset( &DstPtr[start+LeftFill+TransfLen], filler, RightFill );

	/* Let's calculate how many characters were changed in the destination. */
	LeftFill		= 0;
	if( start > DstLen )
		LeftFill	= start - DstLen;

	if( start + Len > DstLen )
		DstLen		= start + Len;

	DstPtr[DstLen]	= '\0';

	S_SetUsedLen( dst, DstLen );

	return Len + LeftFill;

#if 0
	if( end >= DstMaxLen )
		end		= DstMaxLen - 1;
	else if( end < 0 )
		end	   += DstLen;

	if( start < 0 )
		start  += DstLen;

	if( end < start )
		return -1;

	SrcLen		= S_StrLen( src );

	if( srcstart < 0 )
		srcstart   += SrcLen;

	Len	= end - start + 1;

	if( start < 0 )
		{
		Len			= end - 0 + 1;
		srcstart   -= start;
		start		= 0;
		}

	if( srcstart < 0 )
		{
		LeftFill	= ssmin( LeftFill - srcstart, Len );
		srcstart	= 0;
		}

	if( srcstart > SrcLen )
		srcstart	= SrcLen;

	if( srcstart + Len >= SrcLen )
		RightFill	= SrcLen - srcstart;

	/* There are one or more gaps to fill, but the filler is zero... */
	if( filler == 0 && ( LeftFill > 0 || RightFill > 0 || start > DstLen ))
		/* ...the operation is not possible. */
		return -1;

	if(( DstPtr = S_CStr( dst )) == NULL )
		return -1;

	S_ConstCStr( src, 0 );

	if( start > DstLen )
		memset( &DstPtr[DstLen], filler, start - DstLen );

	if( LeftFill > 0 )
		{
		memset( &DstPtr[start], filler, LeftFill );
		start  += LeftFill;
		}

	memcpy( &DstPtr[start], &SrcPtr[srcstart], Len - LeftFill - RightFill );
	start  += Len - LeftFill - RightFill;

	if( RightFill > 0 )
		memset( &DstPtr[start], filler, RightFill );

	return Len;
#endif
	}
/*=========================================================================*//**
<pre><samp>
s_replace*
+--------------------------------------------------------------------------------
|
|        +---+---+            +---+---+
|src:    | A | B |            | A | B |
|        +---+---+            +---+---+
|                             +---+     <- de - ds + 1
|                        =>
|        +---+---+---+        +---+---+---+        ds = dststart
|dst:    | C | D | E |        | C | A | E |        de = dstend
|        +---+---+---+        +---+---+---+
|            ds  de               ds  de
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_replace_ec( s_string_t * restrict dst, ssize_t start, ssize_t end, const char * restrict src, int filler )
	{
	ssize_t	SrcLen, DstLen, DstAllocLen, Len, SrcStart;
	char	*DstPtr;

	if( dst == NULL || !S_ValidateForWrite( dst ) || src == NULL )
		return -1;

	if( start >= ( DstAllocLen = S_StrAllocLen( dst )))
		return -1;

	if( end < -( DstLen = S_StrLen( dst )))
		return -1;

	SrcStart	= 0;

	if( start < -DstLen )
		{
		SrcStart= -( start + DstLen );
		start	= 0;
		}
	else if( start < 0 )
		start  += DstLen;

	if( end >= DstAllocLen )
		end		= DstAllocLen - 1;
	else if( end < 0 )
		end	   += DstLen;

	SrcLen = strlen( src );

	if( start > end || SrcStart >= SrcLen )
		return -1;

	if( dst->Type == 4 && start + end > DstAllocLen )
		{
/*
		S_Realloc( dst, end + 1 + REALLOC_SLACK, 1 )
*/
		if( S_Realloc( dst, start + end + REALLOC_SLACK, 1 ) == NULL )
			return -1;
		DstAllocLen = S_StrAllocLen( dst );
		}
/*
	if( end >= DstAllocLen )
		end	= DstAllocLen - 1;
	if( start > end )
		return -1;
*/

	Len			= ssmin( end - start + 1, SrcLen - SrcStart );

	DstPtr		= S_CStr( dst );

	if( start > DstLen )
		{
		if( filler == 0 )
			return -1;
		else
			memset( DstPtr, filler, start - DstLen );
		}

	memcpy( DstPtr + start, src + SrcStart, Len );

	if( start + Len > DstLen )
		{
		*DstPtr	= '\0';
		S_SetUsedLen( dst, start + Len );
		}

	return Len;
	}
/*=========================================================================*//**
<pre><samp>
s_replace_l
+--------------------------------------------------------------------------------
|            ss                       ss                   ss = srcstart
|        +---+-------+---+        +---+-------+---+
|src:    | A |   B   | C |        | A |   B   | C |
|        +---+-------+---+        +---+-------+---+
|			 +--len--+                +--len--+
|
|                            =>
|
|			+--len--+                +--len--+
|        +---+-------+---+        +---+-------+---+        ds = dststart
|dst:    | D |   E   | F |        | D |   B   | F |
|        +---+-------+---+        +---+-------+---+
|            ds                       ds
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
ssize_t s_replace_l( s_string_t * restrict dst, ssize_t start, ssize_t len, const s_string_t * restrict src, ssize_t srcstart, int filler )
	{
	ssize_t		SrcLen, DstLen, DstAllocLen, AuxLen;
	char		*DstPtr;
	const char	*SrcPtr;

	if( dst == NULL || !S_ValidateForWrite( dst ) || src == NULL || !S_Validate( src ))
		return -1;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( dst == src )
		return -1;

	if( len <= 0 )
		return 0;

	SrcLen = S_StrLen( src );

	if( srcstart < 0 )
		srcstart   += SrcLen;

	DstLen		= S_StrLen( dst );

	if( start < 0 )
		{
		start   += DstLen + 1;
		if( start < 0 )
			{
			srcstart   -= start;
			len		   += start;
			start		= 0;
			}
		if( len <= 0 )
			return 0;
		}

	if( filler == '\0' )
		{
		if( srcstart >= SrcLen )
			return 0;
		if( start > DstLen )
			return -1;
		}

	DstAllocLen = S_StrAllocLen( dst );

	/* The s_string is dynamic and it must grow... */
	if( dst->Type == 4 && ( start >= DstAllocLen || start + len > DstAllocLen ))
		{
		/* ...let's make it grow... */
		if( S_Realloc( dst, start + len + REALLOC_SLACK, 1 ) == NULL )
			/* ...but it was not possible. */
			return -1;
		DstAllocLen	= S_StrAllocLen( dst );
		}

	if( start >= DstAllocLen )
		return 0;
	if( start + len > DstAllocLen )
		len		= DstAllocLen - start + 1;

	DstPtr		= S_CStr( dst );

	if( start > DstLen )
		memset( &DstPtr[DstLen], filler, start - DstLen );

	if( srcstart < 0 )
		{
		AuxLen	= ssmin( -srcstart, DstAllocLen - start );

		if( filler != 0 )
			memset( &DstPtr[start], filler, AuxLen );

		start	   += AuxLen;
		len		   -= AuxLen;
		srcstart	= 0;
		if( start > DstLen )
			DstPtr[start]	= '\0';
		if( start >= DstAllocLen || len <= 0 )
			{
			S_SetUsedLen( dst, start );
			return 1;
			}
		}

	if( srcstart < SrcLen )
		{
		AuxLen		= ssmin( len, SrcLen - srcstart );
		SrcPtr		= S_ConstCStr( src, 0 );
		memcpy( &DstPtr[start], &SrcPtr[srcstart], AuxLen );

		start	   += AuxLen;
		len		   -= AuxLen;
		}

	if( len > 0 )
		{
		if( filler != 0 )
			memset( &DstPtr[start], filler, len );
		start	   += len;
		}

	if( start > DstLen )
		{
		DstPtr[start]	= '\0';
		S_SetUsedLen( dst, start );
		}

	return len;
	}
/*=========================================================================*//**
<pre><samp>
s_replace_lc
+--------------------------------------------------------------------------------
|
|        +-------+---+            +-------+---+
|src:    |   A   | B |            |   A   | B |
|        +-------+---+            +-------+---+
|        +--len--+                +--len--+
|
|                            =>
|
|			+--len--+                +--len--+
|        +---+-------+---+        +---+-------+---+        ds = dststart
|dst:    | C |   D   | E |        | C |   A   | E |
|        +---+-------+---+        +---+-------+---+
|            ds                       ds
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_replace_lc( s_string_t * restrict dst, ssize_t start, ssize_t len, const char * restrict src, int filler )
	{
	ssize_t	SrcLen, DstLen, DstMaxLen, SrcStart;
	char	*DstPtr;

	if( dst == NULL || !S_ValidateForWrite( dst ) || src == NULL )
		return -1;

	if( len <= 0 )
		return 0;

	if( start >= ( DstMaxLen = S_StrMaxLen( dst )))
		return 0;

	if( start + len > DstMaxLen )
		len		= DstMaxLen - start;

	DstLen		= S_StrLen( dst );

	SrcStart	= 0;

	if( start < -DstLen )
		{
		SrcStart= -( start + DstLen );
		start	= 0;
		}
	else if( start < 0 )
		start  += DstLen;

	SrcLen = strlen( src );

	if( SrcStart >= SrcLen )
		return 0;

	len			= ssmin( len, SrcLen - SrcStart );
	DstPtr		= S_CStr( dst );

	if( start > DstLen )
		{
		if( filler == 0 )
			return -1;
		else
			memset( DstPtr, filler, start - DstLen );
		}

	memcpy( DstPtr + start, src + SrcStart, len );

	if( start + len > DstLen )
		{
		*DstPtr	= '\0';
		S_SetUsedLen( dst, start + len );
		}

	return len;
	}
/*============================================================================*/
ssize_t s_strlwr_e( s_string_t * restrict str, ssize_t start, ssize_t end )
	{
	char	*Ptr;
	ssize_t	UsedLen;
	ssize_t	Index, Count	= -1;
	int		LockStatus		= 0;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	UsedLen	= S_StrLen( str );

	if( start < 0 && ( start += UsedLen ) < 0 )
		start	= 0;

	if( end >= UsedLen )
		end		= UsedLen;
	else if( end < 0 )
		end	   += UsedLen;

	if( end < start || start >= UsedLen )
		Count	=  0;
	else if(( Ptr = S_CStr( str )) != NULL )
		{
		for( Count = 0, Index = start; Index <= end; Index++ )
			if( isupper( Ptr[Index] ))
				{
				Count++;
				Ptr[Index]	= tolower( Ptr[Index] );
				}
		}

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return Count;
	}
/*============================================================================*/
ssize_t s_strlwr_l( s_string_t * restrict str, ssize_t start, ssize_t len )
	{
	char	*Ptr;
	ssize_t	UsedLen;
	ssize_t	Index, Count;
	int		LockStatus	= 0;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	if( len <= 0 )
		return 0;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	UsedLen	= S_StrLen( str );

	if( start < 0 && ( start += UsedLen ) < 0 )
		{
		len	   += start;
		start	= 0;
		}

	if( len <= 0 || UsedLen == 0 || start >= UsedLen )
		Count	= 0;
	else
		{
		if( start + len > UsedLen )
			len		= UsedLen - start;

		if(( Ptr = S_CStr( str )) != NULL )
			{
			for( Count = 0, Index = start; Index < start + len; Index++ )
				if( isupper( Ptr[Index] ))
					{
					Count++;
					Ptr[Index]	= tolower( Ptr[Index] );
					}
			}
		}

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return Count;
	}
/*============================================================================*/
ssize_t s_strupr_e( s_string_t * restrict str, ssize_t start, ssize_t end )
	{
	char	*Ptr;
	ssize_t	UsedLen;
	ssize_t	Index, Count	= -1;
	int		LockStatus		= 0;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	UsedLen	= S_StrLen( str );

	if( start < 0 && ( start += UsedLen ) < 0 )
		start	= 0;

	if( end >= UsedLen )
		end		= UsedLen;
	else if( end < 0 )
		end	   += UsedLen;

	if( end < start || start >= UsedLen )
		Count	=  0;
	else if(( Ptr = S_CStr( str )) != NULL )
		{
		for( Count = 0, Index = start; Index <= end; Index++ )
			if( isupper( Ptr[Index] ))
				{
				Count++;
				Ptr[Index]	= toupper( Ptr[Index] );
				}
		}

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return Count;
	}
/*============================================================================*/
ssize_t s_strupr_l( s_string_t * restrict str, ssize_t start, ssize_t len )
	{
	char	*Ptr;
	ssize_t	UsedLen;
	ssize_t	Index, Count;
	int		LockStatus	= 0;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	if( len <= 0 )
		return 0;

	if( str->Type >= 8 && ( LockStatus = S_StrLock( str )) < 0 )
		return -1;

	UsedLen	= S_StrLen( str );

	if( start < 0 && ( start += UsedLen ) < 0 )
		{
		len	   += start;
		start	= 0;
		}

	if( len <= 0 || UsedLen == 0 || start >= UsedLen )
		Count	= 0;
	else
		{
		if( start + len > UsedLen )
			len		= UsedLen - start;

		if(( Ptr = S_CStr( str )) != NULL )
			{
			for( Count = 0, Index = start; Index < start + len; Index++ )
				if( isupper( Ptr[Index] ))
					{
					Count++;
					Ptr[Index]	= toupper( Ptr[Index] );
					}
			}
		}

	if( LockStatus == 1 )
		S_StrUnlock( str );

	return Count;
	}
/*=========================================================================*//**
<pre><samp>
s_ltrim
+--------------------------------------------------------------------------------
|
|charset: x..z
|
|
|        +---+-----+---+                    +---+---+    st = start
|str:    | A | cs* | B |                =>  | A | B |    cs*= characters from charset
|        +---+-----+---+                    +---+---+
|            st                                 st
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
#if 0
/*=========================================================================*//**
s_ltrim Tested OK!!!
*//*==========================================================================*/
#endif
ssize_t s_ltrim_s( s_string_t * restrict str, ssize_t start, const s_string_t * restrict charset, ssize_t csstart )
	{
	char	*Ptr;
	ssize_t	Len, Index;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( str == charset )
		return -1;

	Len	= S_StrLen( str );

	if( Len == 0 || start >= Len )
		return 0;

	if( start < -Len )
		start	= 0;
	else if( start < 0 )
		start  += Len;

	if(( Ptr = S_CStr( str )) == NULL )
		return -1;

	if( charset == NULL )
		{
		for( Index = start; Index < Len && isspace( Ptr[Index] ); Index++ )
			{}
		}
	else
		{
		const char	*CSPtr;
		ssize_t		CSLen;

		if( !S_Validate( charset ))
			return -1;

		if(( CSLen = S_StrLen( charset )) <= 0 )
			return -1;

		if( csstart < -CSLen || csstart >= CSLen )
			return -1;

		if( csstart < 0 )
			csstart += CSLen;

		CSLen	   -= csstart;

		CSPtr		= S_ConstCStr( charset, csstart );

		for( Index = start; Index < Len; Index++ )
			{
			ssize_t	j;

			for( j = 0; j < CSLen && Ptr[Index] != CSPtr[j] ; j++ )
				{}
			if( j >= CSLen )
				break;
			}
		}

	if( Index == start )
		return 0;

	memmove( &Ptr[start], &Ptr[Index], Len - Index );

	Ptr[start+Len-Index]	= '\0';

	S_SetUsedLen( str, start+Len-Index );

	return Index - start;
	}
/*=========================================================================*//**
<pre><samp>
s_ltrim_c
+--------------------------------------------------------------------------------
|
|charset: x..z
|
|
|        +---+-----+---+                    +---+---+    st = start
|str:    | A | cs* | B |                =>  | A | B |    cs*= characters from charset
|        +---+-----+---+                    +---+---+
|            st                                 st
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
#if 0
/*============================================================================*/
#endif
ssize_t s_ltrim_c( s_string_t * restrict str, ssize_t start, const char * restrict charset )
	{
	char	*Ptr;
	ssize_t	Len, Index;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	Len	= S_StrLen( str );

	if( Len == 0 || start >= Len )
		return 0;

	if( start < -Len )
		start	= 0;
	else if( start < 0 )
		start  += Len;

	if(( Ptr = S_CStr( str )) == NULL )
		return -1;

	if( charset == NULL )
		{
		for( Index = start; Index < Len && isspace( Ptr[Index] ); Index++ )
			{}
		}
	else
		{
		ssize_t		CSLen;

		if(( CSLen = strlen( charset )) == 0 )
			return -1;

		for( Index = start; Index < Len; Index++ )
			{
			ssize_t	j;

			for( j = 0; j < CSLen && Ptr[Index] != charset[j] ; j++ )
				{}
			if( j >= CSLen )
				break;
			}
		}

	if( Index == start )
		return 0;

	memmove( &Ptr[start], &Ptr[Index], Len - Index );

	Ptr[start+Len-Index]	= '\0';

	S_SetUsedLen( str, start+Len-Index );

	return Index - start;
	}
/*=========================================================================*//**
<pre><samp>
s_rtrim
+--------------------------------------------------------------------------------
|
|charset: x..z
|
|
|        +---+-----+---+                    +---+---+    st = start
|str:    | A | cs* | B |                =>  | A | B |    cs*= characters from charset
|        +---+-----+---+                    +---+---+
|                  st                           st
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*=========================================================================*//**
s_rtrim Tested OK!!!
*//*==========================================================================*/
ssize_t s_rtrim_s( s_string_t * restrict str, ssize_t start, const s_string_t * restrict charset, ssize_t csstart )
	{
	char	*Ptr;
	ssize_t	Len, Index;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( str == charset )
		return -1;

	Len	= S_StrLen( str );

	if( Len == 0 || start < -Len )
		return 0;

	if( start >= Len )
		start	= Len - 1;
	else if( start < 0 )
		start  += Len;

	if(( Ptr = S_CStr( str )) == NULL )
		return -1;

	if( charset == NULL )
		{
		for( Index = Len - 1; Index >= start && isspace( Ptr[Index] ); Index-- )
			{}
		}
	else
		{
		const char	*CSPtr;
		ssize_t		CSLen;

		if( !S_Validate( charset ))
			return -1;

		if(( CSLen = S_StrLen( charset )) <= 0 )
			return -1;

		if( csstart < -CSLen || csstart >= CSLen )
			return -1;

		if( csstart < 0 )
			csstart += CSLen;

		CSLen	   -= csstart;

		CSPtr 		= S_ConstCStr( charset, csstart );

		for( Index = Len - 1; Index >= start; Index-- )
			{
			ssize_t	j;

			for( j = 0; j < CSLen && Ptr[Index] != CSPtr[j] ; j++ )
				{}
			if( j >= CSLen )
				break;
			}
		}

	if( Index == Len - 1 )
		return 0;

	Ptr[Index+1]	= '\0';

	S_SetUsedLen( str, Index + 1 );

	return Len - Index - 1;
	}
/*=========================================================================*//**
<pre><samp>
s_rtrim
+--------------------------------------------------------------------------------
|
|charset: x..z
|
|
|        +---+-----+---+                    +---+---+    st = start
|str:    | A | cs* | B |                =>  | A | B |    cs*= characters from charset
|        +---+-----+---+                    +---+---+
|                  st                           st
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*=========================================================================*//**
s_rtrim_c Tested OK!!!
*//*==========================================================================*/
ssize_t s_rtrim_c( s_string_t * restrict str, ssize_t start, const char * restrict charset )
	{
	char	*Ptr;
	ssize_t	Len, Index;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	Len	= S_StrLen( str );

	if( Len == 0 || start < -Len )
		return 0;

	if( start >= Len )
		start	= Len - 1;
	else if( start < 0 )
		start  += Len;

	if(( Ptr = S_CStr( str )) == NULL )
		return -1;

	if( charset == NULL )
		{
		for( Index = Len - 1; Index >= start && isspace( Ptr[Index] ); Index-- )
			{}
		}
	else
		{
		ssize_t		CSLen;

		if(( CSLen = strlen( charset )) <= 0 )
			return -1;

		for( Index = Len - 1; Index >= start; Index-- )
			{
			ssize_t	j;

			for( j = 0; j < CSLen && Ptr[Index] != charset[j] ; j++ )
				{}
			if( j >= CSLen )
				break;
			}
		}

	if( Index == Len - 1 )
		return 0;

	Ptr[Index+1]	= '\0';

	S_SetUsedLen( str, Index + 1 );

	return Len - Index - 1;
	}
/*=========================================================================*//**
<pre><samp>
s_alltrim_e
+--------------------------------------------------------------------------------
|
|charset:         x..z
|replacement:    '#'
|
|        +---+-----+---+-----+---+-----+---+        +---+---+-+---+---+    s  = start
|str:    | A | cs* | B | cs* | C | cs* | D |    =>  | A | B |#| C | D |    e  = end
|        +---+-----+---+-----+---+-----+---+        +---+---+-+---+---+    cs*= characters from charset
|            s                         e
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_alltrim_e( s_string_t * restrict str, ssize_t start, ssize_t end, const s_string_t * restrict charset, ssize_t csstart, int replacement )
	{
	char	*Ptr;
	ssize_t	Len, Index, IndexPut;
	int		PreviousWasSpace	= -1;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( str == charset )
		return -1;

	Len	= S_StrLen( str );

	if( start >= Len || end < -Len )
		return -1;

	if( start < 0 && ( start += Len ) < 0 )
		start	= 0;

	if( end < 0 )
		end    += Len;
	else if( end > Len )
		end		= Len;

	if( end < start )
		return -1;

	Ptr	= S_CStr( str );

	if( charset == NULL )
		{
		for( IndexPut = Index = start; Index <= end; )
			{
			if( isspace( Ptr[Index] ))
				{
				if( !PreviousWasSpace )
					{
					Ptr[IndexPut++]		= replacement != '\0' ? replacement : Ptr[Index];
					PreviousWasSpace	= 1;
					}
				Index++;
				}
			else
				{
				if( IndexPut != Index )
					Ptr[IndexPut]	= Ptr[Index];
				IndexPut++;
				Index++;
				PreviousWasSpace	= 0;
				}
			}
		}
	else
		{
		const char	*CSPtr;
		ssize_t		CSLen;

		if( !S_Validate( charset ))
			return -1;

		if(( CSLen = S_StrLen( charset )) <= 0 )
			return -1;

		if( csstart < -CSLen || csstart >= CSLen )
			return -1;

		if( csstart < 0 )
			csstart += CSLen;

		CSPtr	= S_ConstCStr( charset, 0 );

		for( IndexPut = Index = start; Index <= end; )
			{
			if( strchr( &CSPtr[csstart], Ptr[Index] ) != NULL )
				{
				if( !PreviousWasSpace )
					{
					Ptr[IndexPut++]		= replacement != '\0' ? replacement : Ptr[Index];
					PreviousWasSpace	= 1;
					}
				Index++;
				}
			else
				{
				if( IndexPut != Index )
					Ptr[IndexPut]	= Ptr[Index];
				IndexPut++;
				Index++;
				PreviousWasSpace	= 0;
				}
			}
		}

	if( IndexPut > 0 && PreviousWasSpace > 0 )
		IndexPut--;

	while( Index < Len )
		Ptr[IndexPut++]	= Ptr[Index++];

	if( IndexPut != Len )
		{
		Ptr[IndexPut]	= '\0';
		S_SetUsedLen( str, IndexPut );
		}

	return Len - IndexPut;
	}
/*=========================================================================*//**
<pre><samp>
s_alltrim
+--------------------------------------------------------------------------------
|
|charset:         x..z
|replacement:    '#'
|
|        +---+-----+---+-----+---+-----+---+        +---+---+-+---+---+    s  = start
|str:    | A | cs* | B | cs* | C | cs* | D |    =>  | A | B |#| C | D |    e  = end
|        +---+-----+---+-----+---+-----+---+        +---+---+-+---+---+    cs*= characters from charset
|            s                         e
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_alltrim_ec( s_string_t * restrict str, ssize_t start, ssize_t end, const char * restrict charset, int replacement )
	{
	char	*Ptr;
	ssize_t	Len, Index, IndexPut;
	int		PreviousWasSpace	= -1;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	Len	= S_StrLen( str );

	if( start >= Len || end < -Len )
		return -1;

	if( start < 0 && ( start += Len ) < 0 )
		start	= 0;

	if( end < 0 )
		end    += Len;
	else if( end > Len )
		end		= Len;

	if( end < start )
		return -1;

	Ptr	= S_CStr( str );

	if( charset == NULL )
		{
		for( IndexPut = Index = start; Index <= end; )
			{
			if( isspace( Ptr[Index] ))
				{
				if( !PreviousWasSpace )
					{
					Ptr[IndexPut++]		= replacement != '\0' ? replacement : Ptr[Index];
					PreviousWasSpace	= 1;
					}
				Index++;
				}
			else
				{
				if( IndexPut != Index )
					Ptr[IndexPut]	= Ptr[Index];
				IndexPut++;
				Index++;
				PreviousWasSpace	= 0;
				}
			}
		}
	else
		{
		if( strlen( charset ) == 0 )
			return -1;

		for( IndexPut = Index = start; Index <= end; )
			{
			if( strchr( charset, Ptr[Index] ) != NULL )
				{
				if( !PreviousWasSpace )
					{
					Ptr[IndexPut++]		= replacement != '\0' ? replacement : Ptr[Index];
					PreviousWasSpace	= 1;
					}
				Index++;
				}
			else
				{
				if( IndexPut != Index )
					Ptr[IndexPut]	= Ptr[Index];
				IndexPut++;
				Index++;
				PreviousWasSpace	= 0;
				}
			}
		}

	if( IndexPut > 0 && PreviousWasSpace > 0 )
		IndexPut--;

	while( Index < Len )
		Ptr[IndexPut++]	= Ptr[Index++];

	if( IndexPut != Len )
		{
		Ptr[IndexPut]	= '\0';
		S_SetUsedLen( str, IndexPut );
		}

	return Len - IndexPut;
	}
/*=========================================================================*//**
<pre><samp>
s_remove_e
+--------------------------------------------------------------------------------
|
|charset:    " *-,."
|
|        +----------------------------------+        +--------------------------+    s  = start
|str:    |+Some Text. More Text, *1234*XYZD*|    =>  |+SomeTextMoreText1234XYZD*|    e  = end
|        +---+--------------------------+---+        +---+----------------------+
|            s                          e                s
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_remove_e( s_string_t * restrict str, ssize_t start, ssize_t end, const s_string_t * restrict charset, ssize_t csstart )
	{
	char	*Ptr;
	ssize_t	Len, Index, IndexPut;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( str == charset )
		return -1;

	Len	= S_StrLen( str );

	if( start >= Len || end < -Len )
		return -1;

	if( start < 0 && ( start += Len ) < 0 )
		start	= 0;

	if( end < 0 )
		end    += Len;
	else if( end > Len )
		end		= Len;

	if( end < start )
		return -1;

	Ptr	= S_CStr( str );

	if( charset == NULL )
		{
		for( IndexPut = Index = start; Index <= end; )
			{
			if( isspace( Ptr[Index] ))
				Index++;
			else
				{
				if( IndexPut != Index )
					Ptr[IndexPut]	= Ptr[Index];
				IndexPut++;
				Index++;
				}
			}
		}
	else
		{
		const char	*CSPtr;
		ssize_t		CSLen;

		if( !S_Validate( charset ))
			return -1;

		if(( CSLen = S_StrLen( charset )) <= 0 )
			return -1;

		if( csstart < -CSLen || csstart >= CSLen )
			return -1;

		if( csstart < 0 )
			csstart += CSLen;

		CSPtr	= S_ConstCStr( charset, 0 );

		for( IndexPut = Index = start; Index <= end; )
			{
			if( strchr( &CSPtr[csstart], Ptr[Index] ) != NULL )
				Index++;
			else
				{
				if( IndexPut != Index )
					Ptr[IndexPut]	= Ptr[Index];
				IndexPut++;
				Index++;
				}
			}
		}

	while( Index < Len )
		Ptr[IndexPut++]	= Ptr[Index++];

	if( IndexPut != Len )
		{
		Ptr[IndexPut]	= '\0';
		S_SetUsedLen( str, IndexPut );
		}

	return Len - IndexPut;
	}
/*=========================================================================*//**
<pre><samp>
s_remove_ec
+--------------------------------------------------------------------------------
|
|charset:    " *-,."
|
|        +----------------------------------+        +--------------------------+    s  = start
|str:    |+Some Text. More Text, *1234*XYZD*|    =>  |+SomeTextMoreText1234XYZD*|    e  = end
|        +---+--------------------------+---+        +---+----------------------+
|            s                          e                s
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
ssize_t s_remove_ec( s_string_t * restrict str, ssize_t start, ssize_t end, const char * restrict charset )
	{
	char	*Ptr;
	ssize_t	Len, Index, IndexPut;

	if( str == NULL || !S_ValidateForWrite( str ))
		return -1;

	Len	= S_StrLen( str );

	if( start >= Len || end < -Len )
		return -1;

	if( start < 0 && ( start += Len ) < 0 )
		start	= 0;

	if( end < 0 )
		end    += Len;
	else if( end > Len )
		end		= Len;

	if( end < start )
		return -1;

	Ptr	= S_CStr( str );

	if( charset == NULL )
		{
		for( IndexPut = Index = start; Index <= end; )
			{
			if( isspace( Ptr[Index] ))
				Index++;
			else
				{
				if( IndexPut != Index )
					Ptr[IndexPut]	= Ptr[Index];
				IndexPut++;
				Index++;
				}
			}
		}
	else
		{
		if( strlen( charset ) == 0 )
			return -1;

		for( IndexPut = Index = start; Index <= end; )
			{
			if( strchr( charset, Ptr[Index] ) != NULL )
				Index++;
			else
				{
				if( IndexPut != Index )
					Ptr[IndexPut]	= Ptr[Index];
				IndexPut++;
				Index++;
				}
			}
		}

	while( Index < Len )
		Ptr[IndexPut++]	= Ptr[Index++];

	if( IndexPut != Len )
		{
		Ptr[IndexPut]	= '\0';
		S_SetUsedLen( str, IndexPut );
		}

	return Len - IndexPut;
	}
/*=========================================================================*//**
<pre><samp>
s_insert_l
+--------------------------------------------------------------------------------
|            ss                       ss                   ss = srcstart
|        +---+-------+---+        +---+-------+---+        se = srcend
|src:    | A |   B   | C |        | A |   B   | C |
|        +---+-------+---+        +---+-------+---+
|            +--len--+                +--len--+
|                            =>
|                                     +--len--+
|        +---+---+                +---+-------+---+        ds = dststart
|dst:    | D | E |                | D |   B   | E |
|        +---+---+                +---+-------+---+
|            ds                       ds
|
+--------------------------------------------------------------------------------
</pre>
*//*==========================================================================*/
/*============================================================================*/
/*TODO*/
ssize_t s_insert_l( s_string_t * restrict dst, ssize_t dststart, const s_string_t * restrict src, ssize_t srcstart, ssize_t len, int filler )
	{
	ssize_t	SrcLen, DstLen, DstMaxLen;
	ssize_t	Offset;
	char	*DstPtr;

	if( dst == NULL || !S_ValidateForWrite( dst ) || src == NULL || !S_Validate( src ))
		return -1;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( dst == src )
		return -1;

	if( len <= 0 )
		return 0;

	if( dststart >= ( DstMaxLen = S_StrMaxLen( dst )))
		return 0;

	if( srcstart >= ( SrcLen = S_StrLen( src )))
		return 0;

	if( dststart + len > DstMaxLen )
		len			= DstMaxLen - dststart;

	if( srcstart + len > SrcLen )
		len			= SrcLen - srcstart;

	DstLen			= S_StrLen( dst );

	Offset	= ssmin( dststart + DstLen, srcstart + SrcLen );
	if( Offset < 0 )
		len		   += Offset;

	if( dststart < -DstLen )
		dststart	= Offset -( dststart + DstLen );
	else if( dststart < 0 )
		dststart   += DstLen;

	if( srcstart < -SrcLen )
		{
		dststart   += -( srcstart + SrcLen );
		srcstart	= 0;
		}
	else if( srcstart < 0 )
		srcstart   += SrcLen;

	if( srcstart >= SrcLen || ( dststart > DstLen && filler == 0 ))
		return 0;

	len				= ssmin( len, SrcLen - srcstart );
	DstPtr			= S_CStr( dst );

	if( dststart > DstLen )
		{
		if( filler == 0 )
			return -1;
		else
			memset( DstPtr, filler, dststart - DstLen );
		}

	memcpy( DstPtr + dststart, S_ConstCStr( src, srcstart ), len );

	if( dststart + len > DstLen )
		{
		*DstPtr	= '\0';
		S_SetUsedLen( dst, dststart + len );
		}

	return len;
	}
/*============================================================================*/
int s_sprintf( s_string_t * restrict dst, ssize_t dststart, int filler, const s_string_t * restrict fmt, ssize_t fmtstart, ... )
	{
	va_list		v;
	int			n;
	char		*DstPtr;
	const char	*FmtPtr;
	ssize_t		AllocLen, UsedLen, FmtLen;

	if( dst == NULL || !S_ValidateForWrite( dst ) || fmt == NULL || !S_Validate( fmt ))
		return -1;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( dst == fmt )
		return -1;

	if(( AllocLen = S_StrAllocLen( dst )) <= 0 )
		return -1;

	UsedLen	= S_StrLen( dst );

	if( dststart < -UsedLen - 1 || dststart >= AllocLen || ( dststart > UsedLen && filler == 0 ))
		return -1;

	if( dststart < 0 )
		dststart   += UsedLen + 1;

	FmtLen	= S_StrLen( fmt );

	if( fmtstart < -FmtLen || fmtstart >= FmtLen )
		return -1;

	if( fmtstart < 0 )
		fmtstart   += FmtLen;

	if(( DstPtr = S_CStr( dst )) == NULL )
		return -1;

	FmtPtr = S_ConstCStr( fmt, fmtstart );

	va_start( v, fmtstart );

	n	= vsnprintf( DstPtr, AllocLen - dststart + 1, FmtPtr, v );

	va_end( v );

	if( n >= 0 )
		{
		if( dststart > UsedLen )
			memset( &DstPtr[UsedLen], filler, dststart - UsedLen );

		UsedLen	= ssmin( dststart + n, AllocLen );
		S_SetUsedLen( dst, UsedLen );
		}

	return n;
	}
/*============================================================================*/
int s_snprintf( s_string_t * restrict dst, ssize_t dststart, int filler, ssize_t maxlen, const s_string_t * restrict fmt, ssize_t fmtstart, ... )
	{
	va_list		v;
	int			n;
	char		*DstPtr;
	const char	*FmtPtr;
	ssize_t		AllocLen, UsedLen, FmtLen;

	if( dst == NULL || !S_ValidateForWrite( dst ) || fmt == NULL || !S_Validate( fmt ))
		return -1;

	if( maxlen == 0 )
		return 0;

	/* 'restrict' is not enough, damn compiler just emits a warning... */
	if( dst == fmt )
		return -1;

	UsedLen	= S_StrLen( dst );

	if( dststart < -UsedLen - 1 || ( dststart > UsedLen && filler == 0 ))
		return -1;

	if( dststart < 0 )
		dststart   += UsedLen + 1;

	FmtLen	= S_StrLen( fmt );

	if( fmtstart < -FmtLen || fmtstart >= FmtLen )
		return -1;

	if( fmtstart < 0 )
		fmtstart   += FmtLen;

	AllocLen	= S_StrAllocLen( dst );

	if( maxlen < 0 )
		{
		if( AllocLen + maxlen < dststart )
			return -1;
		maxlen += AllocLen - dststart + 1;
		}

	if( dst->Type == 4 && dststart + maxlen > AllocLen )
		{
		if( S_Realloc( dst, dststart + maxlen, 1 ) == NULL )
			return -1;
		AllocLen	= S_StrAllocLen( dst );
		}

	if( dststart + maxlen > AllocLen )
		return -1;

	if(( DstPtr = S_CStr( dst )) == NULL )
		return -1;

	FmtPtr = S_ConstCStr( fmt, fmtstart );

	va_start( v, fmtstart );

	n	= vsnprintf( DstPtr, maxlen, FmtPtr, v );

	va_end( v );

	if( n >= 0 )
		{
		if( dststart > UsedLen )
			memset( &DstPtr[UsedLen], filler, dststart - UsedLen );

		UsedLen	= ssmin( dststart + n, AllocLen );
		S_SetUsedLen( dst, UsedLen );
		}

	return n;
	}
/*============================================================================*/
int
#if			!defined DOXYGEN
__attribute__((format(printf, 4, 5)))
#endif	/*	!defined DOXYGEN */
s_sprintf_c( s_string_t * restrict dst, ssize_t dststart, int filler, const char * restrict fmt, ... )
	{
	va_list	v;
	int		n;
	char	*DstPtr;
	ssize_t	AllocLen, UsedLen;

	if( dst == NULL || !S_ValidateForWrite( dst ) || fmt == NULL )
		return -1;

	if(( AllocLen = S_StrAllocLen( dst )) <= 0 )
		return -1;

	UsedLen	= S_StrLen( dst );

	if( dststart < -UsedLen - 1 || dststart >= AllocLen || ( dststart > UsedLen && filler == '\0' ))
		return -1;

	if( dststart < 0 )
		dststart  += UsedLen + 1;

	if(( DstPtr = S_CStr( dst )) == NULL )
		return -1;

	va_start( v, fmt );

	n	= vsnprintf( DstPtr + dststart, AllocLen - dststart + 1, fmt, v );

	va_end( v );

	if( n >= 0 )
		{
		if( dststart > UsedLen )
			memset( &DstPtr[UsedLen], filler, dststart - UsedLen );

		UsedLen	= ssmin( dststart + n, AllocLen );
		S_SetUsedLen( dst, UsedLen );
		}

	return n;
	}
/*============================================================================*/
int
#if			!defined DOXYGEN
__attribute__((format(printf, 5, 6)))
#endif	/*	!defined DOXYGEN */
s_snprintf_c( s_string_t * restrict dst, ssize_t dststart, int filler, ssize_t maxlen, const char * restrict fmt, ... )
	{
	va_list	v;
	int		n;
	char	*DstPtr;
	ssize_t	AllocLen, UsedLen;

	if( dst == NULL || !S_ValidateForWrite( dst ) || fmt == NULL )
		return -1;

	if( maxlen == 0 )
		return 0;

	UsedLen	= S_StrLen( dst );

	if( dststart < -UsedLen - 1 || ( dststart > UsedLen && filler == '\0' ))
		return -1;

	if( dststart < 0 )
		dststart  += UsedLen + 1;

	AllocLen	= S_StrAllocLen( dst );

	if( maxlen < 0 )
		{
		if( AllocLen + maxlen < dststart )
			return -1;
		maxlen += AllocLen - dststart + 1;
		}

	if( dst->Type == 4 && dststart + maxlen > AllocLen )
		{
		if( S_Realloc( dst, dststart + maxlen, 1 ) == NULL )
			return -1;
		AllocLen	= S_StrAllocLen( dst );
		}

	if( dststart + maxlen > AllocLen )
		return -1;

	if(( DstPtr = S_CStr( dst )) == NULL )
		return -1;

	va_start( v, fmt );

	n	= vsnprintf( DstPtr + dststart, maxlen, fmt, v );

	va_end( v );

	if( n >= 0 )
		{
		if( dststart > UsedLen )
			memset( &DstPtr[UsedLen], filler, dststart - UsedLen );

		UsedLen	= ssmin( dststart + n, AllocLen );
		S_SetUsedLen( dst, UsedLen );
		}

	return n;
	}
/*============================================================================*/
int s_fgets( s_string_t * restrict dst, ssize_t dststart, int filler, ssize_t maxlen, FILE *stream )
	{
	ssize_t	AllocLen, UsedLen;
	char	*DstPtr;

	/* Some of the arguments are invalid... */
	if( dst == NULL || !S_ValidateForWrite( dst ) || stream == NULL )
		/* ...abort the operation. */
		return -1;

	/* You are requesting zero bytes... */
	if( maxlen == 0 )
		/* ...you already have it. */
		return 0;

	/* Get the current length of the string. */
	UsedLen	= S_StrLen( dst );

	/* Either we are trying to put data before the beginning of the string or
	   leaving a gap between its current end and the beginning of the new data
	   without a filler to bridge the gap. */
	if( dststart < -UsedLen - 1 || ( dststart > UsedLen && filler == '\0' ))
		return -1;

	/* The start is negative... */
	if( dststart < 0 )
		/* ...let's normalize it counting from one beyond the current end.
		   -1 will append the new data, -2 will start overwriting the last
		   character. */
		dststart  += UsedLen + 1;

	/* Get the current allocated length (maximum length that the string can hold now). */
	AllocLen	= S_StrAllocLen( dst );

	/* The requested maximum length is negative, that means we want to read
	   enough data to fill up to that many bytes minus one before the current
	   allocated length... */
	if( maxlen < 0 )
		{
		/* ...but that would make the end before the start... */
		if( AllocLen + maxlen < dststart )
			/* ...that is not possible. */
			return -1;
		/* Let's normalize 'maxlength' to reach the desired length. */
		maxlen += AllocLen - dststart + 1;
		}

	/* The s_string is dynamic and the desired length of data will not fit in it... */
	if( dst->Type == 4 && dststart + maxlen > AllocLen )
		{
		/* ...let's grow the s_string... */
		if( S_Realloc( dst, dststart + maxlen, 1 ) == NULL )
			/* ...but it didn't work. */
			return -1;
		/* Let's get the new allocated length. */
		AllocLen	= S_StrAllocLen( dst );
		}

	/* The desired length of data will not fit in the s_string...*/
	if( dststart + maxlen > AllocLen )
		/* ...we cannot read the data. */
		return -1;

	/* Get the pointer to the data area of the s_string... */
	if(( DstPtr = S_CStr( dst )) == NULL )
		/* ...but it failed (should not happen, but...). */
		return -1;

	/* Read the data...*/
	if( fgets( DstPtr + dststart, maxlen + 1, stream ) == NULL )
		/* ...but no data was read. */
		return 0;

	/* There is a gap between the previous end of the string and the new data... */
	if( dststart > UsedLen )
		/* ...let's bridge it with the character in 'filler'. */
		memset( &DstPtr[UsedLen], filler, dststart - UsedLen );

	/* Get the length of the result... */
	UsedLen	= strlen( DstPtr );

	/* ...and update it in the s_string. */
	S_SetUsedLen( dst, UsedLen );

	/* Return the number of bytes read. */
	return UsedLen - dststart;
	}
/*============================================================================*/
int s_vspscanf( const char * restrict str, ssize_t * restrict start, const char * restrict fmt, va_list ap );
/*============================================================================*/
int s_spscanf_c( const s_string_t * restrict str, ssize_t * restrict start, const char * restrict fmt, ... )
	{
	ssize_t		UsedLen;
	const char	*Ptr;
	va_list		v;
	int			n;

	if( str == NULL || !S_Validate( str ) || fmt == NULL )
		return -1;

	UsedLen	= S_StrLen( str );

	if( *start < -UsedLen || *start >= UsedLen )
		return -1;

	if( *start < 0 )
		*start  += UsedLen;

	if(( Ptr = S_ConstCStr( str, *start )) == NULL )
		return -1;

	va_start( v, fmt );

	n	= s_vspscanf( Ptr, start, fmt, v );

	va_end( v );

	return n;
	}
/*============================================================================*/
int s_ssscanf_c( const s_string_t * restrict str, ssize_t start, const char * restrict fmt, ... )
	{
	ssize_t		UsedLen;
	const char	*Ptr;
	va_list		v;
	int			n;

	if( str == NULL || !S_Validate( str ) || fmt == NULL )
		return -1;

	UsedLen	= S_StrLen( str );

	if( start < -UsedLen || start >= UsedLen )
		return -1;

	if( start < 0 )
		start  += UsedLen;

	if(( Ptr = S_ConstCStr( str, start )) == NULL )
		return -1;

	va_start( v, fmt );

	n	= s_vspscanf( Ptr, &start, fmt, v );

	va_end( v );

	return n;
	}
/*============================================================================*/
int c_sscanf_c( const char * restrict str, const char * restrict fmt, ... )
	{
	va_list		v;
	int			n;

	va_start( v, fmt );
	n	= s_vspscanf( str, NULL, fmt, v );
	va_end( v );

	return n;
	}
/*============================================================================*/
int s_vfscanf( FILE * restrict f, const char * restrict fmt, va_list ap );
/*============================================================================*/
int s_fscanf_c( FILE * restrict f, const char * restrict fmt, ... )
	{
	va_list		v;
	int			n;

	va_start( v, fmt );
	n	= s_vfscanf( f, fmt, v );
	va_end( v );

	return n;
	}
/*============================================================================*/
/*============================================================================*/
/*============================================================================*/
/*============================================================================*/
#if			!defined DOXYGEN
/*============================================================================*/
/*
Flags:
	b0 :
		0 -> R/O
		1 -> R/W
	b1:
		0 -> Compact
		1 -> Normal
	b2:
		0 -> Direct
		1 -> Indirect
*/
/*============================================================================*/
static int FindType( int flags, ssize_t len )
	{
	if( flags & FLAGS_IN_ROM )
		/* Type 0. */
		return 0;

	if( flags & FLAGS_DYNAMIC )
		return 4;

	if( len <= TINY_LIMIT )
		return 1 + (( flags & FLAGS_COUNTING ) ? 4 : 0 );

	if( len <= SMALL_LIMIT )
		return 2 + (( flags & FLAGS_COUNTING ) ? 4 : 0 );

	return 3 + (( flags & FLAGS_COUNTING ) ? 4 : 0 );
	}
/*============================================================================*/
ssize_t _s_calcsize( int flags, ssize_t len )
	{
	switch( FindType( flags, len ))
		{
		default:
			return 0;
		case  0:
			return sizeof( type0_t );
		case  1:
			return sizeof( type1_t ) + len + 1;
		case  2:
			return sizeof( type2_t ) + len + 1;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			return sizeof( type3_t ) + len + 1;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		case  4:
			return sizeof( type4_t );
		case  8:
			return sizeof( type8_t );
		case  5:
			return sizeof( type5_t ) + len + 1;
		case  6:
			return sizeof( type6_t ) + len + 1;
#if			__SIZEOF_POINTER__ > 2
		case  7:
			return sizeof( type7_t ) + len + 1;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		}
	}
/*============================================================================*/
void _s_string_init( s_string_t *str, int flags, ssize_t len, int area, const char *val, void *payload )
	{
	char	*Ptr;
	ssize_t	ValLen;
	int		Type;

	ValLen	= ssmin( len, val == NULL ? 0 : strlen( val ));

	Type	= FindType( flags, len );

	switch( Type )
		{
		default:
			return;
		case  0:
			str->Type0.Type			= Type;
			str->Type0.Area			= area;
			str->Type0.Magic		= MAGIC_NUMBER_T0;
			str->Type0.Payload		= (uint8_t*)val;
			return;
		case  1:
			str->Type1.Type			= Type;
			str->Type1.Area			= area;
			str->Type1.Magic		= MAGIC_NUMBER_T1_T2_T5_T6;
			str->Type1.MaxLength	= len;
			str->Type1.Length		= ValLen;
			str->Type1.Payload[0]	= '\0';
			Ptr						= (char*)str->Type1.Payload;
			break;
		case  2:
			str->Type2.Type			= Type;
			str->Type2.Area			= area;
			str->Type2.Magic		= MAGIC_NUMBER_T1_T2_T5_T6;
			str->Type2.MaxLength	= len;
			str->Type2.Length		= ValLen;
			str->Type2.Payload[0]	= '\0';
			Ptr						= (char*)str->Type2.Payload;
			break;
#if			__SIZEOF_POINTER__ > 2
		case  3:
			str->Type3.Type			= Type;
			str->Type3.Area			= area;
			str->Type3.Magic		= MAGIC_NUMBER_T3_T7;
			str->Type3.MaxLength	= len;
			str->Type3.Length		= ValLen;
			str->Type3.Payload[0]	= '\0';
			Ptr						= (char*)str->Type3.Payload;
			break;
#endif	/*	__SIZEOF_POINTER__ > 2 */
		case  4:
			str->Type4.Type			= Type;
			str->Type4.Area			= area;
			str->Type4.Magic		= MAGIC_NUMBER_T4;
			str->Type4.Payload		= payload;
			return;
#if 0
		case  5:
			str->Type5.Type			= Type;
			str->Type5.Area			= area;
			str->Type5.Magic		= MAGIC_NUMBER_T1_T2_T5_T6;
			str->Type5.RefCount		= 0;
			str->Type5.MaxLength	= len;
			str->Type5.Length		= ValLen;
			str->Type5.Payload[0]	= '\0';
			Ptr						= (char*)str->Type5.Payload;
			break;
		case  6:
			str->Type6.Type			= Type;
			str->Type6.Area			= area;
			str->Type6.Magic		= MAGIC_NUMBER_T1_T2_T5_T6;
			str->Type5.RefCount		= 0;
			str->Type6.MaxLength	= len;
			str->Type6.Length		= ValLen;
			str->Type6.Payload[0]	= '\0';
			Ptr						= (char*)str->Type6.Payload;
			break;
#if			__SIZEOF_POINTER__ > 2
		case  7:
			str->Type7.Type			= Type;
			str->Type7.Area			= area;
			str->Type7.Magic		= MAGIC_NUMBER_T3_T7;
			str->Type5.RefCount		= 0;
			str->Type7.MaxLength	= len;
			str->Type7.Length		= ValLen;
			str->Type7.Payload[0]	= '\0';
			Ptr						= (char*)str->Type7.Payload;
			break;
#endif	/*	__SIZEOF_POINTER__ > 2 */
#endif
		}

	if( val == NULL || ValLen == 0 )
		{
		Ptr[0]	= '\0';
		return;
		}

	memcpy( Ptr, val, ValLen );
	Ptr[ValLen]	= '\0';
	}
/*============================================================================*/
void _s_string_array_init( s_string_t * const str[], uint8_t *buffer, ssize_t count, int flags, ssize_t len, int area )
	{
	ssize_t			i;
	unsigned		Align	= len <= SMALL_LIMIT ? 1 : 3;
	const ssize_t	Size	= ( _s_calcsize( flags, len ) + Align ) & ~Align ;

	for( i = 0; i < count; i++ )
		{
		*(s_string_t**)( &str[i] )	= (s_string_t*)( buffer + i * Size );
		_s_string_init( str[i], flags, len, area, NULL, NULL );
		}
	}
/*============================================================================*/
/* Create a dummy variable in the section "s_string_init". This section holds
the initialization information for all the static s_strings. If we do not create
the dummy variable and no other static s_string exists, the section will not be
created. */

/* Here we must be careful so that no first byte in memory (LSByte for little-
endian machines, MSByte for big-endian ones) of the first and third values is
a valid 'case' of the switch inside the function '__s_string_global_init'. That's
why we put a zero for the LSByte of the first value. Unfortunately letter 'S'
(0x53) is one of such 'case' values and we cannot begin with it. 0x72 (letter 'r')
is not one of those cases, so we can keep it as the LSByte of the third value for
16-bit machines. */

#if			__SIZEOF_POINTER__ > 4
static const void __attribute__((section("s_string_init"),used)) *s_string_init_dummy[]	= { (void*)0x696E497274535300 };
#elif		__SIZEOF_POINTER__ > 2
static const void __attribute__((section("s_string_init"),used)) *s_string_init_dummy[]	= { (void*)0x74535300, (void*)0x696E4972 };
#else	/*	__SIZEOF_POINTER__ <= 2 */
static const void __attribute__((section("s_string_init"),used)) *s_string_init_dummy[]	= { (void*)5300, (void*)0x7453, (void*)0x4972, (void*)0x696E };
#endif	/*	__SIZEOF_POINTER__ > 4 */

/* This symbol will be created by the linker with the address to the start of
section "s_string_init". If the section doesn't exist, this symbol will not be
created, resulting in a linker error. */
extern const void *__start_s_string_init;

/* This symbol will be created by the linker with the address to the end of
section "s_string_init". If the section doesn't exist, this symbol will not be
created, resulting in a linker error. */
extern const void *__stop_s_string_init;
/*============================================================================*/
static void Type1Init( type1_t *Str, ssize_t Length, const char *Initial )
	{
	Str->Type		= 1;
	Str->Area		= 1;
	Str->Magic		= MAGIC_NUMBER_T1_T2_T5_T6;
	Str->MaxLength	= Length;

	if( Initial == NULL )
		{
		Str->Length	= 0;
		Str->Payload[0]	= '\0';
		}
	else
		{
		Str->Length	= Length = ssmin( Length, strlen( Initial ));
		memcpy( Str->Payload, Initial, Length );
		Str->Payload[Length]	= '\0';
		}
	}
/*============================================================================*/
static void Type2Init( type2_t *Str, ssize_t Length, const char *Initial )
	{
	Str->Type		= 2;
	Str->Area		= 1;
	Str->Magic		= MAGIC_NUMBER_T1_T2_T5_T6;
	Str->MaxLength	= Length;

	if( Initial == NULL )
		{
		Str->Length	= 0;
		Str->Payload[0]	= '\0';
		}
	else
		{
		Str->Length	= Length = ssmin( Length, strlen( Initial ));
		memcpy( Str->Payload, Initial, Length );
		Str->Payload[Length]	= '\0';
		}
	}
/*============================================================================*/
#if			__SIZEOF_POINTER__ > 2
static void Type3Init( type3_t *Str, ssize_t Length, const char *Initial )
	{
	Str->Type		= 3;
	Str->Area		= 1;
	Str->Magic		= MAGIC_NUMBER_T3_T7;
	Str->MaxLength	= Length;

	if( Initial == NULL )
		{
		Str->Length	= 0;
		Str->Payload[0]	= '\0';
		}
	else
		{
		Str->Length	= Length = ssmin( Length, strlen( Initial ));
		memcpy( Str->Payload, Initial, Length );
		Str->Payload[Length]	= '\0';
		}
	}
#endif	/*	__SIZEOF_POINTER__ > 2 */
/*============================================================================*/
static void Type4Init( type4_t *Str, header4_t *Initial )
	{
	Str->Type		= 4;
	Str->Area		= 1;
	Str->Counting	= 0;
	Str->Magic		= MAGIC_NUMBER_T4;
	Str->Payload	= Initial;
	}
/*============================================================================*/
static void Type8Init( type8_t *Str, header8_t *Initial )
	{
	Str->Type		= 8;
	Str->Area		= 1;
	Str->Magic		= MAGIC_NUMBER_T8;
	Str->Mutex		= PTHREAD_ERRORCHECK_MUTEX_INITIALIZER;
	Str->Payload	= Initial;
	}
/*============================================================================*/
static void Type10Init( type10_t *Str, ssize_t Length, const char *Initial )
	{
	Str->Type		= 10;
	Str->Area		= 1;
	Str->Magic		= MAGIC_NUMBER_T10_T11;
	Str->MaxLength	= Length;
	Str->Mutex		= PTHREAD_ERRORCHECK_MUTEX_INITIALIZER;
	if( Initial == NULL )
		{
		Str->Length		= Length = 0;
		Str->Payload[0]	= '\0';
		}
	else
		{
		Str->Length	= Length = ssmin( Length, strlen( Initial ));
		memcpy( Str->Payload, Initial, Length );
		Str->Payload[Length]	= '\0';
		}
	}
/*============================================================================*/
#if			__SIZEOF_POINTER__ > 2
static void Type11Init( type11_t *Str, ssize_t Length, const char *Initial )
	{
	Str->Type		= 11;
	Str->Area		= 1;
	Str->Magic		= MAGIC_NUMBER_T10_T11;
	Str->MaxLength	= Length;
	Str->Mutex		= PTHREAD_ERRORCHECK_MUTEX_INITIALIZER;
	if( Initial == NULL )
		{
		Str->Length		= Length = 0;
		Str->Payload[0]	= '\0';
		}
	else
		{
		Str->Length	= Length = ssmin( Length, strlen( Initial ));
		memcpy( Str->Payload, Initial, Length );
		Str->Payload[Length]	= '\0';
		}
	}
#endif	/*	__SIZEOF_POINTER__ > 2 */
/*============================================================================*/
int _s_string_field_init( s_string_t **Ptr, s_string_t *Str, ssize_t Size, const char *Initial )
	{
	if( Ptr == NULL || Str == NULL )
		return -1;

	*Ptr	= Str;

	if( Size > sizeof( type2_t ) + SMALL_LIMIT + 1 )
		Type3Init( &Str->Type3, Size - sizeof( type3_t ) - 1, Initial );
	else if( Size > sizeof( type1_t ) + TINY_LIMIT + 1 )
		Type2Init( &Str->Type2, Size - sizeof( type2_t ) - 1, Initial );
	else if( Size > sizeof( type1_t ) + 1 + 1 )
		Type1Init( &Str->Type1, Size - sizeof( type1_t ) - 1, Initial );
	else
		return -1;

	return 1;
	}
/*============================================================================*/
int _s_string_field_reinit( s_string_t **Ptr, s_string_t *Str, ssize_t Size )
	{
	ssize_t		Len, AllocLen, UsedLen;
	const char	*Payload;

	if( Ptr == NULL || Str == NULL || *Ptr == Str || !S_Validate( Str ))
		return -1;

	*Ptr	= Str;

	if( Size > sizeof( type2_t ) + SMALL_LIMIT + 1 )
		Len	= Size - sizeof( type3_t ) - 1;
	else if( Size > sizeof( type1_t ) + TINY_LIMIT + 1 )
		Len	= Size - sizeof( type2_t ) - 1;
	else if( Size > sizeof( type1_t ) + 1 + 1 )
		Len	= Size - sizeof( type1_t ) - 1;
	else
		return -1;

	AllocLen	= S_StrAllocLen( Str );

	if( AllocLen < Len || AllocLen > Len + __SIZEOF_SIZE_T__ - 1 )
		return -1;

	UsedLen		= S_StrLen( Str );
	Payload		= S_ConstCStr( Str, 0 );

	if( UsedLen > AllocLen || Payload[UsedLen-1] == '\0' || Payload[UsedLen] != '\0' )
		return -1;

	*Ptr		= Str;

	return 1;
	}
/*============================================================================*/
/* This function will be called before function 'main', to initialize all static
s_string objects. */

__attribute__((constructor)) void __s_string_global_init( void )
	{
	const void	**p, *Ptr1, *Ptr2;

	for( p = &__start_s_string_init; p < &__stop_s_string_init; p++ )
		{
#if			__SIZEOF_POINTER__ > 4
		uint64_t	Temp	= (uint64_t)*p;
		uint64_t	Length	= Temp >> 32;
#elif		__SIZEOF_POINTER__ > 2
		uint32_t	Temp	= (uint32_t)*p;
		uint32_t	Length	= (uint32_t)*++p;
#else	/*	__SIZEOF_POINTER__ <= 2 */
		uint16_t	Temp	= (uint16_t)*p;
		uint16_t	Length	= (uint16_t)*++p;
#endif	/*	__SIZEOF_POINTER__ > 4 */

		switch( Temp & 0xcf )
			{
			default:
				break;
			/*----------------------------------------------------------------*/
			/* Initialization of statically allocated normal s_strings.  */
			/*----------------------------------------------------------------*/
				if( 0 )
					{
			case 0x01:
					Ptr1	= *++p;
					Ptr2	= NULL;
					}
				else if( 0 )
					{
			case 0x41:
					Ptr1	= *++p;
					Ptr2	= *++p;
					}

				Length	= ssmin( Length, LARGE_LIMIT );

				if( Length <= TINY_LIMIT )
					Type1Init( (type1_t*)Ptr1, Length, Ptr2 );
				else if( Length <= SMALL_LIMIT )
					Type2Init( (type2_t*)Ptr1, Length, Ptr2 );
#if			__SIZEOF_POINTER__ > 2
				else
					Type3Init( (type3_t*)Ptr1, Length, Ptr2 );
#endif	/*	__SIZEOF_POINTER__ > 2 */
				break;
			/*----------------------------------------------------------------*/
			/* Initialization of statically allocated arrays of normal s_strings.  */
			/*----------------------------------------------------------------*/
			case 0x81:
				{
				int					i;
				uint8_t				*Buffer;
				s_string_t			**Array;
				ssize_t				Count;
				ssize_t				SizeOfElement;

				Buffer				= (uint8_t*)*++p;
				Array				= (s_string_t**)*++p;
				Count				= (ssize_t)*++p;

				Length				= ssmin( Length, LARGE_LIMIT );

				if( Length <= TINY_LIMIT )
					{
					SizeOfElement	= ( sizeof( type1_t ) + Length + 1 + 1 ) & ~1;

					for( i = 0; i < Count; i++ )
						{
						Array[i]	= (s_string_t*)( Buffer + i * SizeOfElement );
						Type1Init( &Array[i]->Type1, Length, NULL );
						}
					}
				else if( Length <= SMALL_LIMIT )
					{
					SizeOfElement	= ( sizeof( type1_t ) + Length + 1 + 1 ) & ~1;

					for( i = 0; i < Count; i++ )
						{
						Array[i]	= (s_string_t*)( Buffer + i * SizeOfElement );
						Type2Init( &Array[i]->Type2, Length, NULL );
						}
					}
#if			__SIZEOF_POINTER__ > 2
				else
					{
					SizeOfElement	= ( sizeof( type1_t ) + Length + 1 + 3 ) & ~3;

					for( i = 0; i < Count; i++ )
						{
						Array[i]	= (s_string_t*)( Buffer + i * SizeOfElement );
						Type3Init( &Array[i]->Type3, Length, NULL );
						}
					}
#endif	/*	__SIZEOF_POINTER__ > 2 */
				break;
				}
			/*----------------------------------------------------------------*/
			/* Initialization of statically allocated dynamic s_strings.  */
			/*----------------------------------------------------------------*/
			case 0x04:
				Type4Init( (type4_t*)*++p, NULL );
				break;
			case 0x44:
				Ptr1	= *++p;
				Ptr2	= *++p;
				Type4Init( (type4_t*)Ptr1, (header4_t*)Ptr2 );
				break;
			/*----------------------------------------------------------------*/
			/* Initialization of statically allocated arrays of dynamic s_strings.  */
			/*----------------------------------------------------------------*/
			case 0x84:
				{
				type4_t			**Arr;
				uint8_t			*Buffer;
				ssize_t			Count, i;

				Buffer			= (uint8_t*)*++p;
				Arr				= (type4_t**)*++p;
				Count			= (ssize_t)*++p;

				for( i = 0; i < Count; i++ )
					{
					Arr[i]		= (type4_t*)( Buffer + i * sizeof( type4_t ));
					Type4Init( Arr[i], NULL );
					}
				break;
				}
			/*----------------------------------------------------------------*/
			/* Initialization of statically allocated dynamic s_strings.  */
			/*----------------------------------------------------------------*/
			case 0x08:
				Type8Init( (type8_t*)*++p, NULL );
				break;
			case 0x48:
				Ptr1	= *++p;
				Ptr2	= *++p;
				Type8Init( (type8_t*)Ptr1, (header8_t*)Ptr2 );
				break;
			/*----------------------------------------------------------------*/
			/* Initialization of statically allocated arrays of dynamic s_strings.  */
			/*----------------------------------------------------------------*/
			case 0x88:
				{
				type8_t			**Arr;
				uint8_t			*Buffer;
				ssize_t			Count, i;

				Buffer			= (uint8_t*)*++p;
				Arr				= (type8_t**)*++p;
				Count			= (ssize_t)*++p;

				for( i = 0; i < Count; i++ )
					{
					Arr[i]		= (type8_t*)( Buffer + i * sizeof( type8_t ));
					Type8Init( Arr[i], NULL );
					}
				break;
				}
			/*----------------------------------------------------------------*/
			/* Initialization of statically allocated thread-safe s_strings.  */
			/*----------------------------------------------------------------*/
				if( 0 )
					{
			case 0x0a:
					Ptr1	= *++p;
					Ptr2	= NULL;
					}
				else if( 0 )
					{
			case 0x4a:
					Ptr1	= *++p;
					Ptr2	= *++p;
					}
				Length	= ssmin( Length, LARGE_LIMIT );

				if( Length <= SMALL_LIMIT )
					Type10Init( (type10_t*)Ptr1, Length, Ptr2 );
#if			__SIZEOF_POINTER__ > 2
				else
					Type11Init( (type11_t*)Ptr1, Length, Ptr2 );
#endif	/*	__SIZEOF_POINTER__ > 2 */
				break;
			/*----------------------------------------------------------------*/
			/* Initialization of statically allocated arrays of thread-safe s_strings.  */
			/*----------------------------------------------------------------*/
			case 0x8a:
				{
				ssize_t			Count, i, SizeOfElement;
				s_string_t		**Arr;
				uint8_t			*Buffer;

				Buffer			= (uint8_t*)*++p;
				Arr				= (s_string_t**)*++p;
				Count			= (ssize_t)*++p;

				Length			= ssmin( Length, LARGE_LIMIT );
				SizeOfElement	= ( sizeof( type10_t ) + Length + 1 + sizeof( pthread_mutex_t ) - 1 ) & ~( sizeof( pthread_mutex_t ) - 1 );

				if( Length <= SMALL_LIMIT )
					{
					for( i = 0; i < Count; i++ )
						{
						Arr[i]	= (s_string_t*)( Buffer + i * SizeOfElement );
						Type10Init( &Arr[i]->Type10, Length, NULL );
						}
					}
#if			__SIZEOF_POINTER__ > 2
				else
					{
					Arr			= (s_string_t**)*++p;
					Count		= (ssize_t)*++p;

					for( i = 0; i < Count; i++ )
						{
						Arr[i]	= (s_string_t*)Buffer + i * SizeOfElement;
						Type11Init( &Arr[i]->Type11, Length, NULL );
						}
					}
#endif	/*	__SIZEOF_POINTER__ > 2 */
				}
				break;
			}
		}
	}
/*============================================================================*/
#endif	/*	!defined DOXYGEN */
/*============================================================================*/
#include <stdio.h>
void PrintStructure( void )
	{
	printf( "\n\n\t\tOffs   Size\ns_string_t:\t%4u", sizeof( s_string_t ));
	printf( "\n  Type0:\t%4u %6u" , offsetof( s_string_t, Type0  ), sizeof(( (s_string_t*)0)->Type0  ));
	printf( "\n  Type1:\t%4u %6u" , offsetof( s_string_t, Type1  ), sizeof(( (s_string_t*)0)->Type1  ));
	printf( "\n  Type2:\t%4u %6u" , offsetof( s_string_t, Type2  ), sizeof(( (s_string_t*)0)->Type2  ));
	printf( "\n  Type3:\t%4u %6u" , offsetof( s_string_t, Type3  ), sizeof(( (s_string_t*)0)->Type3  ));
	printf( "\n  Type4:\t%4u %6u" , offsetof( s_string_t, Type4  ), sizeof(( (s_string_t*)0)->Type4  ));
	printf( "\n  Type8:\t%4u %6u" , offsetof( s_string_t, Type8  ), sizeof(( (s_string_t*)0)->Type8  ));
	printf( "\n  Type10:\t%4u %6u", offsetof( s_string_t, Type10 ), sizeof(( (s_string_t*)0)->Type10 ));
	printf( "\n  Type11:\t%4u %6u", offsetof( s_string_t, Type11 ), sizeof(( (s_string_t*)0)->Type11 ));

	printf( "\n\n\t\tOffs   Size\nheader4_t:\t%4u", sizeof( header4_t ));
	printf( "\n  Type1:\t%4u %6u" , offsetof( header4_t, Type1  ), sizeof(( (header4_t*)0)->Type1  ));
	printf( "\n  Type2:\t%4u %6u" , offsetof( header4_t, Type2  ), sizeof(( (header4_t*)0)->Type2  ));
	printf( "\n  Type3:\t%4u %6u" , offsetof( header4_t, Type3  ), sizeof(( (header4_t*)0)->Type3  ));
	printf( "\n  Type5:\t%4u %6u" , offsetof( header4_t, Type5  ), sizeof(( (header4_t*)0)->Type5  ));
	printf( "\n  Type6:\t%4u %6u" , offsetof( header4_t, Type6  ), sizeof(( (header4_t*)0)->Type6  ));
	printf( "\n  Type7:\t%4u %6u" , offsetof( header4_t, Type7  ), sizeof(( (header4_t*)0)->Type7  ));

	printf( "\n\n\t\tOffs   Size\nheader8_t:\t%4u", sizeof( header8_t ));
	printf( "\n  Type1:\t%4u %6u", offsetof( header8_t, Type1  ), sizeof(( (header8_t*)0)->Type1  ));
	printf( "\n  Type2:\t%4u %6u", offsetof( header8_t, Type2  ), sizeof(( (header8_t*)0)->Type2  ));
	printf( "\n  Type3:\t%4u %6u", offsetof( header8_t, Type3  ), sizeof(( (header8_t*)0)->Type3  ));

	printf( "\n\n\t\tOffs   Size\ntype0_t:" );
	printf( "\n  Header:\t   0 %6u", offsetof( type0_t, Payload ));
	printf( "\n  Payload:\t%4u %6u", offsetof( type0_t, Payload ), sizeof(( (type0_t*)0)->Payload ));
	printf( "\n  Length:\t%4u %6u" , offsetof( type0_t, Length  ), sizeof(( (type0_t*)0)->Length  ));
	printf( "\n\t\t%4u", sizeof( type0_t ));

	printf( "\n\n\t\tOffs   Size\ntype1_t:" );
	printf( "\n  Header:\t   0 %6u", offsetof( type1_t, MaxLength ));
	printf( "\n  MaxLen:\t%4u %6u", offsetof( type1_t, MaxLength ), sizeof(( (type1_t*)0)->MaxLength ));
	printf( "\n  Length:\t%4u %6u", offsetof( type1_t, Length ),    sizeof(( (type1_t*)0)->Length )   );
	printf( "\n  Payload:\t%4u      -", offsetof( type1_t, Payload  ));
	printf( "\n\t\t%4u", sizeof( type1_t ));

	printf( "\n\n\t\tOffs   Size\ntype2_t:" );
	printf( "\n  Header:\t   0 %6u", offsetof( type2_t, MaxLength ));
	printf( "\n  MaxLen:\t%4u %6u", offsetof( type2_t, MaxLength ), sizeof(( (type2_t*)0)->MaxLength ));
	printf( "\n  Length:\t%4u %6u", offsetof( type2_t, Length  )  , sizeof(( (type2_t*)0)->Length )   );
	printf( "\n  Payload:\t%4u      -", offsetof( type2_t, Payload  ));
	printf( "\n\t\t%4u", sizeof( type2_t ));

	printf( "\n\n\t\tOffs   Size\ntype3_t:" );
	printf( "\n  Header:\t   0 %6u", offsetof( type3_t, MaxLength ));
	printf( "\n  MaxLen:\t%4u %6u", offsetof( type3_t, MaxLength ), sizeof(( (type3_t*)0)->MaxLength ));
	printf( "\n  Length:\t%4u %6u", offsetof( type3_t, Length  )  , sizeof(( (type3_t*)0)->Length )   );
	printf( "\n  Payload:\t%4u      -", offsetof( type3_t, Payload  ));
	printf( "\n\t\t%4u", sizeof( type3_t ));

	printf( "\n\n\t\tOffs   Size\ntype4_t:" );
	printf( "\n  Header:\t   0 %6u", offsetof( type4_t, Payload ));
	printf( "\n  Payload:\t%4u %6u", offsetof( type4_t, Payload ), sizeof(( (type4_t*)0)->Payload ));
	printf( "\n\t\t%4u", sizeof( type4_t ));

	printf( "\n\n\t\tOffs   Size\ntype5_t:" );
	printf( "\n  Header:\t   0 %6u", offsetof( type5_t, MaxLength ));
	printf( "\n  MaxLen:\t%4u %6u"  , offsetof( type5_t, MaxLength ), sizeof(( (type5_t*)0)->MaxLength ));
	printf( "\n  Length:\t%4u %6u"  , offsetof( type5_t, Length  )  , sizeof(( (type5_t*)0)->Length )   );
	printf( "\n  RefCount:\t%4u %6u", offsetof( type5_t, RefCount ) , sizeof(( (type5_t*)0)->RefCount ) );
	printf( "\n  Payload:\t%4u      -", offsetof( type5_t, Payload  ));
	printf( "\n\t\t%4u", sizeof( type5_t ));

	printf( "\n\n\t\tOffs   Size\ntype6_t:" );
	printf( "\n  Header:\t   0 %6u", offsetof( type6_t, MaxLength ));
	printf( "\n  MaxLen:\t%4u %6u"  , offsetof( type6_t, MaxLength ), sizeof(( (type6_t*)0)->MaxLength ));
	printf( "\n  RefCount:\t%4u %6u", offsetof( type6_t, RefCount ) , sizeof(( (type6_t*)0)->RefCount ) );
	printf( "\n  Length:\t%4u %6u"  , offsetof( type6_t, Length  )  , sizeof(( (type6_t*)0)->Length )   );
	printf( "\n  Payload:\t%4u      -", offsetof( type6_t, Payload  ));
	printf( "\n\t\t%4u", sizeof( type6_t ));

	printf( "\n\n\t\tOffs   Size\ntype7_t:" );
	printf( "\n  Header:\t   0 %6u", offsetof( type7_t, RefCount ));
	printf( "\n  RefCount:\t%4u %6u", offsetof( type7_t, RefCount ) , sizeof(( (type7_t*)0)->RefCount ) );
	printf( "\n  MaxLen:\t%4u %6u"  , offsetof( type7_t, MaxLength ), sizeof(( (type7_t*)0)->MaxLength ));
	printf( "\n  Length:\t%4u %6u"  , offsetof( type7_t, Length  )  , sizeof(( (type7_t*)0)->Length )   );
	printf( "\n  Payload:\t%4u      -", offsetof( type7_t, Payload  ));
	printf( "\n\t\t%4u", sizeof( type7_t ));

	printf( "\n\n\t\tOffs   Size\ntype8_t:" );
	printf( "\n  Header:\t   0 %6u", offsetof( type8_t, Payload ));
	printf( "\n  Payload:\t%4u %6u", offsetof( type8_t, Payload ), sizeof(( (type8_t*)0)->Payload ));
	printf( "\n  Mutex:\t%4u %6u"  , offsetof( type8_t, Mutex  ) , sizeof(( (type8_t*)0)->Mutex )  );
	printf( "\n\t\t%4u", sizeof( type8_t ));

	printf( "\n\n\t\tOffs   Size\ntype10_t:" );
	printf( "\n  Header:\t   0 %6u", offsetof( type10_t, MaxLength ));
	printf( "\n  MaxLen:\t%4u %6u", offsetof( type10_t, MaxLength ), sizeof(( (type10_t*)0)->MaxLength ));
	printf( "\n  Length:\t%4u %6u", offsetof( type10_t, Length  )  , sizeof(( (type10_t*)0)->Length )   );
	printf( "\n  Mutex:\t%4u %6u" , offsetof( type10_t, Mutex )    , sizeof(( (type10_t*)0)->Mutex )    );
	printf( "\n  Payload:\t%4u      -", offsetof( type10_t, Payload  ));
	printf( "\n\t\t%4u", sizeof( type10_t ));

	printf( "\n\n\t\tOffs   Size\ntype11_t:" );
	printf( "\n  Header:\t   0 %6u", offsetof( type11_t, MaxLength ));
	printf( "\n  MaxLen:\t%4u %6u", offsetof( type11_t, MaxLength ), sizeof(( (type11_t*)0)->MaxLength ));
	printf( "\n  Mutex:\t%4u %6u" , offsetof( type11_t, Mutex )    , sizeof(( (type11_t*)0)->Mutex )    );
	printf( "\n  Length:\t%4u %6u", offsetof( type11_t, Length  )  , sizeof(( (type11_t*)0)->Length )   );
	printf( "\n  Payload:\t%4u      -", offsetof( type11_t, Payload  ));
	printf( "\n\t\t%4u", sizeof( type11_t ));

	printf( "\n\n" );
	}
/*============================================================================*/
