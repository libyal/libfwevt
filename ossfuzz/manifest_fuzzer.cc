/*
 * OSS-Fuzz target for libfwevt manifest type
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

#include <stdio.h>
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

/* The fuzzer support tested flag
 */
static int fuzzer_support_tested = 0;

/* Exercises the library support, notify and error functions once
 */
void manifest_fuzzer_exercise_support(
      void )
{
	char error_string[ 1024 ];

	libfwevt_error_t *error   = NULL;
	FILE *notify_stream       = NULL;

	if( fuzzer_support_tested != 0 )
	{
		return;
	}
	fuzzer_support_tested = 1;

	/* Test the library support and notify functions once
	 */
	libfwevt_get_version();

	libfwevt_notify_set_verbose(
	 0 );

	libfwevt_notify_set_stream(
	 NULL,
	 NULL );

	/* Test the error functions using an error triggered by an invalid value
	 */
	if( libfwevt_notify_stream_open(
	     NULL,
	     &error ) != 1 )
	{
		libfwevt_error_sprint(
		 error,
		 error_string,
		 sizeof( error_string ) );

		libfwevt_error_backtrace_sprint(
		 error,
		 error_string,
		 sizeof( error_string ) );

		notify_stream = fopen(
		                 "/dev/null",
		                 "a" );
		if( notify_stream != NULL )
		{
			libfwevt_error_fprint(
			 error,
			 notify_stream );

			libfwevt_error_backtrace_fprint(
			 error,
			 notify_stream );

			if( libfwevt_notify_set_stream(
			     notify_stream,
			     NULL ) == 1 )
			{
				libfwevt_notify_set_stream(
				 NULL,
				 NULL );
			}
			fclose(
			 notify_stream );
		}
		libfwevt_error_free(
		 &error );
	}
	/* Test the notify stream open and close functions
	 */
	if( libfwevt_notify_stream_open(
	     "/dev/null",
	     &error ) == 1 )
	{
		libfwevt_notify_stream_close(
		 &error );
	}
}

/* Exercises the error functions
 */
void manifest_fuzzer_exercise_error(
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

/* Exercises the template item type
 */
void manifest_fuzzer_exercise_template_item(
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
 * Returns the template offset or 0 if the offset is not available
 */
uint32_t manifest_fuzzer_exercise_template(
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
				manifest_fuzzer_exercise_template_item(
				 item );

				item = NULL;
			}
		}
	}
	return( offset );
}

/* Exercises the event type
 * Returns the event identifier or 0 if the identifier is not available
 */
uint32_t manifest_fuzzer_exercise_event(
          libfwevt_event_t *event )
{
	uint32_t identifier         = 0;
	uint32_t message_identifier = 0;
	uint32_t template_offset    = 0;
	uint8_t version             = 0;

	libfwevt_event_get_identifier(
	 event,
	 &identifier,
	 NULL );

	libfwevt_event_get_version(
	 event,
	 &version,
	 NULL );

	libfwevt_event_get_message_identifier(
	 event,
	 &message_identifier,
	 NULL );

	libfwevt_event_get_template_offset(
	 event,
	 &template_offset,
	 NULL );

	return( identifier );
}

/* Exercises the channel type
 */
void manifest_fuzzer_exercise_channel(
      libfwevt_channel_t *channel )
{
	uint16_t *utf16_name   = NULL;
	uint8_t *utf8_name     = NULL;
	size_t utf16_name_size = 0;
	size_t utf8_name_size  = 0;
	uint32_t identifier    = 0;

	libfwevt_channel_get_identifier(
	 channel,
	 &identifier,
	 NULL );

	if( libfwevt_channel_get_utf8_name_size(
	     channel,
	     &utf8_name_size,
	     NULL ) == 1
	 && ( utf8_name_size > 0 )
	 && ( utf8_name_size < max_string_size ) )
	{
		utf8_name = (uint8_t *) malloc( utf8_name_size );

		if( utf8_name != NULL )
		{
			libfwevt_channel_get_utf8_name(
			 channel,
			 utf8_name,
			 utf8_name_size,
			 NULL );

			free( utf8_name );

			utf8_name = NULL;
		}
	}
	if( libfwevt_channel_get_utf16_name_size(
	     channel,
	     &utf16_name_size,
	     NULL ) == 1
	 && ( utf16_name_size > 0 )
	 && ( utf16_name_size < max_string_size ) )
	{
		utf16_name = (uint16_t *) malloc( utf16_name_size * sizeof( uint16_t ) );

		if( utf16_name != NULL )
		{
			libfwevt_channel_get_utf16_name(
			 channel,
			 utf16_name,
			 utf16_name_size,
			 NULL );

			free( utf16_name );

			utf16_name = NULL;
		}
	}
}

/* Exercises the provider type
 */
