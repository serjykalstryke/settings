// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#pragma once

#include "ui/button.h"

namespace settings {

// Native Nord button with Settings-specific layout dimensions.
class StandardButton : public nord::ui::Button
{
public:
    explicit StandardButton(std::string text = {});

    nord::ui::SizeF sizeHint() const override;
};

} // namespace settings
