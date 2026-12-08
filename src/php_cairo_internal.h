/*
  +----------------------------------------------------------------------+
  | For PHP Version 8                                                    |
  +----------------------------------------------------------------------+
  | Copyright (c) 2015 Elizabeth M Smith                                 |
  +----------------------------------------------------------------------+
  | http://www.opensource.org/licenses/mit-license.php  MIT License      |
  | Also available in LICENSE                                            |
  +----------------------------------------------------------------------+
  | Authors: Elizabeth M Smith <auroraeosrose@gmail.com>                 |
  |          Swen Zanon <swen.zanon@geoglis.de>                          |
  +----------------------------------------------------------------------+
*/

#ifndef PHP_CAIRO_INTERNAL_H
#define PHP_CAIRO_INTERNAL_H

#include <php.h>
#include <cairo.h>

#if defined(CAIRO_HAS_QUARTZ_FONT)
#include <cairo-quartz.h>
#include <ApplicationServices/ApplicationServices.h>
#endif

#if defined(HAVE_LIBJPEG) && !defined(PHP_CAIRO_NO_JPEG)
#define CAIRO_HAS_JPEG_FUNCTIONS
#include <jpeglib.h>
#include "cairo_jpg.h"
#endif

extern zend_class_entry *ce_cairo_exception;
extern zend_class_entry *ce_cairo_status;
extern zend_class_entry *ce_cairo_matrix;

extern zend_class_entry *ce_cairo_context;
extern zend_class_entry *ce_cairo_fillrule;
extern zend_class_entry *ce_cairo_linecap;
extern zend_class_entry *ce_cairo_linejoin;
extern zend_class_entry *ce_cairo_operator;

extern zend_class_entry *ce_cairo_surface;
extern zend_class_entry *ce_cairo_content;
extern zend_class_entry *ce_cairo_surfacetype;
extern zend_class_entry *ce_cairo_imagesurface;
extern zend_class_entry *ce_cairo_format;
extern zend_class_entry *ce_cairo_svgsurface;
extern zend_class_entry *ce_cairo_svgversion;
extern zend_class_entry *ce_cairo_svgunit;
#ifdef CAIRO_HAS_PDF_SURFACE
extern zend_class_entry *ce_cairo_pdfsurface;
#endif
extern zend_class_entry *ce_cairo_pdf_metadata;
extern zend_class_entry *ce_cairo_pdf_outline;
extern zend_class_entry *ce_cairo_pdf_outlineflag;
extern zend_class_entry *ce_cairo_pdfversion;
extern zend_class_entry *ce_cairo_pssurface;
extern zend_class_entry *ce_cairo_pslevel;
extern zend_class_entry *ce_cairo_rectangle;
extern zend_class_entry *ce_cairo_recordingsurface;
extern zend_class_entry *ce_cairo_subsurface;

extern zend_class_entry *ce_cairo_fontface;
extern zend_class_entry *ce_cairo_fonttype;
extern zend_class_entry *ce_cairo_scaled_font;

extern zend_class_entry *ce_cairo_fontoptions;
extern zend_class_entry *ce_cairo_subpixelorder;
extern zend_class_entry *ce_cairo_hintstyle;
extern zend_class_entry *ce_cairo_hintmetrics;
extern zend_class_entry *ce_cairo_antialias;

extern zend_class_entry *ce_cairo_fontslant;
extern zend_class_entry *ce_cairo_fontweight;
extern zend_class_entry *ce_cairo_toyfontface;

extern zend_class_entry *ce_cairo_ftfont;

extern zend_class_entry *ce_cairo_path;

extern zend_class_entry *ce_cairo_pattern;

extern zend_class_entry *ce_cairo_glyph;

extern zend_class_entry *ce_cairo_text_cluster;

extern zend_class_entry* php_cairo_get_pattern_ce(cairo_pattern_t *pattern);
extern zend_class_entry* php_cairo_get_surface_ce(cairo_surface_t *surface);
extern zend_class_entry* php_cairo_get_fontoptions_ce();
extern zend_class_entry* php_cairo_get_fontface_ce();
extern zend_class_entry* php_cairo_get_path_ce();

