/*
 * OSS-Fuzz target for libfwevt xml_document type
 *
 * Copyright (C) 2011-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <stddef.h>
#include <stdint.h>

#include <stdlib.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libfwevt.h"

/* The deprecated declarations are ignored
 * so that the deprecated functions can be exercised
 */
#if defined( __clang__ )
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#elif defined( __GNUC__ )
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif

static const size_t max_string_size = 8 * 1024 * 1024;

static const int test_codepages[ 3 ] = {
	1252,
	932,
	65001
};

static const uint8_t test_flags[ 3 ] = {
	LIBFWEVT_XML_DOCUMENT_READ_FLAG_HAS_DATA_OFFSETS,
	LIBFWEVT_XML_DOCUMENT_READ_FLAG_HAS_DATA_OFFSETS | LIBFWEVT_XML_DOCUMENT_READ_FLAG_HAS_DEPENDENCY_IDENTIFIERS,
	0
};

/* The maximum depth of the XML tag tree traversal
 */
static const int max_tag_tree_depth = 64;

/* Exercises the error functions
 */
void xml_document_fuzzer_exercise_error(
      libfwevt_error_t **error )
{
	char error_string[ 1024 ];

	if( ( error == NULL )
	 || ( *error == NULL ) )
	{
		return;
	}
	libfwevt_error_sprint(
	 *error,
	 error_string,
	 sizeof( error_string ) );

	libfwevt_error_backtrace_sprint(
	 *error,
	 error_string,
	 sizeof( error_string ) );

	libfwevt_error_free(
	 error );
}

/* Exercises the XML value type
 */
void xml_document_fuzzer_exercise_xml_value(
      libfwevt_xml_value_t *xml_value )
{
	uint16_t *utf16_string   = NULL;
	uint8_t *data            = NULL;
	uint8_t *utf8_string     = NULL;
	size_t data_size         = 0;
	size_t utf16_string_size = 0;
	size_t utf8_string_size  = 0;
	uint64_t value_64bit     = 0;
	uint32_t value_32bit     = 0;
	uint8_t value_8bit       = 0;

	if( libfwevt_xml_value_get_data_size(
	     xml_value,
	     &data_size,
	     NULL ) == 1 )
	{
		if( ( data_size > 0 )
		 && ( data_size < max_string_size ) )
		{
			data = (uint8_t *) malloc( data_size );

			if( data != NULL )
			{
				libfwevt_xml_value_copy_data(
				 xml_value,
				 data,
				 data_size,
				 NULL );

				free( data );

				data = NULL;
			}
		}
	}
	libfwevt_value_get_data_as_8bit_integer(
	 xml_value,
	 &value_8bit,
	 NULL );

	libfwevt_value_get_data_as_32bit_integer(
	 xml_value,
	 &value_32bit,
	 NULL );

	libfwevt_value_get_data_as_64bit_integer(
	 xml_value,
	 &value_64bit,
	 NULL );

	libfwevt_value_get_data_as_filetime(
	 xml_value,
	 &value_64bit,
	 NULL );

	if( libfwevt_xml_value_get_data_as_utf8_string_size(
	     xml_value,
	     &utf8_string_size,
	     NULL ) == 1
	 && ( utf8_string_size > 0 )
	 && ( utf8_string_size < max_string_size ) )
	{
		utf8_string = (uint8_t *) malloc( utf8_string_size );

		if( utf8_string != NULL )
		{
			libfwevt_xml_value_get_data_as_utf8_string(
			 xml_value,
			 utf8_string,
			 utf8_string_size,
			 NULL );

			free( utf8_string );

			utf8_string = NULL;
		}
	}
	/* Note the deprecated functions are exercised as well
	 */
	if( libfwevt_xml_value_get_utf8_string_size(
	     xml_value,
	     &utf8_string_size,
	     NULL ) == 1
	 && ( utf8_string_size > 0 )
	 && ( utf8_string_size < max_string_size ) )
	{
		utf8_string = (uint8_t *) malloc( utf8_string_size );

		if( utf8_string != NULL )
		{
			libfwevt_xml_value_copy_to_utf8_string(
			 xml_value,
			 utf8_string,
			 utf8_string_size,
			 NULL );

			free( utf8_string );

			utf8_string = NULL;
		}
	}
	if( libfwevt_xml_value_get_data_as_utf16_string_size(
	     xml_value,
	     &utf16_string_size,
	     NULL ) == 1
	 && ( utf16_string_size > 0 )
	 && ( utf16_string_size < max_string_size ) )
	{
		utf16_string = (uint16_t *) malloc( utf16_string_size * sizeof( uint16_t ) );

		if( utf16_string != NULL )
		{
			libfwevt_xml_value_get_data_as_utf16_string(
			 xml_value,
			 utf16_string,
			 utf16_string_size,
			 NULL );

			free( utf16_string );

			utf16_string = NULL;
		}
	}
	if( libfwevt_xml_value_get_utf16_string_size(
	     xml_value,
	     &utf16_string_size,
	     NULL ) == 1
	 && ( utf16_string_size > 0 )
	 && ( utf16_string_size < max_string_size ) )
	{
		utf16_string = (uint16_t *) malloc( utf16_string_size * sizeof( uint16_t ) );

		if( utf16_string != NULL )
		{
			libfwevt_xml_value_copy_to_utf16_string(
			 xml_value,
			 utf16_string,
			 utf16_string_size,
			 NULL );

			free( utf16_string );

			utf16_string = NULL;
		}
	}
}

