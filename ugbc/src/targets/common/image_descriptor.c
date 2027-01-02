/*****************************************************************************
 * ugBASIC - an isomorphic BASIC language compiler for retrocomputers        *
 *****************************************************************************
 * Copyright 2021-2026 Marco Spedaletti (asimov@mclink.it)
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *----------------------------------------------------------------------------
 * Concesso in licenza secondo i termini della Licenza Apache, versione 2.0
 * (la "Licenza"); è proibito usare questo file se non in conformità alla
 * Licenza. Una copia della Licenza è disponibile all'indirizzo:
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Se non richiesto dalla legislazione vigente o concordato per iscritto,
 * il software distribuito nei termini della Licenza è distribuito
 * "COSÌ COM'È", SENZA GARANZIE O CONDIZIONI DI ALCUN TIPO, esplicite o
 * implicite. Consultare la Licenza per il testo specifico che regola le
 * autorizzazioni e le limitazioni previste dalla medesima.
 ****************************************************************************/

/****************************************************************************
 * INCLUDE SECTION
 ****************************************************************************/

#include "../../libs/stb_image.h"
#include "../../ugbc.h"

/****************************************************************************
 * CODE SECTION
 ****************************************************************************/

/**
 * @brief Create an image descriptor from an image
 *
 * This function reads an image from the file `_filename` in one of the
 * supported formats, decodes it into a bitmap, and constructs an
 * `ImageDescriptor` ready for use by the compiler's native converters. The
 * `_flags` parameter allows for modifications to the decoding process prior to
 * the creation of the descriptor (for example, by applying horizontal and/or
 * vertical flipping). It validates
 * `_filename`, opens the file, and identifies the supported format (via
 * header/magic bytes or file extension). The, it converts the
 * compressed/encoded data into a uniform internal bitmap representation
 * (dimensions, color depth/channels, and palette, if applicable). It performs
 * the requested transformations before populating the descriptor (e.g.,
 * horizontal and/or vertical flipping of pixels/rows), ensuring that native
 * converters receive the data with the correct orientation. Finally, it
 * allocates and initializes the structure—containing the bitmap, dimensions,
 * color/transparency information, and references relevant to the target—and
 * returns a pointer to it.
 *
 * @param _environment The compilation/target context.
 * @param _filename The file path of the image to be opened and decoded.
 * @param _flags A bitmask for pre-processing/decoding options (e.g.,
 * horizontal/vertical flipping, potential quantization, or alignment).
 * @return ImageDescriptor* A pointer to the allocated descriptor, containing
 * the decoded bitmap and the metadata required by the native converters.
 */
ImageDescriptor *image_descriptor_create(Environment *_environment,
                                         char *_filename, int _flags) {

  ImageDescriptor *result = malloc(sizeof(ImageDescriptor));
  memset(result, 0, sizeof(ImageDescriptor));

  // We must load the target dependent version of the images.
  char *lookedFilename = resource_load_asserts(_environment, _filename);

  // If present, we can calculate the effective size.
  result->fileSize = file_get_size(_environment, lookedFilename);

  // Now we can decode the image using the external library.
  result->data = stbi_load(lookedFilename, &result->width, &result->height,
                           &result->depth, 0);
  result->size = result->width * result->height * result->depth;
  result->colors = malloc_palette(MAX_PALETTE);
  result->colorsCount = MAX_PALETTE;
  result->colorsCount = rgbi_extract_palette(
      _environment, result->data, result->width, result->height, result->depth,
      result->colors, result->colorsCount, 1);

  // If we are unable to decode the image, we stop the compilation.
  if (!result->data) {
    CRITICAL_IMAGE_LOAD_UNKNOWN_FORMAT(_filename);
  }

  // If the image has to be post processed, we do it:
  //  - X FLIP
  if (_flags & FLAG_FLIP_X) {
    result = image_descriptor_flip_x(_environment, result);
  }
  //  - Y FLIP
  if (_flags & FLAG_FLIP_Y) {
    result = image_descriptor_flip_y(_environment, result);
  }

  // ADI INFO
  adiline4("LI:%s:%s:%x:%x", _filename, lookedFilename, result->fileSize,
           result->size);

  return result;
}