void manifest_fuzzer_exercise_provider(
      libfwevt_provider_t *provider )
{
	uint8_t guid_data[ 16 ]               = { 0 };

	libfwevt_channel_t *channel           = NULL;
	libfwevt_event_t *event               = NULL;
	libfwevt_event_t *event_by_identifier = NULL;
	libfwevt_keyword_t *keyword           = NULL;
	libfwevt_level_t *level               = NULL;
	libfwevt_map_t *map                   = NULL;
	libfwevt_opcode_t *opcode             = NULL;
	libfwevt_task_t *task                 = NULL;
	libfwevt_template_t *wevt_template    = NULL;
	uint32_t event_identifier             = 0;
	uint32_t template_offset              = 0;
	int index                             = 0;
	int number_of_channels                = 0;
	int number_of_events                  = 0;
	int number_of_keywords                = 0;
	int number_of_levels                  = 0;
	int number_of_maps                    = 0;
	int number_of_opcodes                 = 0;
	int number_of_tasks                   = 0;
	int number_of_templates               = 0;

	libfwevt_provider_get_identifier(
	 provider,
	 guid_data,
	 16,
	 NULL );

	if( libfwevt_provider_get_number_of_channels(
	     provider,
	     &number_of_channels,
	     NULL ) == 1 )
	{
		for( index = 0;
		     index < number_of_channels;
		     index++ )
		{
			if( libfwevt_provider_get_channel_by_index(
			     provider,
			     index,
			     &channel,
			     NULL ) == 1 )
			{
				manifest_fuzzer_exercise_channel(
				 channel );

				channel = NULL;
			}
		}
	}
	if( libfwevt_provider_get_number_of_events(
	     provider,
	     &number_of_events,
	     NULL ) == 1 )
	{
		for( index = 0;
		     index < number_of_events;
		     index++ )
		{
			if( libfwevt_provider_get_event_by_index(
			     provider,
			     index,
			     &event,
			     NULL ) == 1 )
			{
				event_identifier = manifest_fuzzer_exercise_event(
				                    event );

				if( event_identifier != 0 )
				{
					libfwevt_provider_get_event_by_identifier(
					 provider,
					 event_identifier,
					 &event_by_identifier,
					 NULL );

					event_by_identifier = NULL;
				}
				event = NULL;
			}
		}
	}
	if( libfwevt_provider_get_number_of_keywords(
	     provider,
	     &number_of_keywords,
	     NULL ) == 1 )
	{
		for( index = 0;
		     index < number_of_keywords;
		     index++ )
		{
			if( libfwevt_provider_get_keyword_by_index(
			     provider,
			     index,
			     &keyword,
			     NULL ) == 1 )
			{
				keyword = NULL;
			}
		}
	}
	if( libfwevt_provider_get_number_of_levels(
	     provider,
	     &number_of_levels,
	     NULL ) == 1 )
	{
		for( index = 0;
		     index < number_of_levels;
		     index++ )
		{
			if( libfwevt_provider_get_level_by_index(
			     provider,
			     index,
			     &level,
			     NULL ) == 1 )
			{
				level = NULL;
			}
		}
	}
	if( libfwevt_provider_get_number_of_maps(
	     provider,
	     &number_of_maps,
	     NULL ) == 1 )
	{
		for( index = 0;
		     index < number_of_maps;
		     index++ )
		{
			if( libfwevt_provider_get_map_by_index(
			     provider,
			     index,
			     &map,
			     NULL ) == 1 )
			{
				map = NULL;
			}
		}
	}
	if( libfwevt_provider_get_number_of_opcodes(
	     provider,
	     &number_of_opcodes,
	     NULL ) == 1 )
	{
		for( index = 0;
		     index < number_of_opcodes;
		     index++ )
		{
			if( libfwevt_provider_get_opcode_by_index(
			     provider,
			     index,
			     &opcode,
			     NULL ) == 1 )
			{
				opcode = NULL;
			}
		}
	}
	if( libfwevt_provider_get_number_of_tasks(
	     provider,
	     &number_of_tasks,
	     NULL ) == 1 )
	{
		for( index = 0;
		     index < number_of_tasks;
		     index++ )
		{
			if( libfwevt_provider_get_task_by_index(
			     provider,
			     index,
			     &task,
			     NULL ) == 1 )
			{
				task = NULL;
			}
		}
	}
	if( libfwevt_provider_get_number_of_templates(
	     provider,
	     &number_of_templates,
	     NULL ) == 1 )
	{
		for( index = 0;
		     index < number_of_templates;
		     index++ )
		{
			if( libfwevt_provider_get_template_by_index(
			     provider,
			     index,
			     &wevt_template,
			     NULL ) == 1 )
			{
				template_offset = manifest_fuzzer_exercise_template(
				                   wevt_template );

				if( template_offset != 0 )
				{
					libfwevt_provider_get_template_by_offset(
					 provider,
					 template_offset,
					 &wevt_template,
					 NULL );

					wevt_template = NULL;
				}
				wevt_template = NULL;
			}
		}
	}
}

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	libfwevt_error_t *error                     = NULL;
	libfwevt_manifest_t *manifest               = NULL;
	libfwevt_provider_t *provider               = NULL;
	libfwevt_provider_t *provider_by_identifier = NULL;
	int number_of_providers                     = 0;
	int provider_index                          = 0;

	manifest_fuzzer_exercise_support();

	if( libfwevt_manifest_initialize(
	     &manifest,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( libfwevt_manifest_read(
	     manifest,
	     data,
	     size,
	     &error ) != 1 )
	{
		manifest_fuzzer_exercise_error(
		 &error );

		goto on_error_manifest;
	}
	if( libfwevt_manifest_get_number_of_providers(
	     manifest,
	     &number_of_providers,
	     NULL ) == 1 )
	{
		for( provider_index = 0;
		     provider_index < number_of_providers;
		     provider_index++ )
		{
			if( libfwevt_manifest_get_provider_by_index(
			     manifest,
			     provider_index,
			     &provider,
			     NULL ) == 1 )
			{
				manifest_fuzzer_exercise_provider(
				 provider );

				provider = NULL;
			}
		}
	}
	/* Exercise the provider identifier (GUID) lookup using the
	 * first 16 bytes of the input as identifier
	 */
	if( size >= 16 )
	{
		libfwevt_manifest_get_provider_by_identifier(
		 manifest,
		 data,
		 16,
		 &provider_by_identifier,
		 NULL );

		provider_by_identifier = NULL;
	}
	goto on_error_manifest;

on_error_manifest:
	if( manifest != NULL )
	{
		libfwevt_manifest_free(
		 &manifest,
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
