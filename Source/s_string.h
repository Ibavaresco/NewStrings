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
#if			!defined __S_STRING_H__
#define __S_STRING_H__
/*============================================================================*/
#include <sys/types.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
/*=========================================================================*//**
\brief			The maximum length a tiny s_string can have.
*//*==========================================================================*/
#define	TINY_LIMIT		((1u<<8)-1)

/*=========================================================================*//**
\brief			The maximum length a small s_string can have.
*//*==========================================================================*/
#if			__SIZEOF_POINTER__ > 2
#define	SMALL_LIMIT		((1uL<<16)-1)
#else	/*	__SIZEOF_POINTER__ > 2 */
#define	SMALL_LIMIT		((1u<<15)-1)
#endif	/*	__SIZEOF_POINTER__ > 2 */

/*=========================================================================*//**
\brief			The maximum length a large s_string can have.
*//*==========================================================================*/
#if			__SIZEOF_POINTER__ > 4
#define	LARGE_LIMIT		((1uLL<<32)-1)
#elif		__SIZEOF_POINTER__ > 2
#define	LARGE_LIMIT		((1uL<<31)-1)
#else	/*	__SIZEOF_POINTER__ > 2 */
#define	LARGE_LIMIT		((1u<<15)-1)
#endif	/*	__SIZEOF_POINTER__ > 4 */
/*=========================================================================*//**
\brief			A data type to represent the s_string objects. It is an opaque
				data type, so the user's code cannot access its internals
				directly, only through the functions of the library.
*//*==========================================================================*/
typedef struct s_string s_string_t;
/*=========================================================================*//**
\brief			Creates on the stack an automatic local variable of type s_string
				capable of holding up to \a <b>'maxsize'</b> characters. Can only be used
				inside a function. The resulting s_string starts empty.

\param	name	Name of the variable.

\param	maxsize Maximum number of characters that the object will be able to
				hold.
*//*==========================================================================*/
#if			defined DOXYGEN
#define auto_s_string( name, maxsize )
#else	/*	defined DOXYGEN */
#define auto_s_string( name, maxsize )													\
			const uint8_t _##name##_buffer[_s_calcsize(0,maxsize)];						\
			s_string_t * const name = (s_string_t*)_##name##_buffer;					\
			_s_string_init(name,3,maxsize,3,NULL,NULL)
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates on the stack an automatic local variable of type s_string
				capable of holding up to \a <b>'maxsize'</b> characters, with
				initial value \a <b>'val'</b>. Can only be used inside a function.

\param	name	Name of the variable.

\param	maxsize	Maximum number of characters that the variable will be able to
				store.

\param	val		A C-string (null-terminated array of characters) that will be
				the initial value of the variable.
*//*==========================================================================*/
#if			defined DOXYGEN
#define auto_s_string_c( name, maxsize, val )
#else	/*	defined DOXYGEN */
#define auto_s_string_c( name, maxsize, val )											\
			const uint8_t _##name##_buffer[_s_calcsize(0,ssmax(maxsize,strlen(val)))];	\
			s_string_t * const name = (s_string_t*)_##name##_buffer;					\
			_s_string_init(name,3,ssmax(maxsize,strlen(val)),3,val,NULL);
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates on the stack an automatic local array of s_string objects,
				capable of storing up to \a <b>'count'</b> such objects, each with a
				capacity for up to \a <b>'maxsize'</b> characters. It can only be used
				within a function. The resulting s_string objects start empty.

\param	name	Name of the variable.

\param	count	Number of elements of the array.

\param	maxsize Maximum number of characters that each element of the array will
				be able to hold.
*//*==========================================================================*/
#if			defined DOXYGEN
#define auto_s_string_array( name, count, maxsize )
#else	/*	defined DOXYGEN */
#define auto_s_string_array( name, count, maxsize )										\
			const uint8_t _##name##_buffer[(count)*((_s_calcsize(0,maxsize)+(maxsize<=SMALL_LIMIT?1:3))&~(maxsize<=SMALL_LIMIT?1:3))];				\
			s_string_t * const name[(count)];											\
			_s_string_array_init(name,(uint8_t*)_##name##_buffer,count,3,maxsize,3,NULL)
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a constant global variable of type s_string capable of
				holding up to \a <b>'maxsize'</b> characters. \a <b>'maxsize'
				</b> can be at most 4294967295 characters on 64-bit systems,
				2147483648 characters on 32-bit systems and 32767 characters on
				16-bit systems, initialized with \a <b>'val'</b>. Cannot be used
				inside a function.

\param	name	Name of the variable.

\param	val		A C-string that will be the value of the variable.
*//*==========================================================================*/
#if			defined DOXYGEN
#define global_const_s_string_c( name, val )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define global_const_s_string_c( name, val )																							\
			static const uint8_t __attribute__((section(".Text"))) _##name##_buffer_b[] = val;											\
			static const size_t __attribute__((section(".Text"))) _##name##_buffer_a[] =												\
				{																														\
				(( sizeof _##name##_buffer_b - 1 ) << 32 ) | 0xbaac5a40,																\
				(size_t)_##name##_buffer_b																								\
				};																														\
			const s_string_t * const __attribute__((section(".Text"))) name = (s_string_t*)_##name##_buffer_a;
#elif		__SIZEOF_POINTER__ > 2
#define global_const_s_string_c( name, val )																							\
			static const uint8_t __attribute__((section(".Text"))) _##name##_buffer_b[] = val;											\
			static const size_t __attribute__((section(".Text"))) _##name##_buffer_a[] =												\
				{																														\
				0xbaac5a40,																												\
				sizeof _##name##_buffer_b - 1,																							\
				(size_t)_##name##_buffer_b																								\
				};																														\
			const s_string_t * const __attribute__((section(".Text"))) name = (s_string_t*)_##name##_buffer_a;
#else	/*	__SIZEOF_POINTER__ > 2 */
#define global_const_s_string_c( name, val )																							\
			static const uint8_t __attribute__((section(".Text"))) _##name##_buffer_b[] = val;											\
			static const size_t __attribute__((section(".Text"))) _##name##_buffer_a[] =												\
				{																														\
				0x5a40,																													\
				sizeof _##name##_buffer_b - 1,																							\
				(size_t)_##name##_buffer_b																								\
				};																														\
			const s_string_t * const __attribute__((section(".Text"))) name = (s_string_t*)_##name##_buffer_a;
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a static local or file scope variable of type s_string
				capable of holding up to \a <b>'maxsize'</b> characters. \a <b>
				'maxsize'</b> can be at most 4294967295 characters on 64-bit
				systems, 2147483648 characters on 32-bit systems and 32767
				characters on 16-bit systems, initialized with \a <b>'val'</b>.

\param	name	Name of the variable.

\param	val		A C-string that will be the value of the variable.
*//*==========================================================================*/
#if			defined DOXYGEN
#define static_const_s_string_c( name, val )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define static_const_s_string_c( name, val )																							\
			static const uint8_t	_##name##_buffer_b[] = val;																			\
			static const size_t		_##name##_buffer_a[] =																				\
				{																														\
				(( sizeof _##name##_buffer_b - 1 ) << 32 ) | 0xbaac5a40,																\
				(size_t)_##name##_buffer_b																								\
				};																														\
			static const s_string_t * const __attribute__((section(".Text"))) name = (s_string_t*)_##name##_buffer_a;
#elif		__SIZEOF_POINTER__ > 2
#define static_const_s_string_c( name, val )																							\
			static const uint8_t __attribute__((section(".Text"))) _##name##_buffer_b[] = val;											\
			static const size_t __attribute__((section(".Text"))) _##name##_buffer_a[] =												\
				{																														\
				0xbaac5a40,																												\
				sizeof _##name##_buffer_b - 1,																							\
				(size_t)_##name##_buffer_b																								\
				};																														\
			static const s_string_t * const __attribute__((section(".Text"))) name = (s_string_t*)_##name##_buffer_a;
#else	/*	__SIZEOF_POINTER__ > 2 */
#define static_const_s_string_c( name, val )																							\
			static const uint8_t __attribute__((section(".Text"))) _##name##_buffer_b[] = val;											\
			static const size_t __attribute__((section(".Text"))) _##name##_buffer_a[] =												\
				{																														\
				0x5a40,																													\
				sizeof _##name##_buffer_b - 1,																							\
				(size_t)_##name##_buffer_b																								\
				};																														\
			static const s_string_t * const __attribute__((section(".Text"))) name = (s_string_t*)_##name##_buffer_a;
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a static local or file scope variable of type s_string
				capable of holding up to \a <b>'maxsize'</b> characters. \a <b>
				'maxsize'</b> can be at most 255 characters. The resulting string
				starts empty.

\param	name	Name of the variable.

\param	maxsize	Maximum number of characters that the object will be able to
				store. If it is more that 255 it will be truncated to 255.
*//*==========================================================================*/
#if			defined DOXYGEN
#define static_s_string_tiny( name, maxsize )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define static_s_string_tiny( name, maxsize )										\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1];		\
			static s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;					\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>TINY_LIMIT?TINY_LIMIT:maxsize) << 32 ) | 0xbaac5811 ),																	\
				(void*)_##name##_buffer																									\
				};
#elif		__SIZEOF_POINTER__ > 2
#define static_s_string_tiny( name, maxsize )										\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1];		\
			static s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;					\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5811,																											\
				(void*)(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize),																						\
				(void*)_##name##_buffer																									\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define static_s_string_tiny( name, maxsize )										\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[1+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1];		\
			static s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;					\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0x11,																											\
				(void*)(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize),																						\
				(void*)_##name##_buffer																									\
				};
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a static local or file scope variable of type s_string
				capable of holding up to \a <b>'maxsize'</b> characters. \a <b>
				'maxsize'</b> can be at most 255 characters. The resulting string
				is initialized with constant \a <b>'val'</b>.

\param	name	Name of the variable.

\param	maxsize	The maximum number of characters that the object will be able to
				store.

\param	val		A C-string (null-terminated array of characters) that will be
				the initial value of the s_string.
*//*==========================================================================*/
#if			defined DOXYGEN
#define static_s_string_tiny_c( name, maxsize, val )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define static_s_string_tiny_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1];		\
			static s_string_t * const volatile  __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer; 				\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>TINY_LIMIT?TINY_LIMIT:maxsize) << 32 ) | 0xbaac5851 ),																	\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#elif		__SIZEOF_POINTER__ > 2
#define static_s_string_tiny_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1];		\
			static s_string_t * const volatile  __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer; 				\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5851,																											\
				(void*)(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize),																						\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define static_s_string_tiny_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[1+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1];		\
			static s_string_t * const volatile  __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer; 				\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0x5851,																											\
				(void*)(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize),																						\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a static local or file scope array of s_string objects
				capable of holding up to \a <b>'count'</b> elements of up to \a <b>'maxsize'</b>
				characters. \a <b>'maxsize'</b> can be at most 255 characters. The resulting
				strings start empty.

\param	name	Name of the variable.

\param	count	Number of elements of the array.

\param	maxsize	Maximum number of characters that each element of the array
				will be able to store.
*//*==========================================================================*/
#if			defined DOXYGEN
#define static_s_string_tiny_array( name, count, maxsize )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define static_s_string_tiny_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((2+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1+1)&~1)];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name[(count)];										\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>TINY_LIMIT?TINY_LIMIT:maxsize) << 32 ) | 0xbaac5891 ),																	\
				(void*)_##name##_buffer,																								\
				(s_string_t*)name,																										\
				(void*)(count)																											\
				};
#elif		__SIZEOF_POINTER__ > 2
#define static_s_string_tiny_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((2+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1+1)&~1)];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name[(count)];										\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5891,																											\
				(void*)(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize),																						\
				(void*)_##name##_buffer,																								\
				(s_string_t*)name,																										\
				(void*)(count)																											\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define static_s_string_tiny_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((2+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1+1)&~1)];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name[(count)];										\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0x5891,																											\
				(void*)(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize),																						\
				(void*)_##name##_buffer,																								\
				(s_string_t*)name,																										\
				(void*)(count)																											\
				};
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a static local or file scope s_string variable capable
				of holding up to \a <b>'maxsize'</b> characters. \a <b>'maxsize'</b> can be at
				most 65535 characters. The resulting string starts empty.

\param	name	Name of the variable.

\param	maxsize	The maximum number of characters that the object will be able to
				store.
*//*==========================================================================*/
#if			defined DOXYGEN
#define static_s_string_small( name, maxsize )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define static_s_string_small( name, maxsize )																							\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;					\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize) << 32 ) | 0xbaac5812 ),																\
				(void*)_##name##_buffer																									\
				};
#elif		__SIZEOF_POINTER__ > 2
#define static_s_string_small( name, maxsize )																							\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;					\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5812,																											\
				(void*)(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize),																					\
				(void*)_##name##_buffer																									\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define static_s_string_small( name, maxsize )																							\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[1+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;					\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0x5812,																											\
				(void*)(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize),																					\
				(void*)_##name##_buffer																									\
				};
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a static local or file scope s_string variable capable
				of holding up to \a <b>'maxsize'</b> characters. \a <b>'maxsize'</b> can be at
				most 65535 characters. The resulting string is initialized with
				constant \a <b>'val'</b>.

\param	name	Name of the variable.

\param	maxsize	The maximum number of characters that the object will be able to
				store.

\param	val		A C-string (null-terminated array of characters) that will be
				the initial value of the s_string.
*//*==========================================================================*/
#if			defined DOXYGEN
#define static_s_string_small_c( name, maxsize, val )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define static_s_string_small_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;					\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize) << 32 ) | 0xbaac5852 ),																\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#elif			__SIZEOF_POINTER__ > 2
#define static_s_string_small_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;					\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5852,																											\
				(void*)(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize),																					\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define static_s_string_small_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[1+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;					\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0x5852,																											\
				(void*)(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize),																					\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a static local or file scope array of s_string objects capable of
				holding up to \a <b>'count'</b> elements of up to \a <b>'maxsize'</b> characters.
				\a <b>'maxsize'</b> can be at most 65535 characters. The resulting strings
				starts empty.

\param	name	Name of the variable.

\param	count	Number of elements of the array.

\param	maxsize	Maximum number of characters that the object will be able to
				store.
*//*==========================================================================*/
#if			defined DOXYGEN
#define static_s_string_small_array( name, count, maxsize )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define static_s_string_small_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((2+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1+1)&~1)];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name[(count)];										\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize) << 32 ) | 0xbaac5892 ),																\
				(void*)_##name##_buffer,																								\
				(s_string_t*)name,																										\
				(void*)(count)																											\
				};
#elif		__SIZEOF_POINTER__ > 2
#define static_s_string_small_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((2+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1+1)&~1)];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name[(count)];										\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5892,																											\
				(void*)(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize),																					\
				(void*)_##name##_buffer,																								\
				(s_string_t*)name,																										\
				(void*)(count)																											\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define static_s_string_small_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((2+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1+1)&~1)];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name[(count)];										\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0x5892,																											\
				(void*)(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize),																					\
				(void*)_##name##_buffer,																								\
				(s_string_t*)name,																										\
				(void*)(count)																											\
				};
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a static local or file scope s_string variable capable
				of holding up to \a <b>'maxsize'</b> characters. \a <b>'maxsize'</b> can be at
				most 2147483648 characters. The resulting string starts empty.

\param	name	Name of the variable.

\param	maxsize	The maximum number of characters that the object will be able to
				store.