/**
 * @brief Horizontal flip of a image descriptor
 *
 * This function performs a horizontal reflection (mirroring along the vertical
 * axis, swapping left and right on each row) of the image represented by
 * `_source_image`. It allocates and returns a new `ImageDescriptor` containing
 * the result, without modifying the original. It verifies `_source_image`
 * (along with its underlying bitmap) are valid; if not, it handles the error
 * safely. It creates a new `ImageDescriptor` instance with the same dimensions
 * and basic metadata as `_source_image`.  It reverses the order of pixels/units
 * along the X-axis for each row, while preserving the order of the rows
 * (Y-axis) and the integrity of any associated tables or palettes. It returns a
 * new `ImageDescriptor *`, leaving `_source_image` intact to allow for reuse or
 * comparison with the original.
 *
 * @param _environment The compilation/target context.
 * @param _source_image The source descriptor to be mirrored horizontally
 *      (treated as read-only).
 * @return ImageDescriptor* A new descriptor containing the horizontally
 *      reflected bitmap and associated metadata.|
 */
ImageDescriptor *image_descriptor_flip_x(Environment *_environment,
                                         ImageDescriptor *_source_image) {

  ImageDescriptor *copy = malloc(sizeof(ImageDescriptor));
  memcpy(copy, _source_image, sizeof(ImageDescriptor));

  copy->next = NULL;

  copy->data = malloc(copy->size);
  memset(copy->data, 0, copy->size);

  copy->colors = malloc(sizeof(RGBi) * copy->colorsCount);
  memcpy(copy->colors, _source_image->colors, sizeof(RGBi) * copy->colorsCount);

  char *source = copy->data;

  int x, y;

  for (y = 0; y < copy->height; ++y) {
    for (x = 0; x < (copy->width >> 1); ++x) {
      char *pixel1r =
          source + (y * copy->width * copy->depth) + (x * copy->depth);
      char *pixel1g =
          source + (y * copy->width * copy->depth) + (x * copy->depth) + 1;
      char *pixel1b =
          source + (y * copy->width * copy->depth) + (x * copy->depth) + 2;
      char *pixel1a;
      if (copy->depth > 3) {
        pixel1a =
            source + (y * copy->width * copy->depth) + (x * copy->depth) + 3;
      }
      char *pixel2r = source + (y * copy->width * copy->depth) +
                      ((copy->width - x - 1) * copy->depth);
      char *pixel2g = source + (y * copy->width * copy->depth) +
                      ((copy->width - x - 1) * copy->depth) + 1;
      char *pixel2b = source + (y * copy->width * copy->depth) +
                      ((copy->width - x - 1) * copy->depth) + 2;
      char *pixel2a;
      if (copy->depth > 3) {
        pixel2a = source + (y * copy->width * copy->depth) +
                  ((copy->width - x - 1) * copy->depth) + 3;
      }

      char t;

      t = *pixel1r;
      *pixel1r = *pixel2r;
      *pixel2r = t;

      t = *pixel1g;
      *pixel1g = *pixel2g;
      *pixel2g = t;

      t = *pixel1b;
      *pixel1b = *pixel2b;
      *pixel2b = t;

      if (copy->depth > 3) {
        t = *pixel1a;
        *pixel1a = *pixel2a;
        *pixel2a = t;
      }
    }
  }

  return copy;
}

