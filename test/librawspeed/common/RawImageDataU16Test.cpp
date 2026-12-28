/*
    RawSpeed - RAW file decoder.

    Copyright (C) 2026 Mohammed Arib

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Lesser General Public
    License as published by the Free Software Foundation; either
    version 2 of the License, or (at your option) any later version.

    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Lesser General Public License for more details.

    You should have received a copy of the GNU Lesser General Public
    License along with this library; if not, write to the Free Software
    Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
*/

#include "common/RawImage.h"
#include "adt/Array2DRef.h"
#include "adt/Point.h"
#include <cstdint>
#include <gtest/gtest.h>

using rawspeed::iPoint2D;
using rawspeed::RawImage;
using rawspeed::RawImageType;

namespace rawspeed_test {

namespace {

RawImage createImage(int whitePoint, uint16_t value) {
  RawImage raw = RawImage::create(iPoint2D(2, 2), RawImageType::UINT16,
                                  /*componentsPerPixel=*/1);
  raw->mDitherScale = false;
  raw->blackLevel = 0;
  raw->whitePoint = whitePoint;

  const auto img = raw->getU16DataAsUncroppedArray2DRef();
  for (int row = 0; row < img.height(); ++row) {
    for (int col = 0; col < img.width(); ++col)
      img(row, col) = value;
  }

  return raw;
}

// A sample that is at the white level must scale to the full range.
TEST(RawImageDataU16Test, ScaleBlackWhiteMapsWhiteLevelToFullRange) {
  RawImage raw = createImage(/*whitePoint=*/1000, /*value=*/1000);
  raw->scaleBlackWhite();

  const auto img = raw->getU16DataAsUncroppedArray2DRef();
  for (int row = 0; row < img.height(); ++row) {
    for (int col = 0; col < img.width(); ++col)
      ASSERT_EQ(img(row, col), 65535);
  }
}

// A sample above the white level must clamp to the full range, not wrap.
TEST(RawImageDataU16Test, ScaleBlackWhiteClampsAboveWhiteLevel) {
  RawImage raw = createImage(/*whitePoint=*/1000, /*value=*/2001);
  raw->scaleBlackWhite();

  const auto img = raw->getU16DataAsUncroppedArray2DRef();
  for (int row = 0; row < img.height(); ++row) {
    for (int col = 0; col < img.width(); ++col)
      ASSERT_EQ(img(row, col), 65535);
  }
}

} // namespace

} // namespace rawspeed_test
