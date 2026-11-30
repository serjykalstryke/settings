// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#include "widgets/standardbutton.h"

#include <algorithm>
#include <utility>

#include "widgets/metrics.h"

using namespace nord::ui;

namespace settings {

StandardButton::StandardButton(std::string text)
    : Button(std::move(text))
{
    setLayoutHints({.fillWidth = true});
}

SizeF StandardButton::sizeHint() const
{
    SizeF size = Button::sizeHint();
    size.height = std::max(size.height, metrics::buttonHeight);
    return size;
}

} // namespace settings