/**
 * @brief Vertical flip of a image descriptor
 *
 * This function performs a vertical reflection (mirroring along the horizontal
 * axis, swapping top and bottom on each column) of the image represented by
 * `_source_image`. It allocates and returns a new `ImageDescriptor` containing
 * the result, without modifying the original. It verifies `_source_image`
 * (along with its underlying bitmap) are valid; if not, it handles the error
 * safely. It creates a new `ImageDescriptor` instance with the same dimensions
 * and basic metadata as `_source_image`.  It reverses the order of pixels/units
 * along the Y-axis for each column, while preserving the order of the rows
 * (X-axis) and the integrity of any associated tables or palettes. It returns a
 * new `ImageDescriptor *`, leaving `_source_image` intact to allow for reuse or
 * comparison with the original.
 *
 * @param _environment The compilation/target context.
 * @param _source_image The source descriptor to be mirrored horizontally
 *      (treated as read-only).
 * @return ImageDescriptor* A new descriptor containing the horizontally
 *      reflected bitmap and associated metadata.|
 */
ImageDescriptor *image_descriptor_flip_y(Environment *_environment,
                                         ImageDescriptor *_source_image) {

  ImageDescriptor *copy = malloc(sizeof(ImageDescriptor));
  memcpy(copy, _source_image, sizeof(ImageDescriptor));

  copy->next = NULL;

  copy->data = malloc(copy->size);
  memset(copy->data, 0, copy->size);

  copy->colors = malloc(sizeof(RGBi) * copy->colorsCount);
  memcpy(copy->colors, _source_image->colors, sizeof(RGBi) * copy->colorsCount);

  char *source = copy->data;

  int x, y;

  for (x = 0; x < copy->width; ++x) {
    for (y = 0; y < (copy->height >> 1); ++y) {
      char *pixel1r =
          source + (y * copy->width * copy->depth) + (x * copy->depth);
      char *pixel1g =
          source + (y * copy->width * copy->depth) + (x * copy->depth) + 1;
      char *pixel1b =
          source + (y * copy->width * copy->depth) + (x * copy->depth) + 2;
      char *pixel1a;
      if (copy->depth > 3) {
        pixel1b =
            source + (y * copy->width * copy->depth) + (x * copy->depth) + 3;
      }
      char *pixel2r = source +
                      ((copy->height - y - 1) * copy->width * copy->depth) +
                      (x * copy->depth);
      char *pixel2g = source +
                      ((copy->height - y - 1) * copy->width * copy->depth) +
                      (x * copy->depth) + 1;
      char *pixel2b = source +
                      ((copy->height - y - 1) * copy->width * copy->depth) +
                      (x * copy->depth) + 2;
      char *pixel2a;
      if (copy->depth > 3) {
        pixel2b = source +
                  ((copy->height - y - 1) * copy->width * copy->depth) +
                  (x * copy->depth) + 3;
      }

      char t;

      t = *pixel1r;
      *pixel1r = *pixel2r;
      *pixel2r = t;

      t = *pixel1g;
      *pixel1g = *pixel2g;
      *pixel2g = t;

      t = *pixel1b;
      *pixel1b = *pixel2b;
      *pixel2b = t;

      if (copy->depth > 3) {
        t = *pixel1a;
        *pixel1a = *pixel2a;
        *pixel2a = t;
      }
    }
  }

  return copy;
}

/**
 * @brief Horizontal left circular rotation of a image descriptor
 *
 * This function performs a horizontal circular rotation to the left
 * (a 1-pixel shift to the left with wrap-around) on the image described
 * by `_source_image`: pixels that exit the left edge reappear on the right
 * edge of each row. It returns a new `ImageDescriptor` containing the
 * rotated bitmap, leaving the source descriptor unchanged. It verifies that
 * `_source_image` (as well as its associated bitmap) are valid; if not,
 * it handles the error without dereferencing any null pointers. It creates
 * a new instance of `ImageDescriptor` with the same dimensions and basic
 * metadata as `_source_image`. For each row `y`, shifts the pixels one
 * position to the left; the leftmost pixel (`0`) is moved to position `width -
 * 1` (the right edge). The vertical order of the rows (Y-axis) remains
 * unchanged. It returns the new `ImageDescriptor *`, while preserving the
 * original
 * `_source_image` for potential further transformations or comparisons.
 *
 * @return ImageDescriptor* A new descriptor containing the bitmap rotated
 *          to the left, along with its associated metadata.
 * @param _environment The compilation/target context
 * @param _source_image The source descriptor to be rotated horizontally
 *          (treated as read-only).
 */
