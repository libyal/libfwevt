/*
 * OSS-Fuzz target for libfwevt template type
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

static const int codepages[ 3 ] = {
	1252,
	932,
	65001
};

static const size_t max_string_size = 8 * 1024 * 1024;

/* Exercises the template item type
 */
void template_fuzzer_exercise_template_item(
      libfwevt_template_item_t *item )
{
	uint16_t *utf16_name      = NULL;
	uint8_t *utf8_name        = NULL;
	size_t utf16_name_size    = 0;
	size_t utf8_name_size     = 0;
	uint16_t number_of_values = 0;
	uint16_t value_data_size  = 0;
	uint8_t input_data_type   = 0;
	uint8_t output_data_type  = 0;

	libfwevt_template_item_get_input_data_type(
	 item,
	 &input_data_type,
	 NULL );

	libfwevt_template_item_get_output_data_type(
	 item,
	 &output_data_type,
	 NULL );

	libfwevt_template_item_get_number_of_values(
	 item,
	 &number_of_values,
	 NULL );

	libfwevt_template_item_get_value_data_size(
	 item,
	 &value_data_size,
	 NULL );

	if( libfwevt_template_item_get_utf8_name_size(
	     item,
	     &utf8_name_size,
	     NULL ) == 1
	 && ( utf8_name_size > 0 )
	 && ( utf8_name_size < max_string_size ) )
	{
		utf8_name = (uint8_t *) malloc( utf8_name_size );

		if( utf8_name != NULL )
		{
			libfwevt_template_item_get_utf8_name(
			 item,
			 utf8_name,
			 utf8_name_size,
			 NULL );

			free( utf8_name );

			utf8_name = NULL;
		}
	}
	if( libfwevt_template_item_get_utf16_name_size(
	     item,
	     &utf16_name_size,
	     NULL ) == 1
	 && ( utf16_name_size > 0 )
	 && ( utf16_name_size < max_string_size ) )
	{
		utf16_name = (uint16_t *) malloc( utf16_name_size * sizeof( uint16_t ) );

		if( utf16_name != NULL )
		{
			libfwevt_template_item_get_utf16_name(
			 item,
			 utf16_name,
			 utf16_name_size,
			 NULL );

			free( utf16_name );

			utf16_name = NULL;
		}
	}
}

/* Exercises the template type
 */
void template_fuzzer_exercise_template(
      libfwevt_template_t *wevt_template )
{
	uint8_t guid_data[ 16 ]        = { 0 };

	libfwevt_template_item_t *item = NULL;
	const uint8_t *data            = NULL;
	size_t data_size               = 0;
	uint32_t offset                = 0;
	uint32_t size                  = 0;
	int item_index                 = 0;
	int number_of_items            = 0;

	if( libfwevt_template_get_offset(
	     wevt_template,
	     &offset,
	     NULL ) == 1 )
	{
		libfwevt_template_set_offset(
		 wevt_template,
		 offset,
		 NULL );
	}
	libfwevt_template_get_size(
	 wevt_template,
	 &size,
	 NULL );

	libfwevt_template_get_identifier(
	 wevt_template,
	 guid_data,
	 16,
	 NULL );

	libfwevt_template_get_data(
	 wevt_template,
	 &data,
	 &data_size,
	 NULL );

	if( libfwevt_template_get_number_of_items(
	     wevt_template,
	     &number_of_items,
	     NULL ) == 1 )
	{
		for( item_index = 0;
		     item_index < number_of_items;
		     item_index++ )
		{
			if( libfwevt_template_get_item_by_index(
			     wevt_template,
			     item_index,
			     &item,
			     NULL ) == 1 )
			{
				template_fuzzer_exercise_template_item(
				 item );

				item = NULL;
			}
		}
	}
}

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	libfwevt_template_t *wevt_template    = NULL;
	libfwevt_xml_document_t *xml_document = NULL;
	uint8_t *utf8_string                  = NULL;
	size_t codepage_index                 = 0;
	size_t utf8_string_size               = 0;

	/* Note the template read function can only be applied once
	 * therefore a separate template instance is used per codepage
	 */
	for( codepage_index = 0;
	     codepage_index < ( sizeof( codepages ) / sizeof( codepages[ 0 ] ) );
	     codepage_index++ )
	{
		if( libfwevt_template_initialize(
		     &wevt_template,
		     NULL ) != 1 )
		{
			continue;
		}
		if( libfwevt_template_set_ascii_codepage(
		     wevt_template,
		     codepages[ codepage_index ],
		     NULL ) != 1
		 || libfwevt_template_read(
		     wevt_template,
		     data,
		     size,
		     0,
		     NULL ) != 1 )
		{
			goto on_error_wevt_template;
		}
		template_fuzzer_exercise_template(
		 wevt_template );

		if( libfwevt_xml_document_initialize(
		     &xml_document,
		     NULL ) == 1 )
		{
			if( libfwevt_template_read_xml_document(
			     wevt_template,
			     xml_document,
			     NULL ) == 1 )
			{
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
			}
			goto on_error_xml_document;

on_error_xml_document:
			if( xml_document != NULL )
			{
				libfwevt_xml_document_free(
				 &xml_document,
				 NULL );
			}
		}
		goto on_error_wevt_template;

on_error_wevt_template:
		if( wevt_template != NULL )
		{
			libfwevt_template_free(
			 &wevt_template,
			 NULL );
		}
	}
	/* Exercise the template set_data function using a separate template instance
	 */
	if( libfwevt_template_initialize(
	     &wevt_template,
	     NULL ) == 1 )
	{
		if( libfwevt_template_set_data(
		     wevt_template,
		     data,
		     size,
		     NULL ) == 1 )
		{
			template_fuzzer_exercise_template(
			 wevt_template );
		}
		libfwevt_template_free(
		 &wevt_template,
		 NULL );
	}
	return( 0 );
}

#if defined( __clang__ )
#pragma clang diagnostic pop
#elif defined( __GNUC__ )
#pragma GCC diagnostic pop
#endif

} /* extern "C" */