/* Exercises the XML tag type and recursively its elements and attributes
 */
void xml_document_fuzzer_exercise_xml_tag_tree(
      libfwevt_xml_tag_t *xml_tag,
      int depth )
{
	libfwevt_xml_tag_t *attribute_xml_tag = NULL;
	libfwevt_xml_tag_t *element_xml_tag   = NULL;
	libfwevt_xml_value_t *xml_value       = NULL;
	uint16_t *utf16_name                  = NULL;
	uint8_t *utf8_name                    = NULL;
	size_t utf16_name_size                = 0;
	size_t utf8_name_size                 = 0;
	uint8_t flags                         = 0;
	int attribute_index                   = 0;
	int element_index                     = 0;
	int number_of_attributes              = 0;
	int number_of_elements                = 0;

	if( depth >= max_tag_tree_depth )
	{
		return;
	}
	if( libfwevt_xml_tag_get_utf8_name_size(
	     xml_tag,
	     &utf8_name_size,
	     NULL ) == 1
	 && ( utf8_name_size > 0 )
	 && ( utf8_name_size < max_string_size ) )
	{
		utf8_name = (uint8_t *) malloc( utf8_name_size );

		if( utf8_name != NULL )
		{
			libfwevt_xml_tag_get_utf8_name(
			 xml_tag,
			 utf8_name,
			 utf8_name_size,
			 NULL );

			free( utf8_name );

			utf8_name = NULL;
		}
	}
	if( libfwevt_xml_tag_get_utf16_name_size(
	     xml_tag,
	     &utf16_name_size,
	     NULL ) == 1
	 && ( utf16_name_size > 0 )
	 && ( utf16_name_size < max_string_size ) )
	{
		utf16_name = (uint16_t *) malloc( utf16_name_size * sizeof( uint16_t ) );

		if( utf16_name != NULL )
		{
			libfwevt_xml_tag_get_utf16_name(
			 xml_tag,
			 utf16_name,
			 utf16_name_size,
			 NULL );

			free( utf16_name );

			utf16_name = NULL;
		}
	}
	/* Note the deprecated value functions are exercised as well
	 */
	if( libfwevt_xml_tag_get_utf8_value_size(
	     xml_tag,
	     &utf8_name_size,
	     NULL ) == 1
	 && ( utf8_name_size > 0 )
	 && ( utf8_name_size < max_string_size ) )
	{
		utf8_name = (uint8_t *) malloc( utf8_name_size );

		if( utf8_name != NULL )
		{
			libfwevt_xml_tag_get_utf8_value(
			 xml_tag,
			 utf8_name,
			 utf8_name_size,
			 NULL );

			free( utf8_name );

			utf8_name = NULL;
		}
	}
	if( libfwevt_xml_tag_get_utf16_value_size(
	     xml_tag,
	     &utf16_name_size,
	     NULL ) == 1
	 && ( utf16_name_size > 0 )
	 && ( utf16_name_size < max_string_size ) )
	{
		utf16_name = (uint16_t *) malloc( utf16_name_size * sizeof( uint16_t ) );

		if( utf16_name != NULL )
		{
			libfwevt_xml_tag_get_utf16_value(
			 xml_tag,
			 utf16_name,
			 utf16_name_size,
			 NULL );

			free( utf16_name );

			utf16_name = NULL;
		}
	}
	libfwevt_xml_tag_get_flags(
	 xml_tag,
	 &flags,
	 NULL );

	if( libfwevt_xml_tag_get_value(
	     xml_tag,
	     &xml_value,
	     NULL ) == 1 )
	{
		xml_document_fuzzer_exercise_xml_value(
		 xml_value );

		xml_value = NULL;
	}
	if( libfwevt_xml_tag_get_number_of_attributes(
	     xml_tag,
	     &number_of_attributes,
	     NULL ) == 1 )
	{
		for( attribute_index = 0;
		     attribute_index < number_of_attributes;
		     attribute_index++ )
		{
			if( libfwevt_xml_tag_get_attribute_by_index(
			     xml_tag,
			     attribute_index,
			     &attribute_xml_tag,
			     NULL ) == 1 )
			{
				xml_document_fuzzer_exercise_xml_tag_tree(
				 attribute_xml_tag,
				 depth + 1 );

				attribute_xml_tag = NULL;
			}
		}
	}
	if( libfwevt_xml_tag_get_number_of_elements(
	     xml_tag,
	     &number_of_elements,
	     NULL ) == 1 )
	{
		for( element_index = 0;
		     element_index < number_of_elements;
		     element_index++ )
		{
			if( libfwevt_xml_tag_get_element_by_index(
			     xml_tag,
			     element_index,
			     &element_xml_tag,
			     NULL ) == 1 )
			{
				xml_document_fuzzer_exercise_xml_tag_tree(
				 element_xml_tag,
				 depth + 1 );

				element_xml_tag = NULL;
			}
		}
	}
}

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	libfwevt_error_t *error               = NULL;
	libfwevt_xml_document_t *xml_document = NULL;
	libfwevt_xml_tag_t *root_xml_tag      = NULL;
	uint16_t *utf16_string                = NULL;
	uint8_t *utf8_string                  = NULL;
	size_t binary_data_offset             = 0;
	size_t test_codepage_index            = 0;
	size_t test_flags_index               = 0;
	size_t utf16_string_size              = 0;
	size_t utf8_string_size               = 0;

	/* A binary XML document starts with a fragment header token.
	 * In some test vectors the document is located at a non-zero
	 * offset within the data, e.g. when the binary XML document
	 * is part of a template, so look for the first fragment header
	 * token.
	 */
	if( ( size > 0 )
	 && ( ( data[ 0 ] & 0xbf ) != LIBFWEVT_XML_TOKEN_FRAGMENT_HEADER ) )
	{
		for( binary_data_offset = 1;
		     binary_data_offset < size;
		     binary_data_offset++ )
		{
			if( ( data[ binary_data_offset ] & 0xbf ) == LIBFWEVT_XML_TOKEN_FRAGMENT_HEADER )
			{
				break;
			}
		}
		if( binary_data_offset >= size )
		{
			binary_data_offset = 0;
		}
	}
	for( test_codepage_index = 0;
	     test_codepage_index < ( sizeof( test_codepages ) / sizeof( test_codepages[ 0 ] ) );
	     test_codepage_index++ )
	{
		for( test_flags_index = 0;
		     test_flags_index < ( sizeof( test_flags ) / sizeof( test_flags[ 0 ] ) );
		     test_flags_index++ )
		{
			if( libfwevt_xml_document_initialize(
			     &xml_document,
			     NULL ) != 1 )
			{
				continue;
			}
			/* Note a read error is not necessarily fatal
			 * the getters are still exercised on the resulting
			 * (empty or partially read) document state
			 */
			if( libfwevt_xml_document_read(
			     xml_document,
			     data,
			     size,
			     binary_data_offset,
			     test_codepages[ test_codepage_index ],
			     test_flags[ test_flags_index ],
			     &error ) != 1 )
			{
				xml_document_fuzzer_exercise_error(
				 &error );
			}

			if( libfwevt_xml_document_get_utf8_xml_string_size(
			     xml_document,
			     &utf8_string_size,
			     NULL ) == 1
			 && ( utf8_string_size > 0 )
			 && ( utf8_string_size < max_string_size ) )
			{
				utf8_string = (uint8_t *) malloc( utf8_string_size );

				if( utf8_string != NULL )
				{
					libfwevt_xml_document_get_utf8_xml_string(
					 xml_document,
					 utf8_string,
					 utf8_string_size,
					 NULL );

					free( utf8_string );

					utf8_string = NULL;
				}
			}
			if( libfwevt_xml_document_get_utf16_xml_string_size(
			     xml_document,
			     &utf16_string_size,
			     NULL ) == 1
			 && ( utf16_string_size > 0 )
			 && ( utf16_string_size < max_string_size ) )
			{
				/* Note the string size is measured in UTF-16 characters (uint16_t values)
				 * the buffer must be large enough in bytes to hold them
				 */
				utf16_string = (uint16_t *) malloc( utf16_string_size * sizeof( uint16_t ) );

				if( utf16_string != NULL )
				{
					libfwevt_xml_document_get_utf16_xml_string(
					 xml_document,
					 utf16_string,
					 utf16_string_size,
					 NULL );

					free( utf16_string );

					utf16_string = NULL;
				}
			}
			if( libfwevt_xml_document_get_root_xml_tag(
			     xml_document,
			     &root_xml_tag,
			     NULL ) == 1 )
			{
				xml_document_fuzzer_exercise_xml_tag_tree(
				 root_xml_tag,
				 0 );

				root_xml_tag = NULL;
			}
			if( xml_document != NULL )
			{
				libfwevt_xml_document_free(
				 &xml_document,
				 NULL );
			}
		}
	}
	return( 0 );
}

#if defined( __clang__ )
#pragma clang diagnostic pop
#elif defined( __GNUC__ )
#pragma GCC diagnostic pop
#endif

} /* extern "C" */