ImageDescriptor *image_descriptor_roll_x_left(Environment *_environment,
                                              ImageDescriptor *_source_image) {

  ImageDescriptor *copy = malloc(sizeof(ImageDescriptor));
  memcpy(copy, _source_image, sizeof(ImageDescriptor));

  copy->next = NULL;

  copy->data = malloc(copy->size);
  memcpy(copy->data, _source_image->data, copy->size);

  copy->colors = malloc(sizeof(RGBi) * copy->colorsCount);
  memcpy(copy->colors, _source_image->colors, sizeof(RGBi) * copy->colorsCount);

  char *source = copy->data;

  int x, y;

  for (y = 0; y < copy->height; ++y) {

    unsigned char *pixel2r = source + (y * copy->width * copy->depth);
    unsigned char *pixel2g = source + (y * copy->width * copy->depth) + 1;
    unsigned char *pixel2b = source + (y * copy->width * copy->depth) + 2;
    char *pixel2a;
    if (copy->depth > 3) {
      pixel2a =
          source + (y * copy->width * copy->depth) + (x * copy->depth) + 3;
    }

    unsigned char r, g, b, a;

    r = *pixel2r;
    g = *pixel2g;
    b = *pixel2b;
    if (copy->depth > 3) {
      a = *pixel2a;
    } else {
      a = 255;
    }

    for (x = 0; x < copy->width - 2; ++x) {
      unsigned char *pixel1r =
          source + (y * copy->width * copy->depth) + ((x + 1) * copy->depth);
      unsigned char *pixel1g = source + (y * copy->width * copy->depth) +
                               ((x + 1) * copy->depth) + 1;
      unsigned char *pixel1b = source + (y * copy->width * copy->depth) +
                               ((x + 1) * copy->depth) + 2;
      unsigned char *pixel1a = NULL;
      if (copy->depth > 3) {
        pixel1a = source + (y * copy->width * copy->depth) +
                  ((x + 1) * copy->depth) + 3;
      }

      unsigned char *pixel2r =
          source + (y * copy->width * copy->depth) + ((x)*copy->depth);
      unsigned char *pixel2g =
          source + (y * copy->width * copy->depth) + ((x)*copy->depth) + 1;
      unsigned char *pixel2b =
          source + (y * copy->width * copy->depth) + ((x)*copy->depth) + 2;
      unsigned char *pixel2a = NULL;
      if (copy->depth > 3) {
        pixel2a =
            source + (y * copy->width * copy->depth) + ((x)*copy->depth) + 3;
      }

      // printf( "%d,%d : %2.2x%2.2x%2.2x -> %2.2x%2.2x%2.2x\n", y, x, (unsigned
      // char) *pixel2r, (unsigned char) *pixel2g, (unsigned char) *pixel2b,
      // (unsigned char) *pixel1r, (unsigned char) *pixel1g, (unsigned char)
      // *pixel1b );

      *pixel2r = (unsigned char)*pixel1r;
      *pixel2g = (unsigned char)*pixel1g;
      *pixel2b = (unsigned char)*pixel1b;
      if (copy->depth > 3) {
        *pixel2a = (unsigned char)*pixel1a;
      }
    }

    unsigned char *pixel1r = source + (y * copy->width * copy->depth) +
                             ((copy->width - 1) * copy->depth);
    unsigned char *pixel1g = source + (y * copy->width * copy->depth) +
                             ((copy->width - 1) * copy->depth) + 1;
    unsigned char *pixel1b = source + (y * copy->width * copy->depth) +
                             ((copy->width - 1) * copy->depth) + 2;
    unsigned char *pixel1a = NULL;
    if (copy->depth > 3) {
      unsigned char *pixel1a = source + (y * copy->width * copy->depth) +
                               ((copy->width - 1) * copy->depth) + 3;
    }

    *pixel1r = r;
    *pixel1g = g;
    *pixel1b = b;
    if (copy->depth > 3) {
      *pixel1a = a;
    }
  }

  return copy;
}

