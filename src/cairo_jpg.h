/* Copyright 2018 Bernhard R. Fischer, 4096R/8E24F29D <bf@abenteuerland.at>
 *
 * This file is part of Cairo_JPG.
 *
 * Cairo_JPG is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * Cairo_JPG is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with Cairo_JPG.  If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef CAIRO_JPEG_H
#define CAIRO_JPEG_H

/*! \file cairo_jpg.h
 * This file contains all prototypes for the Cairo-JPEG functions implemented
 * in cairo_jpg.c. See there for the function documentation.
 *
 * @author Bernhard R. Fischer, 4096R/8E24F29D <bf@abenteuerland.at>
 * @version 2018/12/11
 * @license LGPL3
 */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif
#include <cairo.h>

CAIRO_BEGIN_DECLS

/* There is no stream reader here: cairo_read_func_t returns a status, not a byte
   count, so a reader built on it cannot tell how much it read. Read the whole
   image yourself and call cairo_image_surface_create_from_jpeg_mem().
   See https://lists.cairographics.org/archives/cairo/2016-March/027298.html */

cairo_status_t cairo_image_surface_write_to_jpeg_mem(cairo_surface_t *sfc, unsigned char **data, size_t *len, int quality);
cairo_status_t cairo_image_surface_write_to_jpeg_stream(cairo_surface_t *sfc, cairo_write_func_t write_func, void *closure, int quality);
cairo_status_t cairo_image_surface_write_to_jpeg(cairo_surface_t *sfc, const char *filename, int quality);
/* takes ownership of data, which must come from malloc() */
cairo_surface_t *cairo_image_surface_create_from_jpeg_mem(void *data, size_t len);
cairo_surface_t *cairo_image_surface_create_from_jpeg(const char *filename);

CAIRO_END_DECLS

#endif

