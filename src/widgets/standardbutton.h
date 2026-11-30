// SPDX-FileCopyrightText: 2026 Reion Wong <reionwong@gmail.com>
// SPDX-License-Identifier: BSD-3-Clause

#pragma once

#include <functional>
#include <optional>
#include <string>

#include "ui/view.h"

namespace nord::ui {
class Label;
}

namespace settings {

// A full-width button standing alone between cards: a flat plate that only
// darkens while pressed.
class StandardButton : public nord::ui::View
{
public:
    explicit StandardButton(std::string text = {});

    void setText(std::string text);
    // Unset: #363636 in dark mode, white otherwise.
    void setBackgroundColor(std::optional<nord::ui::Color> color);

    nord::ui::SizeF sizeHint() const override;
    bool acceptsPointer() const override { return true; }
    bool acceptsFocus() const override { return true; }

    std::function<void()> onClicked;

protected:
    void layout() override;
    void paint(nord::ui::Painter& painter) override;
    void pointerPress(const nord::ui::PointerEvent& event) override;
    void pointerRelease(const nord::ui::PointerEvent& event) override;
    bool keyPress(const nord::ui::KeyEvent& event) override;

private:
    nord::ui::Color backgroundColor() const;

    nord::ui::Label* m_label;
    std::optional<nord::ui::Color> m_background;
    bool m_pressed = false;
};

} // namespace settings