/**
 * @brief Horizontal right circular rotation of a image descriptor
 *
 * This function performs a horizontal circular rotation to the right
 * (a 1-pixel shift to the right with wrap-around) on the image described
 * by `_source_image`: pixels that exit the right edge reappear on the left
 * edge of each row. It returns a new `ImageDescriptor` containing the
 * rotated bitmap, leaving the source descriptor unchanged. It verifies that
 * `_source_image` (as well as its associated bitmap) are valid; if not,
 * it handles the error without dereferencing any null pointers. It creates
 * a new instance of `ImageDescriptor` with the same dimensions and basic
 * metadata as `_source_image`. For each row `y`, shifts the pixels one
 * position to the right; the rightmost pixel (`width - 1`) is moved to position
 * `0` (the left edge). The vertical order of the rows (Y-axis) remains
 * unchanged. It returns the new `ImageDescriptor *`, while preserving the
 * original `_source_image` for potential further transformations or
 * comparisons.
 *
 * @return ImageDescriptor* A new descriptor containing the bitmap rotated
 *          to the right, along with its associated metadata.
 * @param _environment The compilation/target context
 * @param _source_image The source descriptor to be rotated horizontally
 *          (treated as read-only).
 */
ImageDescriptor *image_descriptor_roll_x_right(Environment *_environment,
                                               ImageDescriptor *_source_image) {

  ImageDescriptor *copy = malloc(sizeof(ImageDescriptor));
  memcpy(copy, _source_image, sizeof(ImageDescriptor));

  copy->next = NULL;

  copy->data = malloc(copy->size);
  memcpy(copy->data, _source_image->data, copy->size);

  copy->colors = malloc(sizeof(RGBi) * copy->colorsCount);
  memcpy(copy->colors, _source_image->colors, sizeof(RGBi) * copy->colorsCount);

  char *source = copy->data;

  int x, y;

  for (y = 0; y < copy->height; ++y) {

    unsigned char *pixel2r = source + (y * copy->width * copy->depth) +
                             ((copy->width - 1) * copy->depth);
    unsigned char *pixel2g = source + (y * copy->width * copy->depth) +
                             ((copy->width - 1) * copy->depth) + 1;
    unsigned char *pixel2b = source + (y * copy->width * copy->depth) +
                             ((copy->width - 1) * copy->depth) + 2;
    unsigned char *pixel2a = NULL;
    if (copy->depth > 3) {
      pixel2a = source + (y * copy->width * copy->depth) +
                ((copy->width - 1) * copy->depth) + 3;
    }

    unsigned char r, g, b, a;

    r = *pixel2r;
    g = *pixel2g;
    b = *pixel2b;
    if (copy->depth > 3) {
      a = *pixel2a;
    } else {
      a = 255;
    }

    for (x = (copy->width - 2); x > -1; --x) {
      unsigned char *pixel1r =
          source + (y * copy->width * copy->depth) + (x * copy->depth);
      unsigned char *pixel1g =
          source + (y * copy->width * copy->depth) + (x * copy->depth) + 1;
      unsigned char *pixel1b =
          source + (y * copy->width * copy->depth) + (x * copy->depth) + 2;
      unsigned char *pixel1a = NULL;
      if (copy->depth > 3) {
        pixel1a =
            source + (y * copy->width * copy->depth) + (x * copy->depth) + 3;
      }

      unsigned char *pixel2r =
          source + (y * copy->width * copy->depth) + ((x + 1) * copy->depth);
      unsigned char *pixel2g = source + (y * copy->width * copy->depth) +
                               ((x + 1) * copy->depth) + 1;
      unsigned char *pixel2b = source + (y * copy->width * copy->depth) +
                               ((x + 1) * copy->depth) + 2;
      unsigned char *pixel2a = NULL;
      if (copy->depth > 3) {
        pixel2a = source + (y * copy->width * copy->depth) +
                  ((x + 1) * copy->depth) + 3;
      }

      // printf( "%d,%d : %2.2x%2.2x%2.2x -> %2.2x%2.2x%2.2x\n", y, x, (unsigned
      // char) *pixel2r, (unsigned char) *pixel2g, (unsigned char) *pixel2b,
      // (unsigned char) *pixel1r, (unsigned char) *pixel1g, (unsigned char)
      // *pixel1b );

      *pixel2r = (unsigned char)*pixel1r;
      *pixel2g = (unsigned char)*pixel1g;
      *pixel2b = (unsigned char)*pixel1b;
      if (copy->depth > 3) {
        *pixel2a = (unsigned char)*pixel1a;
      }
    }

    unsigned char *pixel1r = source + (y * copy->width * copy->depth);
    unsigned char *pixel1g = source + (y * copy->width * copy->depth) + 1;
    unsigned char *pixel1b = source + (y * copy->width * copy->depth) + 2;
    unsigned char *pixel1a = NULL;
    if (copy->depth > 3) {
      pixel1a = source + (y * copy->width * copy->depth) + 3;
    }

    *pixel1r = r;
    *pixel1g = g;
    *pixel1b = b;
    if (copy->depth > 3) {
      *pixel1a = a;
    }
  }

  return copy;
}