*//*==========================================================================*/
#if			defined DOXYGEN
#define static_s_string_large( name, maxsize )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define static_s_string_large( name, maxsize )																							\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[4+4+4+(maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize)+1];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;					\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize) << 32 ) | 0xbaac5813 ),													\
				(void*)_##name##_buffer																									\
				};
#elif		__SIZEOF_POINTER__ > 2
#define static_s_string_large( name, maxsize )																							\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[4+4+4+(maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize)+1];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;					\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5813,																											\
				(void*)(maxsize&((1ul<<30)-1)),																							\
				(void*)_##name##_buffer																									\
				};
#else	/*	__SIZEOF_POINTER__ > 4 */
#define static_s_string_large( name, maxsize )		static_s_string_small( name, maxsize )
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a static local or file scope s_string variable capable
				of holding up to \a <b>'maxsize'</b> characters. \a <b>'maxsize'</b> can be at
				most 2147483648 characters. The resulting string is initialized
				with constant \a <b>'val'</b>.

\param	name	Name of the variable.

\param	maxsize	The maximum number of characters that the object will be able to
				store.
*//*==========================================================================*/
#if			defined DOXYGEN
#define static_s_string_large_c( name, maxsize, val )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define static_s_string_large_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[4+4+4+(maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize)+1];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;					\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)((maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize) << 32 ) | 0xbaac5853 ),													\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#elif			__SIZEOF_POINTER__ > 2
#define static_s_string_large_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[4+4+4+(maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize)+1];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;					\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5853,																											\
				(void*)(maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize),																		\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define static_s_string_large_c( name, maxsize, val )	static_s_string_small_c( name, maxsize, val )
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a static local or file scope array of s_string objects
				capable of holding up to \a <b>'count'</b> elements of up to \a <b>'maxsize'</b>
				characters. \a <b>'maxsize'</b> can be at most 2147483647 characters. The
				resulting strings starts empty.

\param	name	Name of the variable.

\param	count	Number of elements of the array.

\param	maxsize	Maximum number of characters that each element will be able to
				store.
*//*==========================================================================*/
#if			defined DOXYGEN
#define static_s_string_large_array( name, count, maxsize )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define static_s_string_large_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((4+4+4+(maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize)+1+3)&~3)];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name[(count)];										\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize) << 32 ) | 0xbaac5893 ),													\
				(void*)_##name##_buffer,																								\
				(s_string_t*)name,																										\
				(void*)(count)																											\
				};
#elif		__SIZEOF_POINTER__ > 2
#define static_s_string_large_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((4+4+4+(maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize)+1+3)&~3)];	\
			static s_string_t * const volatile  __attribute__((section(".data"))) name[(count)];										\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5893,																											\
				(void*)(maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize);																		\
				(void*)_##name##_buffer,																								\
				(s_string_t*)name,																										\
				(void*)(count)																											\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define static_s_string_large_array( name, count, maxsize )	static_s_string_small_array( name, count, maxsize )
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a global file scope s_string variable capable of holding
				up to \a <b>'maxsize'</b> characters. \a <b>'maxsize'</b> can be at most 255
				characters. The resulting string starts empty.

\param	name	Name of the variable.

\param	maxsize	The maximum number of characters that the object will be able to
				store.
*//*==========================================================================*/
#if			defined DOXYGEN
#define global_s_string_tiny( name, maxsize )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define global_s_string_tiny( name, maxsize )																							\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1];		\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>TINY_LIMIT?TINY_LIMIT:maxsize) << 32 ) | 0xbaac5811 ),																	\
				(void*)_##name##_buffer																									\
				};
#elif		__SIZEOF_POINTER__ > 2
#define global_s_string_tiny( name, maxsize )																							\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1];		\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5811,																											\
				(void*)(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize),																						\
				(void*)_##name##_buffer																									\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define global_s_string_tiny( name, maxsize )																							\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[1+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1];		\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0x5811,																											\
				(void*)(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize),																						\
				(void*)_##name##_buffer																									\
				};
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a global file scope s_string variable capable of holding
				up to \a <b>'maxsize'</b> characters. \a <b>'maxsize'</b> can be at most 255
				characters. The resulting string is initialized with constant \a
				<b>'val'</b>.

\param	name	Name of the variable.

\param	maxsize	The maximum number of characters that the object will be able to
				store.

\param	val		A C-string (null-terminated array of characters) that will be
				the initial value of the s_string.
*//*==========================================================================*/
#if			defined DOXYGEN
#define global_s_string_tiny_c( name, maxsize, val )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define global_s_string_tiny_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1];		\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>TINY_LIMIT?TINY_LIMIT:maxsize) << 32 ) | 0xbaac5851 ),																	\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#elif		__SIZEOF_POINTER__ > 2
#define global_s_string_tiny_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1];		\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5851,																											\
				(void*)(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize),																						\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define global_s_string_tiny_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[1+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1];		\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0x5851,																											\
				(void*)(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize),																						\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a global file scope array of s_string objects capable of
				holding up to \a <b>'count'</b> elements of up to \a <b>'maxsize'</b> characters.
				\a <b>'maxsize'</b> can be at most 255 characters. The resulting strings
				starts empty.

\param	name	Name of the variable.

\param	maxsize	The maximum number of characters that the object will be able to
				store.
*//*==========================================================================*/
#if			defined DOXYGEN
#define global_s_string_tiny_array( name, count, maxsize )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define global_s_string_tiny_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((2+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1+1)&~1)];	\
			s_string_t * const volatile __attribute__((section(".data"))) name[(count)];												\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>TINY_LIMIT?TINY_LIMIT:maxsize) << 32 ) | 0xbaac5891 ),																	\
				(void*)_##name##_buffer,																								\
				(s_string_t**)name,																										\
				(void*)(count)																											\
				};
#elif		__SIZEOF_POINTER__ > 2
#define global_s_string_tiny_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((2+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1+1)&~1)];	\
			s_string_t * const volatile __attribute__((section(".data"))) name[(count)];												\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5891,																											\
				(void*)(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize),																						\
				(void*)_##name##_buffer,																								\
				(s_string_t**)name,																										\
				(void*)(count)																											\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define global_s_string_tiny_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((1+1+1+(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize)+1+1)&~1)];	\
			s_string_t * const volatile __attribute__((section(".data"))) name[(count)];												\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0x5891,																									\
				(void*)(maxsize>TINY_LIMIT?TINY_LIMIT:maxsize),																						\
				(void*)_##name##_buffer,																								\
				(s_string_t**)name,																										\
				(void*)(count)																											\
				};
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a global file scope s_string variable capable of holding
				up to \a <b>'maxsize'</b> characters. \a <b>'maxsize'</b> can be at most 65535
				characters. The resulting string starts empty.

\param	name	Name of the variable.

\param	maxsize	The maximum number of characters that the object will be able to
				store.
*//*==========================================================================*/
#if			defined DOXYGEN
#define global_s_string_small( name, maxsize )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define global_s_string_small( name, maxsize )																							\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1];	\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize) << 32 ) | 0xbaac5812 ),																\
				(void*)_##name##_buffer																									\
				};
#elif		__SIZEOF_POINTER__ > 2
#define global_s_string_small( name, maxsize )																							\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1];	\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5812,																											\
				(void*)(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize),																					\
				(void*)_##name##_buffer																									\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define global_s_string_small( name, maxsize )																							\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[1+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1];	\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0x5812,																											\
				(void*)(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize),																					\
				(void*)_##name##_buffer																									\
				};
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a global file scope s_string variable capable of holding
				up to \a <b>'maxsize'</b> characters. \a <b>'maxsize'</b> can be at most 65535
				characters. The resulting string is initialized with constant \a
				<b>'val'</b>.

\param	name	Name of the variable.

\param	maxsize	The maximum number of characters that the object will be able to
				store.

\param	val		A C-string (null-terminated array of characters) that will be
				the initial value of the s_string.
*//*==========================================================================*/
#if			defined DOXYGEN
#define global_s_string_small_c( name, maxsize, val )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define global_s_string_small_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1];	\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize) << 32 ) | 0xbaac5852 ),																\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#elif		__SIZEOF_POINTER__ > 2
#define global_s_string_small_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[2+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1];	\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5852,																											\
				(void*)(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize),																					\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define global_s_string_small_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[1+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1];	\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0x5852,																											\
				(void*)(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize),																					\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a global file scope array of s_string objects capable of
				holding up to \a <b>'count'</b> elements of up to \a <b>'maxsize'</b> characters.
				\a <b>'maxsize'</b> can be at most 65535 characters. The resulting strings
				starts empty.

\param	name	Name of the variable.

\param	maxsize	The maximum number of characters that the object will be able to
				store.
*//*==========================================================================*/
#if			defined DOXYGEN
#define global_s_string_small_array( name, count, maxsize )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define global_s_string_small_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((2+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1+1)&~1)];	\
			s_string_t * const volatile __attribute__((section(".data"))) name[(count)];												\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize) << 32 ) | 0xbaac5892 ),																\
				(void*)_##name##_buffer,																								\
				(s_string_t**)name,																										\
				(void*)(count)																											\
				};
#elif		__SIZEOF_POINTER__ > 2
#define global_s_string_small_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((2+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1+1)&~1)];	\
			s_string_t * const volatile __attribute__((section(".data"))) name[(count)];												\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5892,																											\
				(void*)(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize),																					\
				(void*)_##name##_buffer,																								\
				(s_string_t**)name,																										\
				(void*)(count)																											\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define global_s_string_small_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((1+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1+1)&~1)];	\
			s_string_t * const volatile __attribute__((section(".data"))) name[(count)];												\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0x5892,																											\
				(void*)(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize),																					\
				(void*)_##name##_buffer,																								\
				(s_string_t**)name,																										\
				(void*)(count)																											\
				};
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a global file scope s_string variable capable of holding
				up to \a <b>'maxsize'</b> characters. \a <b>'maxsize'</b> can be at most
				2147483648 characters. The resulting string starts empty.

\param	name	Name of the variable.

\param	maxsize	The maximum number of characters that the object will be able to
				store.
*//*==========================================================================*/
#if			defined DOXYGEN
#define global_s_string_large( name, maxsize )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define global_s_string_large( name, maxsize )																							\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[4+4+4+(maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize)+1];	\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize) << 32 ) | 0xbaac5813 ),													\
				(void*)_##name##_buffer																									\
				};
#elif		__SIZEOF_POINTER__ > 2
#define global_s_string_large( name, maxsize )																							\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[4+4+4+(maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize)+1];	\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5813,																											\
				(void*)(maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize),																		\
				(void*)_##name##_buffer																									\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define global_s_string_large( name, maxsize )	global_s_string_small( name, maxsize )
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a global file scope s_string variable capable of holding
				up to \a <b>'maxsize'</b> characters. \a <b>'maxsize'</b> can be at most
				2147483648 characters. The resulting string is initialized with
				constant \a <b>'val'</b>.

\param	name	Name of the variable.

\param	maxsize	The maximum number of characters that the object will be able to
				store.
*//*==========================================================================*/
#if			defined DOXYGEN
#define global_s_string_large_c( name, maxsize, val )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define global_s_string_large_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[4+4+4+(maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize)+1];	\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize) << 32 ) | 0xbaac5853 ),													\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#elif		__SIZEOF_POINTER__ > 2
#define global_s_string_large_c( name, maxsize, val )																					\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[4+4+4+(maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize)+1];	\
			s_string_t * const volatile __attribute__((section(".data"))) name = (s_string_t*)_##name##_buffer;							\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5853,																											\
				(void*)(maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize),																		\
				(void*)_##name##_buffer,																								\
				val																														\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define global_s_string_large_c( name, maxsize, val )	global_s_string_small_c( name, maxsize, val )
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a global file scope array of s_string objects capable of
				holding up to \a <b>'count'</b> elements of up to \a <b>'maxsize'</b> characters.
				\a <b>'maxsize'</b> can be at most 2147483647 characters. The resulting strings
				starts empty.

\param	name	Name of the variable.

\param	maxsize	The maximum number of characters that the object will be able to
				store.
*//*==========================================================================*/
#if			defined DOXYGEN
#define global_s_string_large_array( name, count, maxsize )
#else	/*	defined DOXYGEN */
#if			__SIZEOF_POINTER__ > 4
#define global_s_string_large_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((4+4+4+((maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize) << 8 )+1+3)&~3)];	\
			s_string_t * const volatile __attribute__((section(".data"))) name[(count)];												\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)(((maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize) << 32 ) | 0xbaac5893 ),													\
				(void*)_##name##_buffer,																								\
				(s_string_t**)name,																										\
				(void*)(count)																											\
				};
#elif		__SIZEOF_POINTER__ > 2
#define global_s_string_large_array( name, count, maxsize )																				\
			static const volatile uint8_t __attribute__((section(".data"))) _##name##_buffer[(count)*((4+4+4+((maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize) << 8 )+1+3)&~3)];	\
			s_string_t * const volatile __attribute__((section(".data"))) name[(count)];												\
			static const void * __attribute__((section("s_string_init"),used)) _##name##_init[] =										\
				{																														\
				(void*)0xbaac5893,																											\
				(void*)(maxsize>LARGE_LIMIT?LARGE_LIMIT:maxsize),																		\
				(void*)_##name##_buffer,																								\
				(s_string_t**)name,																										\
				(void*)(count)																											\
				};
#else	/*	__SIZEOF_POINTER__ > 2 */
#define global_s_string_large_array( name, count, maxsize )		global_s_string_small_array( name, count, maxsize )
#endif	/*	__SIZEOF_POINTER__ > 4 */
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Creates a structure field of type s_string capable of holding
				up to \a <b>'maxsize'</b> characters. \a <b>'maxsize'</b> can be at most 65535
				characters.

\param	name	Name of the field.

\param	maxsize	The maximum number of characters that the field will be able to
				store.
*//*==========================================================================*/
#if			defined DOXYGEN
#define field_s_string( name, maxsize )
#else	/*	defined DOXYGEN */
#define field_s_string( name, maxsize )															\
			s_string_t  * const (name);															\
			const uint8_t _##name##_buffer[2+2+2+(maxsize>SMALL_LIMIT?SMALL_LIMIT:maxsize)+1]
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Initialize an s_string field in a structure.

\param	var		Name of the structure variable. If it is a pointer it must
				be dereferenced.

