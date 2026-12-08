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

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <cairo.h>
#include <php.h>
#include <zend_exceptions.h>

#include <ext/eos_datastructures/php_eos_datastructures_api.h>

#include "php_cairo.h"
#include "php_cairo_internal.h"

#if defined(CAIRO_HAS_FT_FONT) && defined(HAVE_FREETYPE)

php_cairo_ft_error php_cairo_ft_errors[] =
#include FT_ERRORS_H

#include <fontconfig/fontconfig.h>


zend_class_entry *ce_cairo_ftfont;

static void cairo_user_data_callback_ft_free(pecl_ft_container *ft_container) {
    if(ft_container->ft_face != NULL) {
        FT_Done_Face(ft_container->ft_face);
    }
    
    if(ft_container->font_data != NULL) {
        pefree(ft_container->font_data, 1);
    }
    
    if(ft_container->ft_lib != NULL) {
            FT_Done_FreeType(ft_container->ft_lib);
    }
    
    pefree(ft_container, 1);
}

static zend_bool php_cairo_create_ft_font_face(pecl_ft_container *ft_container, cairo_font_face_object *font_face_object, int load_flags) 
{
	int error;

	ft_container->ft_face = NULL;

	error = FT_New_Memory_Face(ft_container->ft_lib, ft_container->font_data, (FT_Long) ft_container->font_data_len, 0, &ft_container->ft_face);

	if (error) {
		return error;
	}

	font_face_object->font_face = (cairo_font_face_t *)cairo_ft_font_face_create_for_ft_face(ft_container->ft_face, (int)load_flags);

	/* Set Cairo to automatically destroy the FT_Face when the cairo_font_face_t is destroyed */
	error = cairo_font_face_set_user_data (
			font_face_object->font_face, 
			&font_face_object->key,
			ft_container, 
			(cairo_destroy_func_t) cairo_user_data_callback_ft_free);

	if (error) {
		cairo_font_face_destroy (font_face_object->font_face);
		font_face_object->font_face = NULL;
		return error;
	}

	return 0;
}

/* ----------------------------------------------------------------
    \Cairo\FontFace\Ft Class API
------------------------------------------------------------------*/

ZEND_BEGIN_ARG_INFO_EX(CairoFtFontFace_construct_args, ZEND_SEND_BY_VAL, ZEND_RETURN_VALUE, 1)
	ZEND_ARG_INFO(0, stream)
	ZEND_ARG_INFO(0, load_flags)
ZEND_END_ARG_INFO()

/* {{{ proto \Cairo\FontFace\Ft::__construct(string fontFilename, long load_flags)
	   Creates a new font face for the FreeType font backend from a pre-opened FreeType face. */
PHP_METHOD(CairoFtFontFace, __construct)
{
	zend_long load_flags = 0;
	int error = 0;
	zval *stream_zval = NULL;
	cairo_font_face_object *font_face_object;
        pecl_ft_container *ft_container;

	stream_closure *closure;
	php_stream *stream;
	zend_string *font_data;

        ZEND_PARSE_PARAMETERS_START(1,2)
                Z_PARAM_ZVAL(stream_zval)
                Z_PARAM_OPTIONAL
                Z_PARAM_LONG(load_flags)
        ZEND_PARSE_PARAMETERS_END();

	closure = php_cairo_stream_closure(stream_zval, "rb",
		"Cairo\\FontFace\\Ft::__construct() expects parameter 1 to be a string or a stream resource");
	if (!closure) {
		return;
	}

	stream = php_cairo_closure_stream(closure);

	/* read the font once: FreeType needs the bytes for as long as the face lives,
	   and the caller is free to fclose() their handle right after this call */
	font_data = php_stream_copy_to_mem(stream, PHP_STREAM_COPY_ALL, 0);
	php_cairo_stream_closure_free(closure);

        font_face_object = Z_CAIRO_FONT_FACE_P(getThis());
        
        if(!font_face_object) {
            if (font_data) {
                zend_string_release(font_data);
            }
            return;
        }

        /* an empty or unreadable file is left to FreeType, which reports it as a broken font */
        ft_container = pecalloc(1, sizeof(pecl_ft_container), 1);
        ft_container->font_data_len = font_data ? ZSTR_LEN(font_data) : 0;
        ft_container->font_data = pemalloc(ft_container->font_data_len ? ft_container->font_data_len : 1, 1);
        if (font_data) {
            memcpy(ft_container->font_data, ZSTR_VAL(font_data), ft_container->font_data_len);
            zend_string_release(font_data);
        }

	error = FT_Init_FreeType(&ft_container->ft_lib);
	if(error) {
                pefree(ft_container->font_data, 1);
                pefree(ft_container, 1);
		zend_throw_exception(ce_cairo_exception, "Failed to initalise FreeType library", 0);
		RETURN_NULL();
	}
	
	error = php_cairo_create_ft_font_face(ft_container, font_face_object, load_flags);

	if (error) {
		const char *err_string = php_cairo_get_ft_error(error);
		zend_throw_exception_ex(ce_cairo_exception, error, "Cairo\\FontFace\\Ft::__construct(): An error occurred opening the file %s", err_string);
                /* cairo never took the container, so we have to take it apart ourselves */
                cairo_user_data_callback_ft_free(ft_container);
		RETURN_NULL();
	}
        
	php_cairo_throw_exception(cairo_font_face_status(font_face_object->font_face));
}

/* }}} */

/* ----------------------------------------------------------------
    \Cairo\FontFace\Ft Definition and registration
------------------------------------------------------------------*/

/* {{{ cairo_ft_font_methods */
static const zend_function_entry cairo_ft_font_methods[] = {
	PHP_ME(CairoFtFontFace, __construct, CairoFtFontFace_construct_args, ZEND_ACC_PUBLIC | ZEND_ACC_CTOR)
	ZEND_FE_END
};
/* }}} */

/* {{{ PHP_MINIT_FUNCTION */
PHP_MINIT_FUNCTION(cairo_ft_font)
{
	zend_class_entry ft_font_face_ce;

        INIT_NS_CLASS_ENTRY(ft_font_face_ce, CAIRO_NAMESPACE, ZEND_NS_NAME("FontFace", "Ft"), cairo_ft_font_methods);
        ce_cairo_ftfont = zend_register_internal_class_ex(&ft_font_face_ce, ce_cairo_fontface);

	return SUCCESS;
}
/* }}} */

#endif

/*
 * Local variables:
 * tab-width: 4
 * c-basic-offset: 4
 * End:
 * vim600: noet sw=4 ts=4 fdm=marker
 * vim<600: noet sw=4 ts=4
 */