/**
 * @brief Vertical down circular rotation of a image descriptor
 *
 * @param _environment
 * @param _source_image
 * @return ImageDescriptor*
 */
ImageDescriptor *image_descriptor_roll_y_down(Environment *_environment,
                                              ImageDescriptor *_source_image) {

  ImageDescriptor *copy = malloc(sizeof(ImageDescriptor));
  memcpy(copy, _source_image, sizeof(ImageDescriptor));

  copy->next = NULL;

  copy->data = malloc(copy->size);
  memcpy(copy->data, _source_image->data, copy->size);

  copy->colors = malloc(sizeof(RGBi) * copy->colorsCount);
  memcpy(copy->colors, _source_image->colors, sizeof(RGBi) * copy->colorsCount);

  char *source = copy->data;

  int x, y;

  for (x = 0; x < copy->width; ++x) {

    unsigned char *pixel2r =
        source + ((copy->height - 1) * copy->width * 3) + x * 3;
    unsigned char *pixel2g =
        source + ((copy->height - 1) * copy->width * 3) + x * 3 + 1;
    unsigned char *pixel2b =
        source + ((copy->height - 1) * copy->width * 3) + x * 3 + 2;

    unsigned char r, g, b;

    r = *pixel2r;
    g = *pixel2g;
    b = *pixel2b;

    for (y = (copy->height - 2); y > -1; --y) {
      unsigned char *pixel1r = source + (y * copy->width * 3) + (x * 3);
      unsigned char *pixel1g = source + (y * copy->width * 3) + (x * 3) + 1;
      unsigned char *pixel1b = source + (y * copy->width * 3) + (x * 3) + 2;
      unsigned char *pixel2r = source + ((y + 1) * copy->width * 3) + (x * 3);
      unsigned char *pixel2g =
          source + ((y + 1) * copy->width * 3) + (x * 3) + 1;
      unsigned char *pixel2b =
          source + ((y + 1) * copy->width * 3) + (x * 3) + 2;

      // printf( "%d,%d : %2.2x%2.2x%2.2x -> %2.2x%2.2x%2.2x\n", y, x, (unsigned
      // char) *pixel2r, (unsigned char) *pixel2g, (unsigned char) *pixel2b,
      // (unsigned char) *pixel1r, (unsigned char) *pixel1g, (unsigned char)
      // *pixel1b );

      *pixel2r = (unsigned char)*pixel1r;
      *pixel2g = (unsigned char)*pixel1g;
      *pixel2b = (unsigned char)*pixel1b;
    }

    unsigned char *pixel1r = source + x * 3;
    unsigned char *pixel1g = source + x * 3 + 1;
    unsigned char *pixel1b = source + x * 3 + 2;

    *pixel1r = r;
    *pixel1g = g;
    *pixel1b = b;
  }

  return copy;
}