\param	field	Name of the s_string field to be initialized.
*//*==========================================================================*/
#if			defined DOXYGEN
#define field_s_string_init( var, field )
#else	/*	defined DOXYGEN */
#define field_s_string_init( var, field )														\
			do																					\
				{																				\
				*(s_string_t**)&(var).field = (s_string_t*)(var)._##field##_buffer;				\
				_s_string_init((var).field,3,sizeof((var)._##field##_buffer)-2-2-2-1,3,NULL,NULL);	\
				}																				\
			while(0)
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Initialize an s_string field in a structure with an initial
				value.

\param	var		Name of the structure variable. If it is a pointer it must
				be dereferenced.

\param	field	Name of the s_string field to be initialized.

\param	val		A C-string (null-terminated array of characters) that will be
				the initial value of the field.
*//*==========================================================================*/
#if			defined DOXYGEN
#define field_s_string_init_c( var, field, val )
#else	/*	defined DOXYGEN */
#define field_s_string_init_c(var,field,val)													\
			do																					\
				{																				\
				*(s_string_t**)&(var).field = (s_string_t*)(var)._##field##_buffer;				\
				_s_string_init((var).field,3,sizeof((var)._##field##_buffer)-2-2-2-1,3,val,NULL);	\
				}																				\
			while(0)
#endif	/*	defined DOXYGEN */
/*=========================================================================*//**
\brief			Returns the smaller of two ssize_t (signed) values.

\param	a		The first value.

\param	b		The second value.
*//*==========================================================================*/
static inline ssize_t __attribute__((always_inline)) ssmin( ssize_t a, ssize_t b )
	{
	return a < b ? a : b;
	}
/*=========================================================================*//**
\brief			Returns the greater of two ssize_t (signed) values.

\param	a		The first value.

\param	b		The second value.
*//*==========================================================================*/
static inline ssize_t __attribute__((always_inline)) ssmax( ssize_t a, ssize_t b )
	{
	return a > b ? a : b;
	}
/*============================================================================*/
#if			!defined DOXYGEN
/*=========================================================================*//**
\brief			Calculates the size in bytes required to hold an s_string object
				capable of storing up to \a <b>'len'</b> characters. This function is not
				intended to be called directly by the programmer's code.

\param	flags	Format of the s_string object.

\param	len		The maximum number of characters that the object will be able to
				store.

\returns		The number of bytes required to hold the s_string object.
*//*==========================================================================*/
ssize_t		 _s_calcsize			( int flags, ssize_t len );
/*=========================================================================*//**
\brief			Initializes an s_string object right after creation. This
				function is not intended to be called directly by the
				programmer's code.

\param	str		Pointer to the s_string to be initialized.

\param	len		The maximum number of characters that the object will be able to
				store.

\param	area	The memory area in what the string will be created. 0 = 'data'
				segment (global or static variables), 1 = 'stack' (local/
				automatic variables), 2 = 'heap' (dynamically created object).
*//*==========================================================================*/
void		 _s_string_init			(		s_string_t * restrict str, int flags, ssize_t len, int area, const char *val, void *payload );
void		 _s_string_array_init	(		s_string_t * const str[], uint8_t *buffer, ssize_t count, int flags, ssize_t len, int area );
/*============================================================================*/
#endif	/*	!defined DOXYGEN */
/*=========================================================================*//**
\brief			Returns non-zero if the s_string \a <b>'str'</b> cannot be changed.

\param	str		Pointer to the s_string.

\returns		Zero if the s_string can be changed, a positive value if it
				cannot be changed and a negative value if there is an error (it
				is a NULL pointer, for instance).
*//*==========================================================================*/
int			 s_isvalid		( const s_string_t *str );
int			 s_isreadonly	( const s_string_t *str );
int			 s_isdynamic	( const s_string_t *str );
/*=========================================================================*//**
\brief			Returns the maximum number of characters that the s_string \a
				<b>'str'</b> can hold.

\param	str		Pointer to the s_string.

\returns		The maximum length of s_string \a <b>'str'</b>.
*//*==========================================================================*/
ssize_t		 s_strmaxlen	( const s_string_t *str );
ssize_t		 s_stralloclen	( const s_string_t *str );
/*=========================================================================*//**
\brief			Returns the number of characters that the s_string \a <b>'str'</b> is
				holding.

\param	str		Pointer to the s_string.

\returns		The length of the s_string \a <b>'str'</b>.
*//*==========================================================================*/
ssize_t		 s_strlen		( const s_string_t *str );
/*=========================================================================*//**
\brief			Returns the lesser between \a <b>'max'</b> and the number of characters
				that the s_string \a <b>'str'</b> is holding.

\param	str		Pointer to the s_string.

\param	max		The maximum value that the function must return, in case the
				length of \a <b>'str'</b> is longer.

\returns		The lesser of \a <b>'max'</b> and the length of s_string \a <b>'str'</b>.
*//*==========================================================================*/
ssize_t		 s_strllen		( const s_string_t * restrict str, ssize_t max );
/*=========================================================================*//**
\brief			Returns the greater between \a <b>'min'</b> and the number of characters
				that the s_string \a <b>'str'</b> is holding.

\param	str		Pointer to the s_string.

\param	min		The minimum value that the function must return, in case the
				length of \a <b>'str'</b> is shorter.

\returns		The greater of \a <b>'min'</b> and the length of s_string \a <b>'str'</b>.
*//*==========================================================================*/
ssize_t		 s_strnlen		( const s_string_t * restrict str, ssize_t min );
/*=========================================================================*//**
\brief			Finds the first occurrence of character \a <b>'c'</b> in the s_string \a
				<b>'str'</b> starting from the position \a <b>'start'</b> towards the end of the
				string (forward search).

\param	str		Pointer to the s_string.

\param	start	The index at which the search is to begin.

\param	c		The value of the character to be searched.

\returns		The index of the first occurrence of character \a <b>'c'</b> if found, or
				-1 if the character is not present in the string.
*//*==========================================================================*/
ssize_t		 s_strchr		( const s_string_t * restrict str, ssize_t start, int c );
/*=========================================================================*//**
\brief			Finds the first occurrence of character \a <b>'c'</b> in the s_string \a
				<b>'str'</b> starting from the position \a <b>'start'</b> towards the beginning of
				the string (backwards search).

\param	str		Pointer to the s_string.

\param	start	The index at which the search is to begin.

\param	c		The value of the character to be searched.

\returns		The index of the first occurrence of character \a <b>'c'</b> if found, or
				-1 if the character is not present in the string.
*//*==========================================================================*/
ssize_t		 s_strrchr		( const s_string_t * restrict str, ssize_t start, int c );
/*=========================================================================*//**
\brief			Finds the first occurrence of character \a <b>'c'</b> in the s_string \a
				<b>'str'</b> starting from the position \a <b>'start'</b> towards the end of the
				string (forward search), ignoring the case.

\param	str		Pointer to the s_string.

\param	start	The index at which the search is to begin.

\param	c		The value of the character to be searched.

\returns		The index of the first occurrence of character \a <b>'c'</b> if found, or
				-1 if the character is not present in the string.
*//*==========================================================================*/
ssize_t		 s_strichr		( const s_string_t * restrict str, ssize_t start, int c );
/*=========================================================================*//**
\brief			Finds the first occurrence of character \a <b>'c'</b> in the s_string \a
				<b>'str'</b> starting from the position \a <b>'start'</b> towards the beginning of
				the string (backwards search), ignoring the case.

\param	str		Pointer to the s_string.

\param	start	The index at which the search is to begin.

\param	c		The value of the character to be searched.

\returns		The index of the first occurrence of character \a <b>'c'</b> if found, or
				-1 if the character is not present in the string.
*//*==========================================================================*/
ssize_t		 s_strrichr		( const s_string_t * restrict str, ssize_t start, int c );
/*=========================================================================*//**
\brief			Finds the first occurrence of the portion of s_string \a <b>'s2'</b>
				starting at index \a <b>'s2start'</b> in the s_string \a <b>'s1'</b> starting
				search from the position \a <b>'start'</b> towards the end of \a <b>'s1'</b>
				 (forward search).

\param	s1		Pointer to the s_string that will be scanned to find \a <b>'s2'</b>.

\param	s1start	The index at which the search is to begin in \a <b>'s1'</b>.

\param	s2		Pointer to the s_string that will be looked for.

\param	s2start	The index of the beginning of the portion of \a <b>'s2'</b> that will
				be looked for.

\returns		The index of the start of first occurrence of \a <b>'s2'</b> if found,
				or -1 if \a <b>'s2'</b> is not present in the string.
*//*==========================================================================*/
ssize_t		 s_strstr		( const s_string_t *s1,  ssize_t s1start, const s_string_t *s2, ssize_t s2start );
/*=========================================================================*//**
\brief			Finds the first occurrence of C-string \a <b>'s2'</b> in the s_string
				\a <b>'s1'</b> starting from the position \a <b>'s1start'</b> towards the end of
				\a <b>'s1'</b> (forward search).

\param	s1		Pointer to the s_string that will be scanned to find \a <b>'s2'</b>.

\param	s1start	The index at which the search is to begin in \a <b>'s1'</b>.

\param	s2		Pointer to the s_string that will be looked for.

\returns		The index of the s1start of first occurrence of \a <b>'s2'</b> if found,
				or -1 if \a <b>'s2'</b> is not present in the string.
*//*==========================================================================*/
ssize_t		 s_strstr_c		( const s_string_t *s1,  ssize_t s1start, const char		 *s2 );
/*=========================================================================*//**
\brief			Finds the first occurrence of sub-string \a <b>'s2'</b> (s_string) in
				the s_string \a <b>'s1'</b> starting from the position \a <b>'s1start'</b> towards
				the end of \a <b>'s1'</b> (forward search), ignoring the case of the
				characters.

\param	s1		Pointer to the s_string that will be scanned to find \a <b>'s2'</b>.

\param	s2		Pointer to the s_string that will be looked for.

\param	s2start	The index at which the search is to begin.

\returns		The index of the s1start of first occurrence of \a <b>'s2'</b> if found,
				or -1 if \a <b>'s2'</b> is not present in the string.
*//*==========================================================================*/
ssize_t		 c_strstr_s		( const char	   *s1,  const s_string_t *s2, ssize_t s2start );
/*=========================================================================*//**
\brief			Finds the first occurrence of sub-string \a <b>'s2'</b> (s_string) in
				the s_string \a <b>'s1'</b> starting from the position \a <b>'start'</b> towards
				the end of \a <b>'s1'</b> (forward search), ignoring the case of the
				characters.

\param	s1		Pointer to the s_string that will be scanned to find \a <b>'s2'</b>.

\param	s1start	The index at which the search is to begin.

\param	s2		Pointer to the s_string that will be looked for.

\param	s2start	The index at which the search is to begin.

\returns		The index of the start of first occurrence of \a <b>'s2'</b> if found,
				or -1 if \a <b>'s2'</b> is not present in the string.
*//*==========================================================================*/
ssize_t		 s_stristr		( const s_string_t *s1,  ssize_t s1start, const s_string_t *s2, ssize_t s2start );
/*=========================================================================*//**
\brief			Finds the first occurrence of sub-string \a <b>'s2'</b> (C-string) in
				the s_string \a <b>'s1'</b> starting from the position \a <b>'s1start'</b> towards
				the end of \a <b>'s1'</b> (forward search), ignoring the case of the
				characters.

\param	s1		Pointer to the s_string that will be scanned to find \a <b>'s2'</b>.

\param	s1start	The index at which the search is to begin.

\param	s2		Pointer to the s_string that will be looked for.

\returns		The index of the s1start of first occurrence of \a <b>'s2'</b> if found,
				or -1 if \a <b>'s2'</b> is not present in the string.
*//*==========================================================================*/
ssize_t		 s_stristr_c	( const s_string_t *s1,  ssize_t s1start, const char		 *s2 );
/*=========================================================================*//**
\brief			Finds the first occurrence of sub-string \a <b>'s2'</b> (s_string) in
				the C-string \a <b>'s1'</b> starting from the position \a <b>'s1start'</b> towards
				the end of \a <b>'s1'</b> (forward search), ignoring the case of the
				characters.

\param	s1		Pointer to the C-string that will be scanned to find \a <b>'s2'</b>.

\param	s2		Pointer to the s_string that will be looked for.

\param	s2start	The index at which the search is to begin.

\returns		The index of the s1start of first occurrence of \a <b>'s2'</b> if found,
				or -1 if \a <b>'s2'</b> is not present in the string.
*//*==========================================================================*/
ssize_t		 c_stristr_s	( const char	   *s1,  const s_string_t *s2, ssize_t s2start );
/*=========================================================================*//**
\brief			Finds the position of the first character of the s_string \a
				<b>'str'</b> that belongs to the s_string \a <b>'charset'</b>.

\param	str		Pointer to the s_string that will be scanned to find any
				characters from \a <b>'charset'</b>.

\param	start	The index at which the search is to begin.

\param	charset  Pointer to the s_string that contains the set of characters to
				be found in \a <b>'str'</b>.

\returns		The index of the first character of \a <b>'str'</b> that does not belong
				to \a <b>'charset'</b>, or -1 the two strings have no characters in common.
*//*==========================================================================*/
ssize_t		 s_strpbrk		( const s_string_t * restrict str, ssize_t start, const s_string_t * restrict charset, ssize_t charsetstart );
/*=========================================================================*//**
\brief			Finds the position of the first character of the s_string \a
				<b>'str'</b> that belongs to the C-string \a <b>'charset'</b>.

\param	str		Pointer to the s_string that will be scanned to find any
				characters from \a <b>'charset'</b>.

\param	start	The index at which the search is to begin.

\param	charset  Pointer to the C-string that contains the set of characters to
				be found in \a <b>'str'</b>.

\returns		The index of the first character of \a <b>'str'</b> that does not belong
				to \a <b>'charset'</b>, or -1 the two strings have no characters in common.
*//*==========================================================================*/
ssize_t		 s_strpbrk_c	( const s_string_t * restrict str, ssize_t start, const char	   * restrict charset );
/*=========================================================================*//**
\brief			Finds the position of the first character of the s_string \a
				<b>'str'</b> that does not belong to the s_string \a <b>'charset'</b>.

\param	str		Pointer to the s_string that will be scanned to find any
				characters from \a <b>'charset'</b>.

\param	start	The index at which the search is to begin.

\param	charset  Pointer to the s_string that contains the set of characters to
				be found in  \a <b>'str'</b>.

\returns		The index of first character of \a <b>'str'</b> that doesn't belong to \a
				<b>'charset'</b>, or -1 if all characters of \a <b>'str'</b> are present in \a
				<b>'charset'</b>.
*//*==========================================================================*/
ssize_t		 s_strcpbrk		( const s_string_t * restrict str, ssize_t start, const s_string_t * restrict charset, ssize_t charsetstart );
/*=========================================================================*//**
\brief			Finds the position of the first character of the s_string  \a
				<b>'str'</b> that does not belong to the C-string  \a <b>'charset'</b>.

\param	str		Pointer to the s_string that will be scanned to find any
				characters from  \a <b>'charset'</b>.

\param	start	The index at which the search is to begin.

\param	charset  Pointer to the C-string that contains the set of characters to
				be found in  \a <b>'str'</b>.

\returns		The index of first character of \a <b>'str'</b> that doesn't belong to  \a
				<b>'charset'</b>, or -1 if all characters of \a <b>'str'</b> are present in  \a
				<b>'charset'</b>.
*//*==========================================================================*/
ssize_t		 s_strcpbrk_c	( const s_string_t * restrict str, ssize_t start, const char	   * restrict charset );
/*=========================================================================*//**
\brief			Returns the value of the character at position \a <b>'index'</b> of
				s_string  \a <b>'str'</b>.

\param	str		Pointer to the s_string.

\param	index	The position of the character to be read from  \a <b>'str'</b>. If  \a
				<b>'index'</b> is negative, it is counted from the end of the string
				towards the beginning. -1 is the index of the last character of
				 \a <b>'str'</b>.

\returns		The value of the character at position  \a <b>'index'</b>, or '\0' if
				\a <b>'index'</b> is invalid or an error occurred.
*//*==========================================================================*/
int			 s_charat		( const s_string_t * restrict str, ssize_t index );
/*=========================================================================*//**
\brief			Returns a 'const char*' to the C-string that holds the characters
				in s_string  \a <b>'str'</b>, starting at index  \a <b>'start'</b>. This pointer
				can be passed to the standard C library functions.

\param	str		Pointer to the s_string.

\param	start	Index of the first characters of \a <b>'str'</b> that the pointer will point.

\returns		Pointer to the C-string. It will never be NULL. In case the result
				would be a NULL pointer, the function returns a pointer to a
				static empty string.
*//*==========================================================================*/
const char  *s_constcstr	( const s_string_t * restrict str, ssize_t start );
/*=========================================================================*//**
\brief			Replaces a single character of s_string \a <b>'str'</b> at position  \a
				<b>'index'</b> with the character in  \a <b>'value'</b>.

\param	str		Pointer to the s_string to be changed.

\param	index	Position of the character that will be replaced. \a <b>'index'</b> can
				point to a character beyond the current length of the string,
				but it must not be beyond the maximum length the string can
				hold. If \a <b>'index'</b> is beyond the current length, the bytes
				between the current end of the string and the newly inserted
				character are filled with  \a <b>'filler'</b>. \a <b>'index'</b> can be negative,
				in which case it is counted back from the end. index -1 is the
				last character of the string.

\param	value	Character to be inserted into  \a <b>'str'</b>.

\param	filler	Character used to fill any extra space created by inserting a
				character beyond the current length of the string.

\returns		The new length of the string in case of success or a negative
				value in case of failure.
*//*==========================================================================*/
ssize_t		 s_setcharat	(		s_string_t * restrict str, ssize_t index, int value, int filler );
/*=========================================================================*//**
\brief			Appends a single character to the end of string  \a <b>'str'</b>. If  \a
				<b>'str'</b> is already at its maximum length, the operation will be
				ignored.

\param	str		Pointer to the s_string to receive the character in  \a <b>'value'</b>.

\param	value	Character to be appended to  \a <b>'str'</b>.

\returns		The new length of \a <b>'str'</b> after the character \a <b>'value'</b> is
				appended or a negative value if an error occurred.
*//*==========================================================================*/
ssize_t		 s_appendchar	(		s_string_t * restrict str, int value );
/*=========================================================================*//**
\brief			Deletes a portion of s_string \a <b>'str'</b> between indexes \a <b>'start'</b> and
				 \a <b>'end'</b>, inclusive.

\param	str		Pointer to the s_string to have characters deleted.

\param	start	The index of the first character of the portion to be deleted.

\param	end		The index of the last character of the portion to be deleted.

\returns		How many characters were removed or a negative value if an error
				occurred.
*//*==========================================================================*/
ssize_t		 s_delete_e		(		s_string_t * restrict str, ssize_t start, ssize_t end );
/*=========================================================================*//**
\brief			Deletes a portion of s_string \a <b>'str'</b> starting at index  \a <b>'start'</b>
				and with length  \a <b>'len'</b>.

\param	str		Pointer to the s_string to have characters deleted.

\param	start	The index of the first character of the portion to be deleted.

\param	len		The length of the portion to be deleted.

\returns		How many characters were removed or a negative value if an error
				occurred.
*//*==========================================================================*/
ssize_t		 s_delete_l		(		s_string_t * restrict str, ssize_t start, ssize_t len );
/*=========================================================================*//**
\brief			Truncates the length of string \a <b>'str'</b> to at most  \a <b>'len'</b>
				characters.

\param	str		Pointer to the s_string to be truncated.

\param	len		The new length of s_string  \a <b>'str'</b>, or if it is negative, how
				many characters are to be removed.

\returns		How many characters were removed or a negative value if an error
				occurred.
*//*==========================================================================*/
ssize_t		 s_truncate		(		s_string_t * restrict str, ssize_t len );
ssize_t		 s_strfit		( s_string_t *str, ssize_t length );
/*=========================================================================*//**
\brief			Appends the contents of the portion of s_string pointed to by  \a
				<b>'src'</b> starting at \a <b>'srcstart'</b> to the end of the s_string pointed
				to by  \a <b>'dst'</b>. In case the resulting string would be longer than
				the maximum length \a <b>'dst'</b> can hold, only enough characters to
				fill \a <b>'dst'</b> will be copied.

\param	dst		Pointer to the destination s_string.

\param	src		Pointer to the source s_string.

\param	srcstart

\returns		The new length of \a <b>'dst'</b> after the appending or a negative value
				if an error occurred.
*//*==========================================================================*/
ssize_t		 s_strcat		(		s_string_t *dst, const s_string_t *src, ssize_t srcstart );
/*=========================================================================*//**
\brief			Appends the contents of the C-string pointed to by \a <b>'src'</b> to the
				end of the s_string pointed to by  \a <b>'dst'</b>. In case the resulting
				string would be longer than the maximum length \a <b>'dst'</b> can hold,
				only enough characters to fill \a <b>'dst'</b> will be copied.

\param	dst		Pointer to the destination s_string.

\param	src		Pointer to the source C-string.

\returns		The new length of \a <b>'dst'</b> after the appending or a negative value
				if an error occurred.
*//*==========================================================================*/
ssize_t		 s_strcat_c		(		s_string_t *dst, const char		*src );
/*=========================================================================*//**
\brief			Appends characters from the beginning of the s_string pointed to
				by \a <b>'src'</b> to the end of the s_string pointed to by \a <b>'dst'</b> to
				make \a <b>'dst'</b> up to \a <b>'len'</b> characters long. If \a <b>'dst'</b> is already  \a
				<b>'len'</b> characters long or more, no characters will be copied. If  \a
				<b>'src'</b> does not contain enough characters then \a <b>'dst'</b> will not
				reach length  \a <b>'len'</b>.

\param	dst		Pointer to the destination s_string.

\param	src		Pointer to the source s_string.

\param	len		The length \a <b>'dst'</b> should have after the append.

\returns		The number of characters stored in \a <b>'dst'</b> or a negative number
				in case of error.
*//*==========================================================================*/
ssize_t		 s_strlcat		(		s_string_t *dst, const s_string_t *src, ssize_t srcstart, ssize_t len );
/*=========================================================================*//**
\brief			Appends characters from the beginning of the C-string pointed to
				by \a <b>'src'</b> to the end of the s_string pointed to by \a <b>'dst'</b> to
				make \a <b>'dst'</b> up to \a <b>'len'</b> characters long. If \a <b>'dst'</b> is alredy  \a
				<b>'len'</b> characters long or more, no characters will be copied. If  \a
				<b>'src'</b> does not contain enough characters then \a <b>'dst'</b> will not
				reach length  \a <b>'len'</b>.

\param	dst		Pointer to the destination s_string.

\param	src		Pointer to the source C-string.

\param	len		The length \a <b>'dst'</b> should have after the append.

\returns		The number of characters stored in \a <b>'dst'</b> or a negative number
				in case of error.
*//*==========================================================================*/
ssize_t		 s_strlcat_c	(		s_string_t *dst, const char		*src, ssize_t len );
/*=========================================================================*//**
\brief			Appends up to \a <b>'len'</b> characters from the beginning of the
				s_string pointed to by \a <b>'src'</b> to the end of the s_string pointed
				to by  \a <b>'dst'</b>.

\param	dst		Pointer to the destination s_string.

\param	src		Pointer to the source s_string.

\param	len		The maximum number of characters to copy from \a <b>'src'</b> to  \a <b>'dst'</b>.

\returns		The number of characters stored in \a <b>'dst'</b> or a negative number
				in case of error.
*//*==========================================================================*/
ssize_t		 s_strncat		(		s_string_t *dst, const s_string_t *src, ssize_t srcstart, ssize_t len );
/*=========================================================================*//**
\brief			Appends up to \a <b>'len'</b> characters from the beginning of the
				C-string pointed to by \a <b>'src'</b> to the end of the s_string pointed
				to by  \a <b>'dst'</b>.

\param	dst		Pointer to the destination s_string.

\param	src		Pointer to the source C-string.

\param	len		The maximum number of characters to copy from \a <b>'src'</b> to  \a <b>'dst'</b>.

\returns		The number of characters stored in \a <b>'dst'</b> or a negative number
				in case of error.
*//*==========================================================================*/
ssize_t		 s_strncat_c	(		s_string_t *dst, const char		*src, ssize_t len );
/*=========================================================================*//**
\brief			Copies the contents of the s_string pointed to by \a <b>'src'</b> into
				the s_string pointed to by  \a <b>'dst'</b>. The previous content of  \a
				<b>'dst'</b> is lost.

\param	dst		Pointer to the destination s_string.

\param	src		Pointer to the source s_string.

\returns		The number of characters stored in \a <b>'dst'</b> or a negative number
				in case of error.
*//*==========================================================================*/
ssize_t		 s_strcpy		(		s_string_t * restrict dst, const s_string_t * restrict src, ssize_t srcstart );
/*=========================================================================*//**
\brief			Copies the contents of the C-string pointed to by \a <b>'src'</b> into
				the s_string pointed to by  \a <b>'dst'</b>. The previous content of  \a
				<b>'dst'</b> is lost.

\param	dst		Pointer to the destination s_string.

\param	src		Pointer to the source C-string (null character terminated).

\returns		The number of characters stored in \a <b>'dst'</b> or a negative number
				in case of error.
*//*==========================================================================*/
ssize_t		 s_strcpy_c		(		s_string_t * restrict dst, const char		* restrict src );
/*=========================================================================*//**
\brief			Copies up to \a <b>'len'</b> characters of the contents of the s_string
				pointed to by \a <b>'src'</b> into the s_string pointed to by  \a <b>'dst'</b>. The
				previous content of \a <b>'dst'</b> is lost.

\param	dst		Pointer to the destination s_string.

\param	src		Pointer to the source s_string.

\param	len		The maximum number of characters to copy from \a <b>'src'</b> to  \a <b>'dst'</b>.

\returns		The number of characters stored in \a <b>'dst'</b> or a negative number
				in case of error.
*//*==========================================================================*/
ssize_t		 s_strlcpy		(		s_string_t * restrict dst, const s_string_t * restrict src, ssize_t srcstart, ssize_t len );
/*=========================================================================*//**
\brief			Copies up to \a <b>'len'</b> characters of the contents of the C-string
				pointed to by \a <b>'src'</b> into the s_string pointed to by  \a <b>'dst'</b>. The
				previous content of \a <b>'dst'</b> is lost.

\param	dst		Pointer to the destination s_string.

\param	src		Pointer to the source C-string.

\param	len		The maximum number of characters to copy from \a <b>'src'</b> to  \a <b>'dst'</b>.

\returns		The number of characters stored in \a <b>'dst'</b> or a negative number
				in case of error.
*//*==========================================================================*/
ssize_t		 s_strlcpy_c	(		s_string_t * restrict dst, const char		* restrict src, ssize_t len );
/*=========================================================================*//**
\brief			Compares two s_strings \a <b>'s1'</b> and \a <b>'s2'</b> character by character.

\param	s1		The first s_string to be compared.

\param	s2		The second s_string to be compared.

\returns		A negative value if \a <b>'s1'</b> is lexicographically before  \a <b>'s2'</b>,
				zero if both are equal and positive if \a <b>'s1'</b> is
				lexicographically after  \a <b>'s2'</b>. When the value is not zero, its
				modulus is the index where the difference was found plus one.
*//*==========================================================================*/
int			 s_strcmp		( const s_string_t *s1,  ssize_t s1start, const s_string_t *s2, ssize_t s2start );
/*=========================================================================*//**
\brief			Compares the s_string \a <b>'s1'</b> and the C-string \a <b>'s2'</b> character
				by character.

\param	s1		The first string to be compared.

\param	s2		The second string to be compared.

\returns		A negative value if \a <b>'s1'</b> is lexicographically before  \a <b>'s2'</b>,
				zero if both are equal and positive if \a <b>'s1'</b> is
				lexicographically after  \a <b>'s2'</b>. When the value is not zero, its
				modulus is the index where the difference was found plus one.
*//*==========================================================================*/
int			 s_strcmp_c		( const s_string_t *s1,  ssize_t s1start, const char		 *s2 				    );
/*=========================================================================*//**
\brief			Compares the C-string \a <b>'s1'</b> and the s_string \a <b>'s2'</b> character
				by character.

\param	s1		The first string to be compared.

\param	s2		The second string to be compared.

\returns		A negative value if \a <b>'s1'</b> is lexicographically before  \a <b>'s2'</b>,
				zero if both are equal and positive if \a <b>'s1'</b> is
				lexicographically after  \a <b>'s2'</b>. When the value is not zero, its
				modulus is the index where the difference was found plus one.
*//*==========================================================================*/
int			 c_strcmp_s		( const char	   *s1,					const s_string_t *s2, ssize_t s2start );
/*=========================================================================*//**
\brief			Compares two s_strings \a <b>'s1'</b> and \a <b>'s2'</b> character by character
				ignoring the case.

\param	s1		The first s_string to be compared.

\param	s2		The second s_string to be compared.

\returns		A negative value if \a <b>'s1'</b> is lexicographically before  \a <b>'s2'</b>,
				zero if both are equal and positive if \a <b>'s1'</b> is
				lexicographically after  \a <b>'s2'</b>. When the value is not zero, its
				modulus is the index where the difference was found plus one.
*//*==========================================================================*/
int			 s_stricmp		( const s_string_t *s1,  ssize_t s1start, const s_string_t *s2, ssize_t s2start );
/*=========================================================================*//**
\brief			Compares the s_string \a <b>'s1'</b> and the C-string \a <b>'s2'</b> character
				by character ignoring the case.

\param	s1		The first string to be compared.

\param	s2		The second string to be compared.

\returns		A negative value if \a <b>'s1'</b> is lexicographically before  \a <b>'s2'</b>,
				zero if both are equal and positive if \a <b>'s1'</b> is
				lexicographically after  \a <b>'s2'</b>. When the value is not zero, its
				modulus is the index where the difference was found plus one.
*//*==========================================================================*/
int			 s_stricmp_c	( const s_string_t *s1,  ssize_t s1start, const char		 *s2				    );
/*=========================================================================*//**
\brief			Compares the C-string \a <b>'s1'</b> and the s_string \a <b>'s2'</b> character
				by character ignoring the case.

\param	s1		The first string to be compared.

\param	s2		The second string to be compared.

\returns		A negative value if \a <b>'s1'</b> is lexicographically before  \a <b>'s2'</b>,
				zero if both are equal and positive if \a <b>'s1'</b> is
				lexicographically after  \a <b>'s2'</b>. When the value is not zero, its
				modulus is the index where the difference was found plus one.
*//*==========================================================================*/
int			 c_stricmp_s	( const char	   *s1,					const s_string_t *s2, ssize_t s2start );
/*=========================================================================*//**
\brief			Compares up to \a <b>'len'</b> characters of two s_strings \a <b>'s1'</b> and  \a
				<b>'s2'</b> character by character.

\param	s1		The first s_string to be compared.

\param	s2		The second s_string to be compared.

\param	len		The maximum number of characters to compare.

\returns		A negative value if \a <b>'s1'</b> is lexicographically before  \a <b>'s2'</b>,
				zero if both are equal and positive if \a <b>'s1'</b> is
				lexicographically after  \a <b>'s2'</b>. When the value is not zero, its
				modulus is the index where the difference was found plus one.
*//*==========================================================================*/
int			 s_strncmp		( const s_string_t *s1,  ssize_t s1start, const s_string_t *s2, ssize_t s2start, ssize_t len );
/*=========================================================================*//**
\brief			Compares up to \a <b>'len'</b> characters of an s_string \a <b>'s1'</b> and a
				C-string \a <b>'s2'</b> character by character.

\param	s1		The first string to be compared.

\param	s2		The second string to be compared.

\param	len		The maximum number of characters to compare.

\returns		A negative value if \a <b>'s1'</b> is lexicographically before  \a <b>'s2'</b>,
				zero if both are equal, and positive if \a <b>'s1'</b> is
				lexicographically after  \a <b>'s2'</b>. When the value is not zero, its
				modulus is the index where the difference was found plus one.
*//*==========================================================================*/
int			 s_strncmp_c	( const s_string_t *s1,  ssize_t s1start, const char		 *s2,					 ssize_t len );
/*=========================================================================*//**
\brief			Compares up to \a <b>'len'</b> characters of a C-_string \a <b>'s1'</b> and an
				s_string \a <b>'s2'</b> character by character.

\param	s1		The first string to be compared.

\param	s2		The second string to be compared.

\param	len		The maximum number of characters to compare.

\returns		A negative value if \a <b>'s1'</b> is lexicographically before  \a <b>'s2'</b>,
				zero if both are equal, and positive if \a <b>'s1'</b> is
				lexicographically after  \a <b>'s2'</b>. When the value is not zero, its
				modulus is the index where the difference was found plus one.
*//*==========================================================================*/
int			 c_strncmp_s	( const char	   *s1,					const s_string_t *s2, ssize_t s2start, ssize_t len );
/*=========================================================================*//**
\brief			Compares up to \a <b>'len'</b> characters of two s_strings \a <b>'s1'</b> and  \a
				<b>'s2'</b> character by character ignoring the case.

\param	s1		The first s_string to be compared.

\param	s2		The second s_string to be compared.

\param	len		The maximum number of characters to compare.

\returns		A negative value if \a <b>'s1'</b> is lexicographically before  \a <b>'s2'</b>,
				zero if both are equal and positive if \a <b>'s1'</b> is
				lexicographically after  \a <b>'s2'</b>. When the value is not zero, its
				modulus is the index where the difference was found plus one.
*//*==========================================================================*/
int			 s_strnicmp		( const s_string_t *s1,  ssize_t s1start, const s_string_t *s2, ssize_t s2start, ssize_t len );
/*=========================================================================*//**
\brief			Compares up to \a <b>'len'</b> characters of an s_string \a <b>'s1'</b> and a
				C-string \a <b>'s2'</b> character by character ignoring the case.

\param	s1		The first string to be compared.

\param	s2		The second string to be compared.

\param	len		The maximum number of characters to compare.

\returns		A negative value if \a <b>'s1'</b> is lexicographically before  \a <b>'s2'</b>,
				zero if both are equal, and positive if \a <b>'s1'</b> is
				lexicographically after  \a <b>'s2'</b>. When the value is not zero, its
				modulus is the index where the difference was found plus one.
*//*==========================================================================*/
int			 s_strnicmp_c	( const s_string_t *s1,  ssize_t s1start, const char		 *s2,					 ssize_t len );
/*=========================================================================*//**
\brief			Compares up to \a <b>'len'</b> characters of a C-string \a <b>'s1'</b> and an
				s_string \a <b>'s2'</b> character by character ignoring the case.

\param	s1		The first string to be compared.

\param	s2		The second string to be compared.

\param	len		The maximum number of characters to compare.

\returns		A negative value if \a <b>'s1'</b> is lexicographically before  \a <b>'s2'</b>,
				zero if both are equal, and positive if \a <b>'s1'</b> is
				lexicographically after  \a <b>'s2'</b>. When the value is not zero, its
				modulus is the index where the difference was found plus one.
*//*==========================================================================*/
int			 c_strnicmp_s	( const char	   *s1,					const s_string_t *s2, ssize_t s2start, ssize_t len );
/*=========================================================================*//**
\brief			Returns the length of the portion of s_string \a <b>'str'</b> beginning
				at index \a <b>'start'</b> that is comprised only of characters belonging
				to the portion of s_string \a <b>'charset'</b> beginning at index  \a <b>'csstart'</b>.

\param	str		Pointer to the s_string that will be scanned to find any characters
				from  \a <b>'charset'</b>.

\param	start	The index at which the search is to begin.

\param	charset	Pointer to the s_string that contains the set of characters to
				be found in  \a <b>'str'</b>.

\param	csstart	The index of the first character of \a <b>'charset'</b> that is to be
				searched for. That character and all the others until the end of
				\a <b>'charset'</b> will be included in the searched.

\returns		The length of the portion at the beginning of \a <b>'str'</b> that is
				comprised only of characters in  \a <b>'charset'</b>, or a negative value
				if there is an error.
*//*==========================================================================*/
ssize_t		 s_strspn		( const s_string_t * restrict str, ssize_t start, const s_string_t * restrict charset, ssize_t csstart );
/*=========================================================================*//**
\brief			Returns the length of the portion of s_string \a <b>'str'</b> beginning
				at index \a <b>'start'</b> that is comprised only of characters belonging
				to C-string  \a <b>'charset'</b>.

\param	str		Pointer to the s_string that will be scanned to find any
				characters from  \a <b>'charset'</b>.

\param	charset	Pointer to the C-string that contains the set of characters to
				be found in  \a <b>'str'</b>.

\param	start	The index at which the search is to begin.

\returns		The length of the portion at the beginning of \a <b>'str'</b> that is
				comprised only of characters in  \a <b>'charset'</b>, or a negative value
				if there is an error.
*//*==========================================================================*/
ssize_t		 s_strspn_c		( const s_string_t * restrict str, ssize_t start, const char	   * restrict charset );
/*=========================================================================*//**
\brief			Returns the length of the portion of s_string \a <b>'str'</b> beginning
				at index \a <b>'start'</b> that is comprised only of characters NOT
				belonging to s_string  \a <b>'charset'</b>.

\param	str		Pointer to the s_string that will be scanned to find any
				characters from  \a <b>'charset'</b>.

\param	start	The index at which the search is to begin.

\param	charset	Pointer to the s_string that contains the set of characters to
				be found in  \a <b>'str'</b>.

\param	csstart	.

\returns		The length of the portion at the beginning of \a <b>'str'</b> that has
				none of the characters in  \a <b>'charset'</b>, or a negative value if
				there is an error.
*//*==========================================================================*/
ssize_t		 s_strcspn		( const s_string_t * restrict str, ssize_t start, const s_string_t * restrict charset, ssize_t csstart );
/*=========================================================================*//**
\brief			Returns the length of the portion of s_string \a <b>'str'</b> beginning
				at index \a <b>'start'</b> that is comprised only of characters NOT
				belonging to C-string  \a <b>'charset'</b>.

\param	str		Pointer to the s_string that will be scanned to find any
				characters from  \a <b>'charset'</b>.

\param	charset	Pointer to the C-string that contains the set of characters to
				be found in  \a <b>'str'</b>.

\param	start	The index at which the search is to start.

\returns		The length of the portion at the beginning of \a <b>'str'</b> that has
				none of the characters in  \a <b>'charset'</b>, or a negative value if
				there is an error.
*//*==========================================================================*/
ssize_t		 s_strcspn_c	( const s_string_t * restrict str, ssize_t start, const char	   * restrict charset );
/*=========================================================================*//**
\brief			Finds the next token in s_string \a <b>'str'</b> delimited by characters
				from s_string  \a <b>'delim'</b>, starting the search from the position
				 \a <b>'start'</b>.

\param	str		Pointer to the s_string that will be scanned to find the token.

\param	start	Pointer to an ssize_t variable that contains the index where the
				search is to start. This variable must be initialized with the
				index that the search is to begin before the first call to the
				function. This variable will be updated with a value that can
				be used as the start for the next search, skipping the token
				just found.

\param	delim	Pointer to the s_string that contains the set of characters to
				be used as delimiters. The set of delimiters can vary from one
				call to another.

\param	delimstart	Index of the first character in \a <b>'charset'</b> that belongs to the
				delimiters set.

\param	length	Pointer to an ssize_t variable to receive the length of the
				token just found. It can be NULL, in which case the length will
				not be provided.

\returns		The index of the character in \a <b>'str'</b> where the token begins, or
				-1 if no token was found.
*//*==========================================================================*/
ssize_t		 s_strtok		( const s_string_t * restrict str, ssize_t * restrict start, const s_string_t * restrict delim, ssize_t delimstart, ssize_t * restrict length );
/*=========================================================================*//**
\brief			Finds the next token in the s_string \a <b>'str'</b> delimited by
				characters from the C-string  \a <b>'delim'</b>, starting the search from
				the position  \a <b>'start'</b>.

\param	str		Pointer to the s_string that will be scanned to find the token.

\param	start	Pointer to an ssize_t variable that contains the index where the
				search is to start. This variable will be updated with a value
				that can be used as the start for the next search, skipping the
				token just found.

\param	delim	Pointer to the C-string that contains the set of characters to
				be used as delimiters. The set of delimiters can vary from one
				call to another.

\param	delimstart	Index of the first character in \a <b>'charset'</b> that belongs to the
				delimiters set.

\param	length	Pointer to an ssize_t variable to receive the length of the
				token just found. It can be NULL, in which case the length will
				not be provided.

\returns		The index of the character in \a <b>'str'</b> where the token begins, or
				-1 if no token was found.
*//*==========================================================================*/
ssize_t		 s_strtok_c		( const s_string_t * restrict str, ssize_t * restrict start, const char		  * restrict delim, ssize_t * restrict length );
/*=========================================================================*//**
\brief			Finds the next token in the s_string \a <b>'str'</b> delimited
				by characters from the s_string  \a <b>'delim'</b>, starting the
				search from the position  \a <b>'start'</b>, and copies it to the
				s_string  \a <b>'dst'</b>.

\param	dst		Pointer to the s_string that will receive the token found.

\param	str		Pointer to the s_string that will be scanned to find the token.

\param	delim	Pointer to the s_string that contains the set of characters to
				be used as delimiters. The set of delimiters can vary from one
				call to another.

\param	start	Pointer to an ssize_t variable that contains the index where the
				search is to start. This variable will be updated with a value
				that can be used as the start for the next search, skipping the
				token just found.

\returns		The index of the character in \a <b>'str'</b> where the token
				begins, or -1 if no token was found.
*//*==========================================================================*/
ssize_t		 s_strtok_s		(		s_string_t * restrict dst, const s_string_t * restrict str, ssize_t * restrict start, const s_string_t	  * restrict delim, ssize_t delimstart );
/*=========================================================================*//**
\brief			Finds the next token in the s_string \a <b>'str'</b> delimited
				by characters from the C-string  \a <b>'delim'</b>, starting the
				search from the position  \a <b>'start'</b>, and copies it to the
				s_string  \a <b>'dst'</b>.

\param	dst		Pointer to the s_string that will receive the token found.

\param	str		Pointer to the s_string that will be scanned to find the token.

\param	delim	Pointer to the C-string that contains the set of characters to
				be used as delimiters. The set of delimiters can vary from one
				call to another.

\param	start	Pointer to an ssize_t variable that contains the index where the
				search is to start. This variable will be updated with a value
				that can be used as the start for the next search, skipping the
				token just found.

\returns		The index of the character in \a <b>'str'</b> where the token
				begins, or a -1 if no token was found.
*//*==========================================================================*/
ssize_t		 s_strtok_sc	(		s_string_t * restrict dst, const s_string_t * restrict str, ssize_t * restrict start, const char	  * restrict delim );
/*=========================================================================*//**
\brief			Finds the next token in the s_string \a <b>'str'</b> delimited by
				characters from the s_string  \a <b>'delim'</b>, starting the search from
				the position  \a <b>'start'</b>, and creates a new dynamically allocated
				s_string object with the token just found.

\param	str		Pointer to the s_string that will be scanned to find the token.

\param	delim	Pointer to the s_string that contains the set of characters to
				be used as delimiters. The set of delimiters can vary from one
				call to another.

\param	start	Pointer to an ssize_t variable that contains the index where the
				search is to start. This variable will be updated with a value
				that can be used as the start for the next search, skipping the
				token just found.

\returns		A pointer to the new s_string object that contains the token
				that has just been found.
*//*==========================================================================*/
s_string_t	*s_strtok_m		( const s_string_t * restrict str, ssize_t * restrict start, const s_string_t * restrict delim, ssize_t delimstart );
/*=========================================================================*//**
\brief			Finds the next token in the s_string \a <b>'str'</b> delimited by
				characters from the C-string  \a <b>'delim'</b>, starting the search from
				the position  \a <b>'start'</b>, and creates a new dynamically allocated
				s_string object with the token just found.

\param	str		Pointer to the s_string that will be scanned to find the token.

\param	delim	Pointer to the C-string that contains the set of characters to
				be used as delimiters. The set of delimiters can vary from one
				call to another.

\param	start	Pointer to an ssize_t variable that contains the index where the
				search is to start. This variable will be updated with a value
				that can be used as the start for the next search, skipping the
				token just found.

\returns		A pointer to the new s_string object that contains the token
				that has just been found.
*//*==========================================================================*/
s_string_t	*s_strtok_mc	( const s_string_t * restrict str, ssize_t * restrict start, const char		  * restrict delim );
/*=========================================================================*//**
\brief			Creates in the heap a new dynamically allocated s_string object
				and copies to it the character sequence from the s_string  \a <b>'src'</b>
				located between indexes \a <b>'start'</b> and  \a <b>'end'</b>, inclusive.

\param	src		Pointer to the s_string that will be duplicated.

\param	start	The index of the first character from \a <b>'src'</b> that will be copied
				to the new s_string.

\param	end		The index of the last character from \a <b>'src'</b> that will be copied
				to the new s_string.

\returns		A pointer to a new, dynamically allocated s_string object that
				contains a copy of the character sequence from the s_string  \a
				<b>'src'</b>. The new object must be freed with 'free' when not in use
				anymore.
*//*==========================================================================*/
s_string_t  *s_extract_me   ( const s_string_t * restrict src, ssize_t start, ssize_t end );
/*=========================================================================*//**
\brief			Creates in the heap a new dynamically allocated s_string object
				and copies to it the character sequence from the C-string  \a <b>'src'</b>
				located between indexes \a <b>'start'</b> and  \a <b>'end'</b>, inclusive.

\param	src		Pointer to the C-string that will be duplicated.

\param	start	The index of the first character from \a <b>'src'</b> that will be copied
				to the new s_string.

\param	end		The index of the last character from \a <b>'src'</b> that will be copied
				to the new s_string.

\returns		A pointer to a new, dynamically allocated s_string object that
				contains a copy of the character sequence from the C-string  \a
				<b>'src'</b>. The new object must be freed with 'free' when not in use
				anymore.
*//*==========================================================================*/
s_string_t  *s_extract_mec  ( const char	   * restrict src, ssize_t start, ssize_t end );
/*=========================================================================*//**
\brief			Creates in the heap a new dynamically allocated s_string object
				and copies to it the character sequence from the s_string  \a
				<b>'src'</b> starting from index \a <b>'start'</b> and with length  \a <b>'len'</b>.

\param	src		Pointer to the s_string that will be duplicated.

\param	start	The index of the first character from \a <b>'src'</b> that will be copied
				to the new s_string.

\param	len		The length of the character sequence from \a <b>'src'</b> that will be
				copied to the new s_string.

\returns		A pointer to a new, dynamically allocated s_string object that
				contains a copy of the character sequence from the s_string  \a
				<b>'src'</b>. The new object must be freed with 'free' when not in use
				anymore.
*//*==========================================================================*/
s_string_t  *s_extract_ml   ( const s_string_t * restrict src, ssize_t start, ssize_t len );
/*=========================================================================*//**
\brief			Creates in the heap a new dynamically allocated s_string object
				and copies to it the character sequence of length \a <b>'len'</b> from
				the C-string  \a <b>'src'</b>.

\param	src		Pointer to the C-string that will be duplicated.

\param	start	The index of the first character from \a <b>'src'</b> that will be copied
				to the new s_string.

\param	len		The length of the character sequence from \a <b>'src'</b> that will be
				copied to the new s_string.

\returns		A pointer to a new, dynamically allocated s_string object that
				contains a copy of the character sequence from the C-string  \a
				<b>'src'</b>. The new object must be freed with 'free' when not in use
				anymore.
*//*==========================================================================*/
s_string_t  *s_extract_mlc  ( const char	   * restrict src, ssize_t start, ssize_t len );
/*=========================================================================*//**
\brief			Extracts a sequence of characters from the s_string  \a <b>'src'</b>
				located between indexes \a <b>'start'</b> and  \a <b>'end'</b>, inclusive, and
				copies it to s_string  \a <b>'dst'</b>. The original content of \a <b>'dst'</b> is
				lost. If \a <b>'dst'</b> cannot hold all the characters, only the
				characters that will fit in \a <b>'dst'</b> will be copied.

\param	dst		Pointer to the s_string that will receive the sequence of
				characters from  \a <b>'src'</b>.

\param	src		Pointer to the s_string that will provide the sequence of
				characters to be copied to  \a <b>'dst'</b>.

\param	start	The index of the first character from \a <b>'src'</b> that will be copied
				to  \a <b>'dst'</b>.

\param	end		The index of the last character from \a <b>'src'</b> that will be copied
				to  \a <b>'dst'</b>.

\returns		The number of characters that were copied to \a <b>'dst'</b> or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_extract_e	(		s_string_t * restrict dst, const s_string_t * restrict src, ssize_t start, ssize_t end );
/*=========================================================================*//**
\brief			Extracts a sequence of characters from the C-string  \a <b>'src'</b>
				located between indexes \a <b>'start'</b> and  \a <b>'end'</b>, inclusive, and
				copies it to s_string  \a <b>'dst'</b>. The original content of \a <b>'dst'</b> is
				lost. If \a <b>'dst'</b> cannot hold all the characters, only the
				characters that will fit in \a <b>'dst'</b> will be copied.

\param	dst		Pointer to the s_string that will receive the sequence of
				characters from  \a <b>'src'</b>.

\param	src		Pointer to the C-string that will provide the sequence of
				characters to be copied to  \a <b>'dst'</b>.

\param	start	The index of the first character from \a <b>'src'</b> that will be copied
				to  \a <b>'dst'</b>.

\param	end		The index of the last character from \a <b>'src'</b> that will be copied
				to  \a <b>'dst'</b>.

\returns		The number of characters that were copied to \a <b>'dst'</b> or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_extract_ec	(		s_string_t * restrict dst, const char		* restrict src, ssize_t start, ssize_t end );
/*=========================================================================*//**
\brief			Extracts a sequence of characters from the s_string  \a <b>'src'</b>
				starting at index \a <b>'start'</b> and with length  \a <b>'len'</b>, and copies it
				to s_string  \a <b>'dst'</b>. The original content of \a <b>'dst'</b> is lost. If
				\a <b>'dst'</b> cannot hold all the characters, only the characters that
				will fit in \a <b>'dst'</b> will be copied.

\param	dst		Pointer to the s_string that will receive the sequence of
				characters from  \a <b>'src'</b>.

\param	src		Pointer to the s_string that will provide the sequence of
				characters to be copied to  \a <b>'dst'</b>.

\param	start	The index of the first character from \a <b>'src'</b> that will be copied
				to  \a <b>'dst'</b>.

\param	len		The length of the character sequence from \a <b>'src'</b> that will be
				copied to  \a <b>'dst'</b>.

\returns		The number of characters that were copied to \a <b>'dst'</b> or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_extract_l	(		s_string_t * restrict dst, const s_string_t * restrict src, ssize_t start, ssize_t len );
ssize_t		 s_extract_lc	(		s_string_t * restrict dst, const char		* restrict src, ssize_t start, ssize_t len );
/*=========================================================================*//**
\brief			Replaces a sequence of characters of s_string  \a <b>'dst'</b>, located
				between indexes \a <b>'start'</b> and \a <b>'end'</b> with characters obtained from
				the s_string \a <b>'src'</b> starting at index  \a <b>'srcstart'</b>. If there are
				not enough characters in  \a <b>'src'</b>, only the characters available
				will be copied. Characters beyond the current length of  \a <b>'dst'</b>
				can be changed and will make the string to grow, but it will not
				grow beyond its maximum length.

\param	dst		Pointer to the s_string that will receive the sequence of
				characters from  \a <b>'src'</b>.

\param	start	The index of the first character in \a <b>'dst'</b> that will be replaced
				by the characters from  \a <b>'src'</b>. If \a <b>'start'</b> is negative it is
				counted from the end towards the beginning. -1 maps to the last
				character of the string.

\param	end		The index of the last character in \a <b>'dst'</b> that will be replaced
				by the characters from  \a <b>'src'</b>. If \a <b>'end'</b> is negative it is
				counted from the end towards the beginning. -1 maps to the last
				character of the string.

\param	src		Pointer to the s_string that will provide the sequence of
				characters to be copied to  \a <b>'dst'</b>.

\param	srcstart	The index of the first character of \a <b>'src'</b> that will be copied
				to  \a <b>'dst'</b>. If \a <b>'srcstart'</b> is negative it is counted from the end
				towards the beginning. -1 maps to the last character of the string.

\param	filler  If \a <b>'filler'</b> is '\0', characters that would come from nonexistent
				indexes in \a <b>'src'</b> (i.e. before its start if \a <b>'srcstart'</b> is negative
				and its modulus is greater than \a <b>'src'</b> length or after the end if
				\a <b>'srcend'</b> is greater than \a <b>'src'</b> length) will not be changed,
				otherwise those characters will be replaced with  \a <b>'filler'</b>. Also,
				if \a <b>'filler'</b> is not '\0', \a <b>'dststart'</b> can be beyond the current
				length of \a <b>'dst'</b> and the gap between \a <b>'dst'</b> length and  \a <b>'dststart'</b>
				will be filled with  \a <b>'filler'</b>, otherwise this type of operation is
				not allowed and the string will not be changed.

\returns		The number of characters of \a <b>'dst'</b> that were changed or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_replace_e	(		s_string_t * restrict dst, ssize_t start, ssize_t end, const s_string_t * restrict src, ssize_t srcstart, int filler );
/*=========================================================================*//**
\brief			Replaces a sequence of characters of the s_string  \a <b>'dst'</b>, located
				between indexes \a <b>'start'</b> and \a <b>'end'</b> with characters obtained from
				the beginning of the C-string  \a <b>'src'</b>. If there are not enough
				characters in  \a <b>'src'</b>, only the characters available will be copied.

\param	dst		Pointer to the s_string that will receive the sequence of
				characters from  \a <b>'src'</b>.

\param	start	The index of the first character in \a <b>'dst'</b> that will be replaced
				by the characters from  \a <b>'src'</b>.

\param	src		Pointer to the C-string that will provide the sequence of
				characters to be copied to  \a <b>'dst'</b>.

\param	srcstart

\param	srcend	The index of the last character in \a <b>'src'</b> that will be copied
				to  \a <b>'dst'</b>

\param	filler  If \a <b>'filler'</b> is '\0', characters that would come from nonexistent
				indexes in \a <b>'src'</b> (i.e. before its start if \a <b>'srcstart'</b> is negative
				and its modulus is greater than \a <b>'src'</b> length or after the end if
				\a <b>'srcend'</b> is greater than \a <b>'src'</b> length) will not be changed,
				otherwise those characters will be replaced with  \a <b>'filler'</b>. Also,
				if \a <b>'filler'</b> is not '\0', \a <b>'dststart'</b> can be beyond the current
				length of \a <b>'dst'</b> and the gap between \a <b>'dst'</b> length and  \a <b>'dststart'</b>
				will be filled with  \a <b>'filler'</b>, otherwise this type of operation is
				not allowed and the string will not be changed.

\returns		The number of characters of \a <b>'dst'</b> that were changed or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_replace_ec	(		s_string_t * restrict dst, ssize_t start, ssize_t end, const char		* restrict src, int filler );
/*=========================================================================*//**
\brief			Replaces a sequence of characters of the s_string  \a <b>'dst'</b>, starting
				at index \a <b>'start'</b> and with length \a <b>'len'</b> with characters obtained
				from the beginning of the s_string  \a <b>'src'</b>. If there are not enough
				characters in  \a <b>'src'</b>, only the characters available will be copied.

\param	dst		Pointer to the s_string that will receive the sequence of
				characters from  \a <b>'src'</b>.

\param	start	The index of the first character in \a <b>'dst'</b> that will be replaced
				by the characters from  \a <b>'src'</b>.

\param	len		The length of the character sequence from \a <b>'src'</b> that will be
				copied to  \a <b>'dst'</b>.

\param	src		Pointer to the s_string that will provide the sequence of
				characters to be copied to  \a <b>'dst'</b>.

\param	srcstart

\param	filler  If \a <b>'filler'</b> is '\0', characters that would come from nonexistent
				indexes in \a <b>'src'</b> (i.e. before its start if \a <b>'srcstart'</b> is negative
				and its modulus is greater than \a <b>'src'</b> length or after the end if
				\a <b>'srcend'</b> is greater than \a <b>'src'</b> length) will not be changed,
				otherwise those characters will be replaced with  \a <b>'filler'</b>. Also,
				if \a <b>'filler'</b> is not '\0', \a <b>'dststart'</b> can be beyond the current
				length of \a <b>'dst'</b> and the gap between \a <b>'dst'</b> length and  \a <b>'dststart'</b>
				will be filled with  \a <b>'filler'</b>, otherwise this type of operation is
				not allowed and the string will not be changed.

\returns		The number of characters of \a <b>'dst'</b> that were changed or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_replace_l	(		s_string_t * restrict dst, ssize_t start, ssize_t len, const s_string_t * restrict src, ssize_t srcstart, int filler );
/*=========================================================================*//**
\brief			Replaces a sequence of characters of the s_string  \a <b>'dst'</b>, starting
				at index \a <b>'start'</b> and with length \a <b>'len'</b> with characters obtained
				from the beginning of the C-string  \a <b>'src'</b>. If there are not enough
				characters in  \a <b>'src'</b>, only the characters available will be
				copied.

\param	dst		Pointer to the s_string that will receive the sequence of
				characters from  \a <b>'src'</b>.

\param	start	The index of the first character in \a <b>'dst'</b> that will be replaced
				by the characters from  \a <b>'src'</b>.

\param	len		The length of the character sequence from \a <b>'src'</b> that will be
				copied to  \a <b>'dst'</b>.

\param	src		Pointer to the C-string that will provide the sequence of
				characters to be copied to  \a <b>'dst'</b>.

\param	filler  If \a <b>'filler'</b> is '\0', characters that would come from nonexistent
				indexes in \a <b>'src'</b> (i.e. before its start if \a <b>'srcstart'</b> is negative
				and its modulus is greater than \a <b>'src'</b> length or after the end if
				\a <b>'srcend'</b> is greater than \a <b>'src'</b> length) will not be changed,
				otherwise those characters will be replaced with  \a <b>'filler'</b>. Also,
				if \a <b>'filler'</b> is not '\0', \a <b>'dststart'</b> can be beyond the current
				length of \a <b>'dst'</b> and the gap between \a <b>'dst'</b> length and  \a <b>'dststart'</b>
				will be filled with  \a <b>'filler'</b>, otherwise this type of operation is
				not allowed and the string will not be changed.

\returns		The number of characters that were copied to \a <b>'dst'</b> or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_replace_lc	(		s_string_t * restrict dst, ssize_t start, ssize_t len, const char		* restrict src, int filler );
/*=========================================================================*//**
\brief			Converts uppercase letters from a portion of an s_string to
				lowercase.

				Converts uppercase letters from s_string \a <b>'str'</b> between indexes
				\a <b>'start'</b> and \a <b>'end'</b> inclusive, to lowercase.

\param	str		Pointer to the s_string that will have its letters converted to
				lowercase.

\param	start	The index of the first character of the sequence in \a <b>'str'</b> that
				will be converted.

\param	end		The index of the last character of the sequence in \a <b>'str'</b> that
				will be converted.

\returns		The number of characters that were converted or a negative value
				in case of error.
*//*==========================================================================*/
ssize_t		 s_strlwr_e		(		s_string_t * restrict str, ssize_t start, ssize_t end );
/*=========================================================================*//**
\brief			Converts uppercase letters from a portion of an s_string to
				lowercase.

				Converts

\param	str		Pointer to the s_string that will have its letters converted to
				lowercase.

\param	start	The index of the first character of the sequence in \a <b>'str'</b> that
				will be converted.

\param	len		The length of the sequence in \a <b>'str'</b> that will be converted.

\returns		The number of characters that were converted or a negative value
				in case of error.
*//*==========================================================================*/
ssize_t		 s_strlwr_l		(		s_string_t * restrict str, ssize_t start, ssize_t len );
/*=========================================================================*//**
\brief			Converts all uppercase letters from an s_string to lowercase.

\param	str		Pointer to the s_string that will have its letters converted to
				lowercase.

\returns		The number of characters that were converted or a negative value
				in case of error.
*//*==========================================================================*/
#define s_strlwr(s) s_strlwr_e( (s), 0, -1 )
/*=========================================================================*//**
\brief			Converts lowercase letters from a portion of an s_string to
				uppercase.

				Converts

\param	str		Pointer to the s_string that will have its letters converted to
				uppercase.

\param	start	The index of the first character of the sequence in \a <b>'str'</b> that
				will be converted.

\param	end		The index of the last character of the sequence in \a <b>'str'</b> that
				will be converted.

\returns		The number of characters that were converted or a negative value
				in case of error.
*//*==========================================================================*/
ssize_t		 s_strupr_e		(		s_string_t * restrict str, ssize_t start, ssize_t end );
/*=========================================================================*//**
\brief			Converts lowercase letters from a portion of an s_string to
				uppercase.

				Converts

\param	str		Pointer to the s_string that will have its letters converted to
				uppercase.

\param	start	The index of the first character of the sequence in \a <b>'str'</b> that
				will be converted.

\param	len		The length of the sequence in \a <b>'str'</b> that will be converted.

\returns		The number of characters that were converted or a negative value
				in case of error.
*//*==========================================================================*/
ssize_t		 s_strupr_l		(		s_string_t * restrict str, ssize_t start, ssize_t len );
/*=========================================================================*//**
\brief			Converts all lowercase letters from an s_string to uppercase.

\param	str		Pointer to the s_string that will have its letters converted to
				uppercase.

\returns		The number of characters that were converted or a negative value
				in case of error.
*//*==========================================================================*/
#define s_strupr(str) s_strupr_e( (s), 0, -1 )
/*=========================================================================*//**
\brief			Trims characters from left to right.

				Deletes a contiguous sequence of characters from the s_string
				'str', starting at index 'start' towards the right, that belong
				to the set defined by the s_string 'delim'. It stops at the first
				character that does not belong to 'delim'.

\param	str		Pointer to the s_string that will be trimmed.

\param	start	The index in \a <b>'str'</b> to start the deletion.

\param	delim	s_string with the set of characters that are to be searched and
				deleted from  \a <b>'str'</b>. If \a <b>'delim'</b> is NULL, the characters to be
				deleted are those recognized by the function  \a <b>'isspace'</b>.

\param	delimstart Index of the first character of \a <b>'delim'</b> that belongs to the set.

\returns		The number of characters of \a <b>'str'</b> that were deleted or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_ltrim_s		(		s_string_t * restrict str, ssize_t start, const s_string_t * restrict delim, ssize_t delimstart );
/*=========================================================================*//**
\brief			Trims characters from left to right.

				Deletes a contiguous sequence of characters from the s_string
				'str', starting at index 'start' towards the right, that belong
				to the set defined by the C-string 'delim'. It stops at the first
				character that does not belong to 'delim'.

\param	str		Pointer to the s_string that will be trimmed.

\param	start	The index in \a <b>'str'</b> to start the deletion.

\param	delim	C-string with the set of characters that are to be searched and
				deleted from  \a <b>'str'</b>. If \a <b>'delim'</b> is NULL, the characters to be
				deleted are those recognized by the function  \a <b>'isspace'</b>.

\returns		The number of characters of \a <b>'str'</b> that were deleted or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_ltrim_c		(		s_string_t * restrict str, ssize_t start, const char	   * restrict delim );
/*=========================================================================*//**
\brief			Trims spaces from the beginning of an s_string.

				Deletes a contiguous sequence of characters from the left of
				s_string 'str' that belong to the set defined by the function
				'isspace'.

\param	str		Pointer to the s_string that will be trimmed.

\returns		The number of characters of \a <b>'str'</b> that were deleted or a
				negative value in case of error.
*//*==========================================================================*/
#define s_ltrim(str) s_ltrim_c( (str), 0, NULL )
/*=========================================================================*//**
\brief			Trims characters from right to left.

				Deletes a contiguous sequence of characters from the s_string
				'str', starting at index 'start' towards the left, that belong
				to the set defined by the s_string 'delim'. It stops at the first
				character that does not belong to 'delim'.

\param	str		Pointer to the s_string that will be trimmed.

\param	start	The index in \a <b>'str'</b> to start the deletion.

\param	delim	s_string with the set of characters that are to be deleted from
				 \a <b>'str'</b>. If \a <b>'delim'</b> is NULL, the characters to be deleted are
				those recognized by the function  \a <b>'isspace'</b>.

\param	delimstart Index of the first character of \a <b>'delim'</b> that belongs to the set.

\returns		The number of characters of \a <b>'str'</b> that were deleted or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_rtrim_s		(		s_string_t * restrict str, ssize_t start, const s_string_t * restrict delim, ssize_t delimstart );
/*=========================================================================*//**
\brief			Trims characters from right to left.

				Deletes a contiguous sequence of characters from the s_string
				'str', starting at index 'start' towards the left, that belong
				to the set defined by the C-string 'delim'. It stops at the first
				character that does not belong to 'delim'.

\param	str		Pointer to the s_string that will be trimmed.

\param	start	The index in \a <b>'str'</b> to start the deletion.

\param	delim	C-string with the set of characters that are to be deleted from
				 \a <b>'str'</b>. If \a <b>'delim'</b> is NULL, the characters to be deleted are
				those recognized by the function  \a <b>'isspace'</b>.

\returns		The number of characters of \a <b>'str'</b> that were deleted or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_rtrim_c		(		s_string_t * restrict str, ssize_t start, const char	   * restrict delim );
/*=========================================================================*//**
\brief			Trims spaces from the end of an s_string.

				Deletes a contiguous sequence of characters from the right of
				s_string 'str' that belong to the set defined by the function
				'isspace'.

\param	str		Pointer to the s_string that will be trimmed.

\returns		The number of characters of \a <b>'str'</b> that were deleted or a
				negative value in case of error.
*//*==========================================================================*/
#define s_rtrim(str) s_rtrim_c( (str), -1, NULL )
/*=========================================================================*//**
\brief			Trims characters from the left and the right, and removes
				duplicated characters from the middle of an s_string.

				Deletes contiguous sequences of characters from the s_string  \a
				<b>'str'</b> that belong to the set defined by s_string  \a <b>'delim'</b>,
				starting at index 'start' towards the right and starting
				at index 'end' towards the left, and also replaces sequences of
				multiple characters in the middle with one single character. If
				\a <b>'replacement'</b> is '\0', the character to be used in the replacement
				is the leftmost character of the sequence, otherwise  \a <b>'replacement'</b>
				will be used.

\param	str		Pointer to the s_string that will be trimmed.

\param	start	The index in \a <b>'str'</b> to start the deletion at the left.

\param	end		The index in \a <b>'str'</b> to start the deletion at the right.

\param	delim	s_string with the set of characters that are to be deleted from
				 \a <b>'str'</b>. If \a <b>'delim'</b> is NULL, the characters to be deleted are
				those recognized by the function  \a <b>'isspace'</b>.

\param	delimstart Index of the first character of \a <b>'delim'</b> that belongs to the set.

\param	replacement Character to replace contiguous sequences of characters that
				belong to the set defined by  \a <b>'delim'</b>. If \a <b>'replacement'</b> is
				'\0', then the first character of each sequence will be kept,
				otherwise \a <b>'replacement'</b> will be used.

\returns		The number of characters of \a <b>'str'</b> that were deleted or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_alltrim_e	(		s_string_t * restrict str, ssize_t start, ssize_t end, const s_string_t * restrict delim, ssize_t delimstart, int replacement );
/*=========================================================================*//**
\brief			Trims characters from the left and the right, and removes
				duplicated characters from the middle of an s_string.

				Deletes contiguous sequences of characters from the s_string  \a
				<b>'str'</b> that belong to the set defined by C-string  \a <b>'delim'</b>,
				starting at index 'start' towards the right and starting
				at index 'end' towards the left, and also replaces sequences of
				multiple characters in the middle with one single character. If
				\a <b>'replacement'</b> is '\0', the character to be used in the replacement
				is the leftmost character of the sequence, otherwise  \a <b>'replacement'</b>
				will be used.

\param	str		Pointer to the s_string that will be trimmed.

\param	start	The index in \a <b>'str'</b> to start the deletion at the left.

\param	end		The index in \a <b>'str'</b> to start the deletion at the right.

\param	delim	C-string with the set of characters that are to be deleted from
				 \a <b>'str'</b>. If \a <b>'delim'</b> is NULL, the characters to be deleted are
				those recognized by the function  \a <b>'isspace'</b>.

\param	replacement Character to replace contiguous sequences of characters that
				belong to the set defined by  \a <b>'delim'</b>. If \a <b>'replacement'</b> is
				'\0', then the first character of each sequence will be kept,
				otherwise \a <b>'replacement'</b> will be used.

\returns		The number of characters of \a <b>'str'</b> that were deleted or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_alltrim_ec	(		s_string_t * restrict str, ssize_t start, ssize_t end, const char		* restrict delim, int replacement );
/*=========================================================================*//**
\brief			Removes all spaces from the left and the right, and duplicated
				spaces from the middle of an s_string.

				Removes all spaces from the left and the right, and duplicated
				spaces from the middle of s_string  \a <b>'str'</b>. The characters to
				be deleted are those recognized by the function  \a <b>'isspace'</b>.

\param	str		Pointer to the s_string that will be trimmed.

\returns		The number of characters of \a <b>'str'</b> that were deleted or a
				negative value in case of error.
*//*==========================================================================*/
#define s_alltrim(s)		s_alltrim_ec( (s), 0, -1, NULL, ' ' );
/*=========================================================================*//**
\brief			Trims characters from the left and the right, and removes
				duplicated characters from the middle of an s_string.

				Deletes contiguous sequences of characters from the s_string  \a
				<b>'str'</b> that belong to the set defined by s_string  \a <b>'delim'</b>,
				starting from the beginning towards the right and starting from
				the end towards the left, and also replaces sequences of multiple
				characters in the middle with one single character. The character
				to be used in the replacement is the leftmost character of the
				sequence.

\param	str		Pointer to the s_string that will be trimmed.

\param	delim	s_string with the set of characters that are to be deleted from
				 \a <b>'str'</b>. If \a <b>'delim'</b> is NULL, the characters to be deleted are
				those recognized by the function  \a <b>'isspace'</b>.

\returns		The number of characters of \a <b>'str'</b> that were deleted or a
				negative value in case of error.
*//*==========================================================================*/
#define s_alltrim_s(s,d)	s_alltrim_e( (s), 0, -1, (d), 0, '\0' );
/*=========================================================================*//**
\brief			Trims characters from the left and the right, and removes
				duplicated characters from the middle of an s_string.

				Deletes contiguous sequences of characters from the s_string  \a
				<b>'str'</b> that belong to the set defined by C-string  \a <b>'delim'</b>,
				starting from the beginning towards the right and starting from
				the end towards the left, and also replaces sequences of multiple
				characters in the middle with one single character. The character
				to be used in the replacement is the leftmost character of the
				sequence.

\param	str		Pointer to the s_string that will be trimmed.

\param	delim	C-string with the set of characters that are to be deleted from
				 \a <b>'str'</b>. If \a <b>'delim'</b> is NULL, the characters to be deleted are
				those recognized by the function  \a <b>'isspace'</b>.

\returns		The number of characters of \a <b>'str'</b> that were deleted or a
				negative value in case of error.
*//*==========================================================================*/
#define s_alltrim_c(s,d)	s_alltrim_ec( (s), 0, -1, (d), '\0' );
/*=========================================================================*//**
\brief			Removes characters of an s_string.

				Removes all characters from the s_string \a <b>'str'</b> that belong to
				the set defined by s_string  \a <b>'delim'</b>,	between index 'start' and
				 \a <b>'end'</b>, inclusive.

\param	str		Pointer to the s_string that will have characters removed.

\param	start	The index in \a <b>'str'</b> of the first character of the segment that
				will have its characters removed.

\param	end		The index in \a <b>'str'</b> of the last character of the segment that
				will have its characters removed.

\param	delim	s_string with the set of characters that are to be removed from
				 \a <b>'str'</b>. If \a <b>'delim'</b> is NULL, the characters to be removed are
				those recognized by the function  \a <b>'isspace'</b>.

\param	delimstart Index of the first character of \a <b>'delim'</b> that belongs to the set.

\returns		The number of characters of \a <b>'str'</b> that were removed or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_remove_e		(		s_string_t * restrict str, ssize_t start, ssize_t end, const s_string_t * restrict delim, ssize_t delimstart );
/*=========================================================================*//**
\brief			Removes characters of an s_string.

				Removes all characters from the s_string \a <b>'str'</b> that belong to
				the set defined by s_string  \a <b>'delim'</b>,	between index 'start' and
				 \a <b>'end'</b>, inclusive.

\param	str		Pointer to the s_string that will have characters removed.

\param	start	The index in \a <b>'str'</b> of the first character of the segment that
				will have its characters removed.

\param	end		The index in \a <b>'str'</b> of the last character of the segment that
				will have its characters removed.

\param	delim	s_string with the set of characters that are to be removed from
				 \a <b>'str'</b>. If \a <b>'delim'</b> is NULL, the characters to be removed are
				those recognized by the function  \a <b>'isspace'</b>.

\param	delimstart Index of the first character of \a <b>'delim'</b> that belongs to the set.

\returns		The number of characters of \a <b>'str'</b> that were removed or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_remove_ec	(		s_string_t * restrict str, ssize_t start, ssize_t end, const char		* restrict delim );
/*=========================================================================*//**
\brief			Extracts a sequence of characters from one s_string and inserts
				it in another s_string.

				Extracts a sequence of characters from s_string  \a <b>'src'</b>, between
				indexes \a <b>'srcstart'</b> and \a <b>'srcend'</b> inclusive, and inserts it
				into the s_string  \a <b>'dst'</b>, starting at index  \a <b>'dststart'</b>. If
				there are not enough characters in \a <b>'src'</b> from \a <b>'srcstart'</b> to
				its end, only the characters available will be copied. If there is
				no room in \a <b>'dst'</b> from \a <b>'dststart'</b> to its maximum length, the
				extra characters will be ignored.

\param	dst		Pointer to the s_string that will receive the sequence of
				characters from  \a <b>'src'</b>.

\param	dststart The index of the character in \a <b>'dst'</b> where the characters from
				\a <b>'src'</b> will be inserted.

\param	src		Pointer to the s_string that will provide the sequence of
				characters to be copied to  \a <b>'dst'</b>.

\param	srcstart The index of the first character in \a <b>'src'</b> that will be inserted
				in  \a <b>'dst'</b>.

\param	srcend	The index of the last character in \a <b>'src'</b> that will be inserted
				in  \a <b>'dst'</b>.

\param	filler  If \a <b>'filler'</b> is '\0', characters that would come from nonexistent
				indexes in \a <b>'src'</b> (i.e. before its start if \a <b>'srcstart'</b> is negative
				and its modulus is greater than \a <b>'src'</b> length or after the end if
				\a <b>'srcend'</b> is greater than \a <b>'src'</b> length) will not be changed,
				otherwise those characters will be replaced with  \a <b>'filler'</b>.

\returns		The number of characters of \a <b>'dst'</b> that were changed or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_insert_e		(		s_string_t * restrict dst, ssize_t dststart, const s_string_t * restrict src, ssize_t srcstart, ssize_t srcend, int filler );
/*=========================================================================*//**
\brief			Extracts a sequence of characters from one s_string and inserts
				it in another s_string.

				Extracts a sequence of characters from s_string \a <b>'src'</b> starting
				at index \a <b>'srcstart'</b> and with length \a <b>'len'</b> and inserts it into
				the s_string  \a <b>'dst'</b>, starting at index  \a <b>'dststart'</b>. If there are
				not enough characters in \a <b>'src'</b> from \a <b>'srcstart'</b> to its end, only
				the characters available will be copied. If there is no room in
				\a <b>'dst'</b> from \a <b>'dststart'</b> to its maximum length, the extra
				characters will be ignored.

\param	dst		Pointer to the s_string that will receive the sequence of
				characters from  \a <b>'src'</b>.

\param	dststart The index of the character in \a <b>'dst'</b> where the characters from
				\a <b>'src'</b> will be inserted.

\param	src		Pointer to the s_string that will provide the sequence of
				characters to be copied to  \a <b>'dst'</b>.

\param	srcstart The index of the first character in \a <b>'src'</b> that will be inserted
				in  \a <b>'dst'</b>.

\param	len		The length of the sequence of characters that will be copied
				from \a <b>'src'</b> to  \a <b>'dst'</b>.

\param	filler	If \a <b>'filler'</b> is '\0', characters that would come from inexistent
				indexes in \a <b>'src'</b> (i.e. before the start or after the end) won't
				be changed, otherwise those characters will be replaced with  \a
				<b>'filler'</b>. Also, if \a <b>'filler'</b> is not '\0', \a <b>'start'</b> can be beyond the
				current string length and the gap between the string end and  \a
				<b>'start'</b> will be filled with  \a <b>'filler'</b>, otherwise this type of
				operation is not allowed and the string won't be changed.

\returns		The number of characters of \a <b>'dst'</b> that were changed or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_insert_l		(		s_string_t * restrict dst, ssize_t dststart, const s_string_t * restrict src, ssize_t srcstart, ssize_t len, int filler );
/*=========================================================================*//**
\brief			Extracts a sequence of characters from a C-string and inserts it
				in an s_string.

				Extracts a sequence of characters of length \a <b>'len'</b> from C-string
				 \a <b>'src'</b>, and inserts it into the s_string  \a <b>'dst'</b>, starting at
				index  \a <b>'dststart'</b>. If there are not enough characters in  \a <b>'src'</b>,
				only the characters available will be copied. If there is no room
				in \a <b>'dst'</b> from \a <b>'dststart'</b> to its maximum length, the extra
				characters will be ignored.

\param	dst		Pointer to the s_string that will receive the sequence of
				characters from  \a <b>'src'</b>.

\param	dststart The index of the first character in \a <b>'dst'</b> that will be replaced
				by the characters from  \a <b>'src'</b>.

\param	src		Pointer to the C-string that will provide the sequence of
				characters to be copied to  \a <b>'dst'</b>.

\param	len		The length of the sequence of characters that will be copied
				from \a <b>'src'</b> to  \a <b>'dst'</b>.

\param	filler   Character used to fill any extra space created by inserting
				characters beyond the current length of the string.

\returns		The number of characters that were copied to \a <b>'dst'</b> or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_insert_lc	(		s_string_t * restrict dst, ssize_t dststart, const char		  * restrict src, size_t len, int filler );
/*=========================================================================*//**
\brief			Fills a portion of an s_string with a character.

				Fills a portion of s_string \a <b>'dst'</b> starting at index  \a <b>'start'</b>
				and with length \a <b>'len'</b> with the character in  \a <b>'filler'</b>.

\param	dst		Pointer to the s_string that will be filled with character  \a
				<b>'filler'</b>.

\param	dststart The index of the first character in \a <b>'dst'</b> that will be changed.
				if \a <b>'start'</b> is negative, it is counted from the current end of
				the string towards the beginning. -1 maps to the last character
				of the string. If \a <b>'start'</b> is beyond the current end of the
				string, additional characters from \a <b>'filler'</b> will be inserted
				between the end of the string and \a <b>'start'</b> to fill the gap.

\param	len		The length of the sequence of characters that will be changed.
				If \a <b>'len'</b> is negative, it is counted back from the maximum length
				that the string can hold. -1 means that the string will be filled
				to its maximum allowed length.

\param	filler	Character used to fill the string.

\returns		The number of characters that were changed in \a <b>'dst'</b> or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_fill_l		(		s_string_t * restrict dst, ssize_t dststart, ssize_t len, int filler );
/*=========================================================================*//**
\brief			Fills a portion of an s_string with repetitions of a portion of
				another s_string.

				Fills a portion of s_string \a <b>'dst'</b> starting at index  \a <b>'dststart'</b>
				and with length \a <b>'len'</b> with a segment of s_string  \a <b>'src'</b>
				starting at index  \a <b>'srcstart'</b>. The segment from \a <b>'src'</b> will
				bre repeated as many times as needed, and the last repetition
				may be incomplete.

\param	dst		Pointer to the s_string that will be filled with characters from
				 \a <b>'src'</b>.

\param	dststart The index of the first character in \a <b>'dst'</b> that will be changed.
				if \a <b>'start'</b> is negative, it is counted from the current end of
				the string towards the beginning. -1 maps to the last character
				of the string. If \a <b>'start'</b> is beyond the current end of the
				string, additional characters from \a <b>'src'</b> will be inserted
				between the end of the string and \a <b>'start'</b> to fill the gap.

\param	len		The length of the sequence of characters that will be changed.
				If \a <b>'len'</b> is negative, it is counted back from the maximum length
				that the string can hold. -1 means that the string will be filled
				to its maximum allowed length.

\param	src		s_string that will provide the characters to fill  \a <b>'dst'</b>.

\param	srcstart Index of the first character of \a <b>'src'</b> that will be used to
				fill  \a <b>'dst'</b>.

\returns		The number of characters that were changed in \a <b>'dst'</b> or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_fill_ls		(		s_string_t * restrict dst, ssize_t dststart, ssize_t len, const s_string_t * restrict src, ssize_t srcstart );
/*=========================================================================*//**
\brief			Fills a portion of an s_string with repetitions of the contents
				of another C-string.

				Fills a portion of s_string \a <b>'dst'</b> starting at index  \a <b>'dststart'</b>
				and with length \a <b>'len'</b> with the contents of C-string  \a <b>'src'</b>.
				The contents of \a <b>'src'</b> will be repeated as many times as needed,
				and the last repetition may be incomplete.

\param	dst		Pointer to the s_string that will be filled with characters from
				 \a <b>'src'</b>.

\param	dststart The index of the first character in \a <b>'dst'</b> that will be changed.
				if \a <b>'start'</b> is negative, it is counted from the current end of
				the string towards the beginning. -1 maps to the last character
				of the string. If \a <b>'start'</b> is beyond the current end of the
				string, additional characters from \a <b>'src'</b> will be inserted
				between the end of the string and \a <b>'start'</b> to fill the gap.

\param	len		The length of the sequence of characters that will be changed.
				If \a <b>'len'</b> is negative, it is counted back from the maximum length
				that the string can hold. -1 means that the string will be filled
				to its maximum allowed length.

\param	src		s_string that will provide the characters to fill  \a <b>'dst'</b>.

\returns		The number of characters that were changed in \a <b>'dst'</b> or a
				negative value in case of error.
*//*==========================================================================*/
ssize_t		 s_fill_lc		(		s_string_t * restrict dst, ssize_t dststart, ssize_t len, const char * restrict src );
/*============================================================================*/
s_string_t	*s_newstring_d	( ssize_t len );
int			s_deletestring	(		s_string_t *str );
/*=========================================================================*//**
\brief			Creates in the heap a dynamically allocated copy of the portion
				of s_string \a <b>'src'</b> starting at index  \a <b>'start'</b>.

\param	src		Pointer to the s_string that will be duplicated.

\param	srcstart Index of the first character of the portion of \a <b>'src'</b> that will
				be duplicated.

\returns		A pointer to a new, dynamically allocated s_string object that
				contains a copy of the characters from the s_string  \a <b>'src'</b>. The
				new object must be freed with 'free' when not in use anymore.
				If \a <b>'src'</b> is NULL or it is empty or \a <b>'start'</b> is beyond  \a
				<b>'src'</b> length or some error occurs, \a <b>'s_strdup'</b> will return NULL.
*//*==========================================================================*/
s_string_t  *s_strdup		( const s_string_t * restrict str, ssize_t srcstart );
/*=========================================================================*//**
\brief			Creates in the heap a dynamically allocated copy of the C-string
				 \a <b>'str'</b>.

\param	str		Pointer to the C-string that will be duplicated.

\returns		A pointer to a new, dynamically allocated s_string object that
				contains a copy of the characters from the C-string  \a <b>'str'</b>. The
				new object must be freed with 'free' when not in use anymore.
				If \a <b>'str'</b> is NULL or it is empty or some error occurs,  \a
				<b>'s_strdup_c'</b> will return NULL.
*//*==========================================================================*/
s_string_t  *s_strdup_c		( const char	   * restrict str );
/*=========================================================================*//**
\brief			Creates in the heap a dynamically allocated s_string object
				capable of holding at most the lesser of \a <b>'len'</b> and the length
				of \a <b>'str'</b> minus  \a <b>'start'</b>, and copies that amount of characters
				from \a <b>'str'</b> to it.

\param	str		Pointer to the s_string that will be duplicated.

\param	start	The index of the first character of \a <b>'str'</b> to be copied to the
				new object.

\param	len		The maximum number of characters that the new s_string will be
				able to hold in case \a <b>'str'</b> is longer. In case \a <b>'str'</b> is
				shorter than  \a <b>'len'</b>, then the length of \a <b>'str'</b> will prevail.

\returns		A pointer to a new, dynamically allocated s_string object that
				contains a copy of the characters from the s_string  \a <b>'str'</b>. The
				new object must be freed with 'free' when not in use anymore.
				If \a <b>'str'</b> is NULL or it is empty or \a <b>'start'</b> is beyond  \a
				<b>'str'</b> length or \a <b>'len'</b> is zero, or some error occurs,  \a
				<b>'s_strldup'</b> will return NULL.
*//*==========================================================================*/
s_string_t  *s_strldup		( const s_string_t * restrict str, ssize_t start, ssize_t len );
/*=========================================================================*//**
\brief			Creates in the heap a dynamically allocated s_string object
				capable of holding at most the lesser of \a <b>'len'</b> and the
				length of  \a <b>'str'</b>, and copies that amount of characters from  \a
				<b>'str'</b> to it.

\param	str		Pointer to the s_string that will be duplicated.

\param	len		The maximum number of characters that the new s_string will be
				able to hold in case \a <b>'str'</b> is longer. In case \a <b>'str'</b> is
				shorter than  \a <b>'len'</b>, then the length of \a <b>'str'</b> will prevail.

\returns		A pointer to a new, dynamically allocated s_string object that
				contains a copy of the characters from the C-string  \a <b>'str'</b>. The
				new object must be freed with 'free' when not in use anymore.
				If \a <b>'str'</b> is NULL or it is empty or \a <b>'len'</b> is zero or some
				error occurs, \a <b>'s_strldup_c'</b> will return NULL.
*//*==========================================================================*/
s_string_t  *s_strldup_c	( const char	   * restrict str, ssize_t len );
/*=========================================================================*//**
\brief			Creates in the heap a dynamically allocated s_string object
				capable of holding at most the greater between \a <b>'len'</b> and the
				length of \a <b>'str'</b> minus  \a <b>'start'</b>, and copies all the characters
				from \a <b>'str'</b> starting at index \a <b>'start'</b> to it.

\param	str		Pointer to the s_string that will be duplicated.

\param	start	The index of the first character of \a <b>'str'</b> to be copied to the
				new object.

\param	len		The minimum number of characters that the new s_string will be
				able to hold in case \a <b>'str'</b> is shorter. In case \a <b>'str'</b> is
				longer than  \a <b>'len'</b>, then the length of \a <b>'str'</b> will prevail.

\returns		A pointer to a new, dynamically allocated s_string object that
				contains a copy of the characters from the s_string  \a <b>'str'</b>. The
				new object must be freed with 'free' when not in use anymore.
				If \a <b>'str'</b> is NULL or it is empty and \a <b>'len'</b> is zero or  \a
				<b>'start'</b> is beyond \a <b>'str'</b> length or \a <b>'len'</b> is zero, or some error occurs,  \a
				<b>'s_strndup'</b> will return NULL.
*//*==========================================================================*/
s_string_t  *s_strndup		( const s_string_t * restrict str, ssize_t start, ssize_t len );
/*=========================================================================*//**
\brief			Creates in the heap a dynamically allocated s_string object
				capable of holding at most the greater between \a <b>'len'</b> and the
				length of  \a <b>'str'</b>, and copies all the characters from \a <b>'str'</b> to
				it.

\param	str		Pointer to the C-string that will be duplicated.

\param	len		The minimum number of characters that the new s_string will be
				able to hold in case \a <b>'str'</b> is shorter. In case \a <b>'str'</b> is
				longer than  \a <b>'len'</b>, then the length of \a <b>'str'</b> will prevail.

\returns		A pointer to a new, dynamically allocated s_string object that
				contains a copy of the characters from the C-string  \a <b>'str'</b>. The
				new object must be freed with 'free' when not in use anymore.
				If \a <b>'str'</b> is NULL or it is empty and \a <b>'len'</b> is zero or some
				error occurs, \a <b>'s_strndup_c'</b> will return NULL.
*//*==========================================================================*/
s_string_t  *s_strndup_c	( const char	   * restrict str, ssize_t len );
/*=========================================================================*//**
\brief			Formats a series of characters and values and stores the result
				in the s_string  \a <b>'dst'</b>.

\param	dst		Pointer to the s_string that will receive the result.

\param	dststart is the index in \a <b>'dst'</b> at which the result will begin to be
				stored. If \a <b>'dststart'</b> is negative, it is counted backwards
				from one character after the current end of  \a <b>'dst'</b>. -1 will
				make the result be appended to the original contents of  \a <b>'dst'</b>.

\param	filler	Character to be used to fill the gap between the current end of
				\a <b>'dst'</b> and  \a <b>'dststart'</b>, in case \a <b>'dststart'</b> is beyond the
				current end of  \a <b>'dst'</b>. If \a <b>'filler'</b> is '\0' and  \a <b>'dststart'</b>
				is beyond the end of  \a <b>'dst'</b>, \a <b>'s_sprintf'</b> will not produce
				a result and will not change  \a <b>'dst'</b>.

\param	fmt		s_string with the formatting string following the same rules of
				'*printf' functions.

\param	fmtstart Index in \a <b>'fmt'</b> where the effective formatting wil start.

\param	...		Optional parameters with values to be formatted.

\returns		The number of characters stored in \a <b>'dst'</b> or a negative number
				in case of error. \a <b>'s_sprintf_c'</b> will not store in  \a <b>'dst'</b>
				more characters than it can hold.
*//*==========================================================================*/
int			 s_sprintf		(		s_string_t * restrict dst, ssize_t dststart, int filler,				 const s_string_t * restrict fmt, ssize_t fmtstart, ... );
/*=========================================================================*//**
\brief			Formats a series of characters and values and stores the result
				in the s_string  \a <b>'dst'</b>.

\param	dst		Pointer to the s_string that will receive the result.

\param	dststart is the index in \a <b>'dst'</b> at which the result will begin to be
				stored. If \a <b>'dststart'</b> is negative, it is counted backwards
				from one character after the current end of  \a <b>'dst'</b>. -1 will
				make the result be appended to the original contents of  \a <b>'dst'</b>.

\param	filler	Character to be used to fill the gap between the current end of
				\a <b>'dst'</b> and  \a <b>'dststart'</b>, in case \a <b>'dststart'</b> is beyond the
				current end of  \a <b>'dst'</b>. If \a <b>'filler'</b> is '\0' and  \a <b>'dststart'</b>
				is beyond the end of  \a <b>'dst'</b>, \a <b>'s_sprintf_c'</b> will not produce
				a result and will not change  \a <b>'dst'</b>.

\param	fmt		C-string with the formatting string following the same rules of
				'*printf' functions.

\param	...		Optional parameters with values to be formatted.

\returns		The number of characters stored in \a <b>'dst'</b> or a negative number
				in case of error. \a <b>'s_sprintf_c'</b> will not store in  \a <b>'dst'</b>
				more characters than it can hold.
*//*==========================================================================*/
int
#if			!defined DOXYGEN
__attribute__((format(printf, 4, 5)))
#endif	/*	!defined DOXYGEN */
			 s_sprintf_c	(		s_string_t * restrict dst, ssize_t dststart, int filler,				 const char		  * restrict fmt, ... );
/*============================================================================*/
int			 s_snprintf		(		s_string_t * restrict dst, ssize_t dststart, int filler, ssize_t maxlen, const s_string_t * restrict fmt, ssize_t fmtstart, ... );
int			 s_snprintf_c	(		s_string_t * restrict dst, ssize_t dststart, int filler, ssize_t maxlen, const char		  * restrict fmt, ... );
int			 s_fgets		(		s_string_t * restrict dst, ssize_t dststart, int filler, ssize_t maxlen, FILE *stream );

int			 s_spscanf_c	( const s_string_t * restrict str, ssize_t * restrict start, const char * restrict fmt, ... );
int			 s_ssscanf_c	( const s_string_t * restrict str, ssize_t			  start, const char * restrict fmt, ... );
int			 c_sscanf_c		( const char	   * restrict str, const char * restrict fmt, ... );
int			 s_fscanf_c		( 		FILE	   * restrict f,   const char * restrict fmt, ... );
/*============================================================================*/
#endif	/*	!defined __S_STRING_H__ */
/*============================================================================*/