/* Declared here and not in the FreeType block below: every file calls it. */
extern void php_cairo_throw_exception(cairo_status_t status);

/* Parses the single argument of a setter that takes either an instance of ce
   or one of its int values, and returns from the calling method on error.
   Spelled out as a macro because it has to return from the PHP_METHOD itself. */
#define CAIRO_PARSE_ENUM_ARG(ce, target) \
	do { \
		zval *_enum_zval; \
		if (zend_parse_parameters_ex(ZEND_PARSE_PARAMS_QUIET | ZEND_PARSE_PARAMS_THROW, \
				ZEND_NUM_ARGS(), "O", &_enum_zval, (ce)) == FAILURE) { \
			if (zend_parse_parameters_throw(ZEND_NUM_ARGS(), "l", &(target)) == FAILURE \
					|| !php_eos_datastructures_check_value((ce), (target))) { \
				return; \
			} \
		} else { \
			(target) = php_eos_datastructures_get_enum_value(_enum_zval); \
		} \
	} while (0)

/* Same, for a setter whose argument may be left out: target then keeps the
   default it was declared with. */
#define CAIRO_PARSE_ENUM_ARG_OPTIONAL(ce, target) \
	do { \
		zval *_enum_zval; \
		if (zend_parse_parameters_ex(ZEND_PARSE_PARAMS_QUIET | ZEND_PARSE_PARAMS_THROW, \
				ZEND_NUM_ARGS(), "O", &_enum_zval, (ce)) == FAILURE) { \
			if (zend_parse_parameters(ZEND_NUM_ARGS(), "|l", &(target)) != FAILURE \
					&& !php_eos_datastructures_check_value((ce), (target))) { \
				return; \
			} \
		} else { \
			(target) = php_eos_datastructures_get_enum_value(_enum_zval); \
		} \
	} while (0)

/* Pattern */
typedef struct _cairo_pattern_object {
        cairo_pattern_t *pattern;
        zval surface;
	zend_object std;
} cairo_pattern_object;
extern cairo_pattern_object *cairo_pattern_fetch_object(zend_object *object);
#define Z_CAIRO_PATTERN_P(zv) cairo_pattern_fetch_object(Z_OBJ_P(zv))

/* Matrix */
typedef struct _cairo_matrix_object {
	cairo_matrix_t *matrix;
	zend_object std;
} cairo_matrix_object;
extern cairo_matrix_object *cairo_matrix_fetch_object(zend_object *object);
#define Z_CAIRO_MATRIX_P(zv) cairo_matrix_fetch_object(Z_OBJ_P(zv))
extern cairo_matrix_object *cairo_matrix_object_get(zval *zv);
cairo_matrix_t *cairo_matrix_object_get_matrix(zval *zv);

/* FontOptions */
typedef struct _cairo_font_options_object {
	cairo_font_options_t *font_options;
        zend_object std;
} cairo_font_options_object;
extern cairo_font_options_object *cairo_font_options_fetch_object(zend_object *object);
#define Z_CAIRO_FONT_OPTIONS_P(zv) cairo_font_options_fetch_object(Z_OBJ_P(zv))
cairo_font_options_t *cairo_font_options_object_get_font_options(zval *zv);

/* Surface */
typedef struct _stream_closure {
    php_stream *stream;        /* only for streams we opened ourselves; use php_cairo_closure_stream() */
    zval stream_zval;          /* the caller's resource, held so it cannot vanish under us */
    zend_bool owned_stream;
} stream_closure;