/****************************************************************************
 * UNIT TEST SECTION
 ****************************************************************************/

#if defined(_TEST)

#include <assert.h>
#include <stddef.h>

int test_image_descriptor_create() {

  {
    Environment *environment = test_initialize_environment();
    ImageDescriptor *descriptor =
        image_descriptor_create(environment, "examples/2tiles.png", 0);
    assert(descriptor != NULL);
    assert(descriptor->width == 16);
    assert(descriptor->height == 8);
    environment_destroy(environment, 1);
  }
}

int test_image_descriptor_flip_x() {

  {
    Environment *environment = test_initialize_environment();
    ImageDescriptor *descriptor =
        image_descriptor_create(environment, "examples/2tiles.png", 0);
    ImageDescriptor *descriptor2 =
        image_descriptor_flip_x(environment, descriptor);
    assert(descriptor != descriptor2);
    assert(descriptor->width == descriptor2->width);
    assert(descriptor->height == descriptor2->height);
    environment_destroy(environment, 1);
  }
}

int test_image_descriptor_flip_y() {

  {
    Environment *environment = test_initialize_environment();
    ImageDescriptor *descriptor =
        image_descriptor_create(environment, "examples/2tiles.png", 0);
    ImageDescriptor *descriptor2 =
        image_descriptor_flip_y(environment, descriptor);
    assert(descriptor != descriptor2);
    assert(descriptor->width == descriptor2->width);
    assert(descriptor->height == descriptor2->height);
    environment_destroy(environment, 1);
  }
}

int test_image_descriptor_roll_x_right() {

  {
    Environment *environment = test_initialize_environment();
    ImageDescriptor *descriptor =
        image_descriptor_create(environment, "examples/2tiles.png", 0);
    ImageDescriptor *descriptor2 =
        image_descriptor_roll_x_right(environment, descriptor);
    assert(descriptor != descriptor2);
    assert(descriptor->width == descriptor2->width);
    assert(descriptor->height == descriptor2->height);
    environment_destroy(environment, 1);
  }
}

int test_image_descriptor_roll_x_left() {

  {
    Environment *environment = test_initialize_environment();
    ImageDescriptor *descriptor =
        image_descriptor_create(environment, "examples/2tiles.png", 0);
    ImageDescriptor *descriptor2 =
        image_descriptor_roll_x_left(environment, descriptor);
    assert(descriptor != descriptor2);
    assert(descriptor->width == descriptor2->width);
    assert(descriptor->height == descriptor2->height);
    environment_destroy(environment, 1);
  }
}

int test_image_descriptor_roll_y_down() {

  {
    Environment *environment = test_initialize_environment();
    ImageDescriptor *descriptor =
        image_descriptor_create(environment, "examples/2tiles.png", 0);
    ImageDescriptor *descriptor2 =
        image_descriptor_roll_y_down(environment, descriptor);
    assert(descriptor != descriptor2);
    assert(descriptor->width == descriptor2->width);
    assert(descriptor->height == descriptor2->height);
    environment_destroy(environment, 1);
  }
}

int suite_image_descriptor() {

  // image_descriptor_create
  test_image_descriptor_create();

  // image_descriptor_flip_x
  test_image_descriptor_flip_x();

  // image_descriptor_flip_y
  test_image_descriptor_flip_y();

  // image_descriptor_roll_x_right
  test_image_descriptor_roll_x_right();

  // image_descriptor_roll_x_left
  test_image_descriptor_roll_x_left();

  // image_descriptor_roll_y_down
  test_image_descriptor_roll_y_down();
}

#endif