typedef struct _cairo_surface_object {
	cairo_surface_t *surface;
        char * buffer;
	stream_closure *closure;
	zval parent_zval;
	/* set for the image Surface::mapToImage() hands out: cairo owns it, and only
	   Surface::unmapImage() may give it back, so we must not finish or destroy it */
	zend_bool mapped_image;
	zend_object std;
} cairo_surface_object;
extern cairo_surface_object *cairo_surface_fetch_object(zend_object *object);
#define Z_CAIRO_SURFACE_P(zv) cairo_surface_fetch_object(Z_OBJ_P(zv))
extern zend_object* cairo_surface_create_object(zend_class_entry *ce);
extern cairo_surface_object *cairo_surface_object_get(zval *zv);
extern cairo_status_t php_cairo_write_func(void *closure, const unsigned char *data, unsigned int length);
extern cairo_status_t php_cairo_read_func(void *closure, const unsigned char *data, unsigned int length);
extern stream_closure *php_cairo_stream_closure(zval *stream_zval, const char *mode, const char *type_error);
extern void php_cairo_stream_closure_free(stream_closure *closure);
typedef cairo_surface_t *(*php_cairo_vector_create)(const char *filename, double width, double height);
typedef cairo_surface_t *(*php_cairo_vector_create_for_stream)(cairo_write_func_t write_func, void *closure, double width, double height);
extern void php_cairo_vector_surface_construct(INTERNAL_FUNCTION_PARAMETERS, const char *class_name,
	zend_class_entry *type_error_ce, php_cairo_vector_create create,
	php_cairo_vector_create_for_stream create_for_stream);
extern php_stream *php_cairo_closure_stream(stream_closure *closure);

/* Font + FontFace */
typedef struct _cairo_font_face_object {
	cairo_font_face_t *font_face;
	#if defined(CAIRO_HAS_QUARTZ_FONT)
	CGFontRef quartzref;
	#endif
	cairo_user_data_key_t key;
	zend_object std;
} cairo_font_face_object;
extern cairo_font_face_object *cairo_font_face_fetch_object(zend_object *object);
#define Z_CAIRO_FONT_FACE_P(zv) cairo_font_face_fetch_object(Z_OBJ_P(zv))
extern cairo_font_face_object *cairo_font_face_object_get(zval *zv);
extern zend_object* cairo_font_face_create_object(zend_class_entry *ce);
cairo_font_face_t *cairo_font_face_object_get_font_face(zval *zv);

/* ScaledFont */
typedef struct _cairo_scaled_font_object {
	zval font_face;
	zval font_options;
	zval matrix;
	zval ctm;
	cairo_scaled_font_t *scaled_font;
        zend_object std;
} cairo_scaled_font_object;
extern cairo_scaled_font_object *cairo_scaled_font_fetch_object(zend_object *object);
#define Z_CAIRO_SCALED_FONT_P(zv) cairo_scaled_font_fetch_object(Z_OBJ_P(zv))

/* Path */
typedef struct _cairo_path_object {
	cairo_path_t *path;
        zend_object std;
} cairo_path_object;
extern cairo_path_object *cairo_path_fetch_object(zend_object *object);
#define Z_CAIRO_PATH_P(zv) cairo_path_fetch_object(Z_OBJ_P(zv))

/* Freetype */
#if defined(CAIRO_HAS_FT_FONT) && defined(HAVE_FREETYPE)

#include <ft2build.h>
#include FT_FREETYPE_H
#include <cairo-ft.h>

typedef struct _pecl_ft_container {
        FT_Library ft_lib;
        FT_Face ft_face;
        unsigned char *font_data;   /* FreeType reads from here for the face's whole life */
        size_t font_data_len;
} pecl_ft_container;

typedef struct _php_cairo_ft_error {
	int err_code;
	const char *err_msg;
} php_cairo_ft_error;

extern php_cairo_ft_error php_cairo_ft_errors[];

/* Helper for getting FreeType error strings */
const char* php_cairo_get_ft_error(int error);

#undef __FTERRORS_H__
#define FT_ERRORDEF( e, v, s )  { e, s },
#define FT_ERROR_START_LIST     {
#define FT_ERROR_END_LIST { 0, 0 } };

#endif

/* Context */
typedef struct _cairo_context_object {
	zval surface;
	zval matrix;
	zval pattern;
	zval font_face;
	zval font_matrix;
	zval font_options;
	zval scaled_font;
	cairo_t *context;
        zend_object std;
} cairo_context_object;
extern cairo_context_object *cairo_context_fetch_object(zend_object *object);
#define Z_CAIRO_CONTEXT_P(zv) cairo_context_fetch_object(Z_OBJ_P(zv))

/* Rectangle */
typedef struct _cairo_rectangle_object {
	cairo_rectangle_int_t *rect;
	zend_object std;
} cairo_rectangle_object;
extern cairo_rectangle_object *cairo_rectangle_fetch_object(zend_object *object);
#define Z_CAIRO_RECTANGLE_P(zv) cairo_rectangle_fetch_object(Z_OBJ_P(zv))
extern cairo_rectangle_int_t *cairo_rectangle_object_get_rect(zval *zv);

/* Glyph */
typedef struct _cairo_glyph_object {
	cairo_glyph_t *glyph;
	zend_object std;
} cairo_glyph_object;
extern cairo_glyph_object *cairo_glyph_fetch_object(zend_object *object);
#define Z_CAIRO_GLYPH_P(zv) cairo_glyph_fetch_object(Z_OBJ_P(zv))
extern cairo_glyph_t *cairo_glyph_object_get_glyph(zval *zv);

/* TextCluster */
typedef struct _cairo_text_cluster_object {
	cairo_text_cluster_t *text_cluster;
	zend_object std;
} cairo_text_cluster_object;
extern cairo_text_cluster_object *cairo_text_cluster_fetch_object(zend_object *object);
#define Z_CAIRO_TEXT_CLUSTER_P(zv) cairo_text_cluster_fetch_object(Z_OBJ_P(zv))
extern cairo_text_cluster_t *cairo_text_cluster_object_get_text_cluster(zval *zv);


/* Classes to register */
PHP_MINIT_FUNCTION(cairo_pattern);
PHP_MINIT_FUNCTION(cairo_region);
PHP_MINIT_FUNCTION(cairo_matrix);
PHP_MINIT_FUNCTION(cairo_exception);
PHP_MINIT_FUNCTION(cairo_rectangle);
PHP_MINIT_FUNCTION(cairo_glyph);
PHP_MINIT_FUNCTION(cairo_font_face);
PHP_MINIT_FUNCTION(cairo_font);
PHP_MINIT_FUNCTION(cairo_font_options);
PHP_MINIT_FUNCTION(cairo_scaled_font);
#if defined(CAIRO_HAS_FT_FONT) && defined(HAVE_FREETYPE)
PHP_MINIT_FUNCTION(cairo_ft_font);
#endif
#if defined(CAIRO_HAS_QUARTZ_FONT)
PHP_MINIT_FUNCTION(cairo_quartz_font);
#endif
#if defined(CAIRO_HAS_WIN32_FONT) && defined(HAVE_WIN32_FONT)
PHP_MINIT_FUNCTION(cairo_win32_font);
#endif
PHP_MINIT_FUNCTION(cairo_surface);
PHP_MINIT_FUNCTION(cairo_image_surface);
PHP_MINIT_FUNCTION(cairo_sub_surface);
PHP_MINIT_FUNCTION(cairo_recording_surface);
PHP_MINIT_FUNCTION(cairo_pdf_surface);
PHP_MINIT_FUNCTION(cairo_svg_surface);
PHP_MINIT_FUNCTION(cairo_ps_surface);
PHP_MINIT_FUNCTION(cairo_path);
PHP_MINIT_FUNCTION(cairo_context);
PHP_MINIT_FUNCTION(cairo_text_cluster);

#endif /* PHP_CAIRO_INTERNAL_H */

/*
 * Local variables:
 * tab-width: 4
 * c-basic-offset: 4
 * End:
 * vim600: noet sw=4 ts=4 fdm=marker
 * vim<600: noet sw=4 ts=4
 */
